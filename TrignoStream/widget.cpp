#include "widget.hpp"
#include "serial.h"
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <QComboBox>
#include <QGroupBox>
#include <QGridLayout> 
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel> 
#include <QSpinBox>
#include <QRegularExpressionValidator>
#include <QIntValidator>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

TCPComm::Plugin::Plugin(Event::Manager* ev_manager)
    : Widgets::Plugin(ev_manager, std::string(TCPComm::MODULE_NAME))
{
}

TCPComm::Panel::Panel(QMainWindow* main_window, Event::Manager* ev_manager)
    : Widgets::Panel(std::string(TCPComm::MODULE_NAME), main_window, ev_manager)
{
  setWhatsThis("TCPComm Plugin");
  createGUI(TCPComm::get_default_vars(), {});

  auto* root_layout = qobject_cast<QVBoxLayout*>(this->layout());

  auto* net_group = new QGroupBox("Network Settings", this);
  auto* net_layout = new QGridLayout(net_group);
  ip_line_edit = new QLineEdit("10.75.15.89", net_group);
  ip_line_edit->setValidator(new QRegularExpressionValidator(
      QRegularExpression(
          R"(^((25[0-5]|2[0-4]\d|[01]?\d\d?)\.){3}(25[0-5]|2[0-4]\d|[01]?\d\d?)$)"),
      ip_line_edit));
  ip_line_edit->setPlaceholderText("e.g. 10.75.15.89");
  net_layout->addWidget(ip_line_edit);
  port_cmd_line_edit = new QLineEdit("50040", net_group);
  port_cmd_line_edit->setPlaceholderText("50040");
  port_cmd_line_edit->setValidator(new QIntValidator(1, 65535, port_cmd_line_edit));
  net_layout->addWidget(port_cmd_line_edit);
  port_data_line_edit = new QLineEdit("50043", net_group);
  port_data_line_edit->setPlaceholderText("50043");
  port_data_line_edit->setValidator(new QIntValidator(1, 65535, port_cmd_line_edit));
  net_layout->addWidget(port_data_line_edit);
  if (root_layout) root_layout->insertWidget(root_layout->count() - 1, net_group);


  auto* cmd_group = new QGroupBox("Command", this);
  auto* cmd_layout = new QVBoxLayout(cmd_group);
  cmd_select = new QComboBox(cmd_group);
  cmd_select->addItem("Text");
  cmd_layout->addWidget(cmd_select);
  if (root_layout) root_layout->insertWidget(root_layout->count() - 1, cmd_group);

  text_group = new QGroupBox("Text", this);
  auto* text_layout = new QHBoxLayout(text_group);
  cmd_line_edit = new QLineEdit("START", text_group);
  cmd_line_edit->setPlaceholderText("e.g. START, STOP");
  text_layout->addWidget(cmd_line_edit);
  terminator_line_edit = new QLineEdit("\\r\\n\r\\n", text_group);
  terminator_line_edit->setPlaceholderText(R"(e.g. \n, \r\n, \0)");
  text_layout->addWidget(terminator_line_edit);
  text_group->setVisible(true);
  if (root_layout) root_layout->insertWidget(root_layout->count() - 1, text_group);

  connect(cmd_select, QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, [this](int idx) {
    bool show_text = (idx == 0);
    text_group->setVisible(show_text);
    resizeMe();
        }
  );

  resizeMe();
}

void TCPComm::Panel::modify()
{
  std::string new_ip = ip_line_edit->text().toStdString();
  int idx = cmd_select->currentIndex();
  std::string cmd = cmd_line_edit->text().toStdString();
  std::string terminator = terminator_line_edit->text().toStdString();
  uint64_t new_port_cmd = port_cmd_line_edit->text().toULongLong();
  uint64_t new_port_data = port_data_line_edit->text().toULongLong();

  auto* plugin = dynamic_cast<TCPComm::Plugin*>(this->getHostPlugin());

  plugin->connectToCmdPort(new_ip, new_port_cmd);
  plugin->connectToDataPort(new_ip, new_port_data);

  plugin->sendCommand(idx, cmd, terminator);
  
  Widgets::Panel::modify();
}

TCPComm::Component::Component(Widgets::Plugin* hplugin)
    : Widgets::Component(hplugin,
                         std::string(TCPComm::MODULE_NAME),
                         TCPComm::get_default_channels(),
                         TCPComm::get_default_vars())
{
  pthread_create(&thread_id, NULL, &Component::thread_bridge, this);
}

TCPComm::Component::~Component(){
  thread_running = false;
  auto* plugin = dynamic_cast<TCPComm::Plugin*>(this->getHostPlugin());
  if (plugin) {
    int fd = plugin->getDataFd();
    if (fd != -1) shutdown(fd, SHUT_RDWR);
  }
  pthread_join(thread_id, NULL);
}

void* TCPComm::Component::thread_bridge(void* arg){
  Component* comp = static_cast<Component*>(arg);
  comp->recieveData();
  return NULL;
}

void TCPComm::Component::recieveData(){
  auto* plugin = dynamic_cast<TCPComm::Plugin*>(this->getHostPlugin());
  char data_buf[BUF_SIZE];
  char frame_buf[FRAME_BYTES];
  int frame_pos = 0;
  int data_bytes;

  while (thread_running) {
    int data_fd = plugin ? plugin->getDataFd() : -1;
    if (data_fd < 0) { usleep(10000); continue; }

    data_bytes = recv(data_fd, data_buf, sizeof(data_buf), 0);
    if (data_bytes <= 0) { usleep(10000); continue; }

    int consumed = 0;
    while (consumed < data_bytes) {
      int needed = FRAME_BYTES - frame_pos;
      int available = data_bytes - consumed;
      int to_copy = (available < needed) ? available : needed;

      memcpy(frame_buf + frame_pos, data_buf + consumed, to_copy);
      frame_pos += to_copy;
      consumed += to_copy;

      if (frame_pos == FRAME_BYTES) {
        float frame[NUM_SENSORS];
        memcpy(frame, frame_buf, FRAME_BYTES);
        for (int i = 0; i < NUM_SENSORS; ++i)
          latest_frame[i].store(frame[i], std::memory_order_relaxed);
        frame_pos = 0;
      }
    }
  }
}

void TCPComm::Component::execute()
{
  switch (this->getState()) {
    case RT::State::EXEC:
    {
      if (sensor_idx >= 0 && sensor_idx < NUM_SENSORS)
        writeoutput(0, static_cast<double>(latest_frame[sensor_idx].load(std::memory_order_relaxed)));
      break;
    }
    case RT::State::INIT:{
      for (int i = 0; i < NUM_SENSORS; ++i) latest_frame[i].store(0.0f);
    }
    case RT::State::MODIFY:
    {
      for (int i = 0; i < NUM_SENSORS; ++i) latest_frame[i].store(0.0f);
      sensor_idx = static_cast<int>(getValue<uint64_t>(PARAMETER::SENSOR_NUMBER));
      this->setState(RT::State::EXEC);
      break;
    }
    case RT::State::PAUSE:
    {
      for (int i = 0; i < NUM_SENSORS; ++i) latest_frame[i].store(0.0f);
      sensor_idx = -1;
      break;
    }
    case RT::State::UNPAUSE:
    {
      this->setState(RT::State::INIT);
      break;
    }
    default:
      break;
  }
}

///////// DO NOT MODIFY BELOW //////////
// The exception is if your plugin is not going to need real-time functionality. 
// For this case just replace the craeteRTXIComponent return type to nullptr. RTXI
// will automatically handle that case and won't attach a component to the real
// time thread for your plugin.

std::unique_ptr<Widgets::Plugin> createRTXIPlugin(Event::Manager* ev_manager)
{
  return std::make_unique<TCPComm::Plugin>(ev_manager);
}

Widgets::Panel* createRTXIPanel(QMainWindow* main_window,
                                Event::Manager* ev_manager)
{
  return new TCPComm::Panel(main_window, ev_manager);
}

std::unique_ptr<Widgets::Component> createRTXIComponent(
    Widgets::Plugin* host_plugin)
{
  return std::make_unique<TCPComm::Component>(host_plugin);
}

Widgets::FactoryMethods fact;

extern "C"
{
Widgets::FactoryMethods* getFactories()
{
  fact.createPanel = &createRTXIPanel;
  fact.createComponent = &createRTXIComponent;
  fact.createPlugin = &createRTXIPlugin;
  return &fact;
}
};

//////////// END //////////////////////