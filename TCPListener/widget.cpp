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
#include <QGroupBox>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QRegularExpressionValidator>
#include <QIntValidator>

#define NUM_SENSORS 16
#define FRAME_BYTES (NUM_SENSORS * sizeof(float))
#define BUF_SIZE 4096

TCPListener::Plugin::Plugin(Event::Manager* ev_manager)
    : Widgets::Plugin(ev_manager, std::string(TCPListener::MODULE_NAME))
{
}

TCPListener::Panel::Panel(QMainWindow* main_window, Event::Manager* ev_manager)
    : Widgets::Panel(std::string(TCPListener::MODULE_NAME), main_window, ev_manager)
{
  setWhatsThis("TCPListener Plugin");
  createGUI(TCPListener::get_default_vars(), {});

  auto* root_layout = qobject_cast<QVBoxLayout*>(this->layout());

  auto* net_group  = new QGroupBox("Network Settings", this);
  auto* net_layout = new QGridLayout(net_group);

  ip_line_edit = new QLineEdit("10.75.15.89", net_group);
  ip_line_edit->setValidator(new QRegularExpressionValidator(
      QRegularExpression(
          R"(^((25[0-5]|2[0-4]\d|[01]?\d\d?)\.){3}(25[0-5]|2[0-4]\d|[01]?\d\d?)$)"),
      ip_line_edit));
  ip_line_edit->setPlaceholderText("e.g. 10.75.15.89");
  net_layout->addWidget(ip_line_edit);

  port_line_edit = new QLineEdit("50043", net_group);
  port_line_edit->setValidator(new QIntValidator(1, 65535, port_line_edit));
  port_line_edit->setPlaceholderText("eg. 50043");
  net_layout->addWidget(port_line_edit);

  if (root_layout) root_layout->insertWidget(root_layout->count() - 1, net_group);

  resizeMe();
}

void TCPListener::Panel::modify()
{
  std::string new_ip = ip_line_edit->text().toStdString();
  uint64_t new_port = port_line_edit->text().toULongLong();

  auto* plugin = dynamic_cast<TCPListener::Plugin*>(this->getHostPlugin());
  plugin->connectToDevice(new_ip, new_port);

  Widgets::Panel::modify();
}

TCPListener::Component::Component(Widgets::Plugin* hplugin)
    : Widgets::Component(hplugin,
                         std::string(TCPListener::MODULE_NAME),
                         TCPListener::get_default_channels(),
                         TCPListener::get_default_vars())
    , cached_plugin(dynamic_cast<TCPListener::Plugin*>(hplugin))
{
}

void TCPListener::Component::execute()
{
  switch (this->getState()) {
    case RT::State::EXEC:
      {
      int fd = cached_plugin ? cached_plugin->getDataFd() : -1;
      char data_buf[BUF_SIZE];
      int data_bytes;
      char frame_buf[FRAME_BYTES];
      int frame_pos = 0;

      while ((data_bytes = recv(fd, data_buf, sizeof(data_buf), 0)) > 0) {
          int consumed = 0;
          while(consumed < data_bytes){
              int needed = FRAME_BYTES - frame_pos;
              int available = data_bytes - consumed;
              int to_copy = (available < needed) ? available : needed;

              memcpy(frame_buf + frame_pos, data_buf + consumed, to_copy);
              frame_pos += to_copy;
              consumed += to_copy;

              if(frame_pos == FRAME_BYTES){
                  float frame[NUM_SENSORS];
                  memcpy(frame, frame_buf, FRAME_BYTES);
                  for(int i = 0; i < NUM_SENSORS; i++){
                      printf("Sensor %d: %f\n", i, frame[i]);
                  }
                  printf("----\n");
                  frame_pos = 0;
              }
          }
      }
      break;
    }
    case RT::State::INIT:
    case RT::State::MODIFY:
    case RT::State::PERIOD:
    case RT::State::PAUSE:
    case RT::State::UNPAUSE:
    default:
      break;
  }
}

///////// DO NOT MODIFY BELOW //////////

std::unique_ptr<Widgets::Plugin> createRTXIPlugin(Event::Manager* ev_manager)
{
  return std::make_unique<TCPListener::Plugin>(ev_manager);
}

Widgets::Panel* createRTXIPanel(QMainWindow* main_window,
                                Event::Manager* ev_manager)
{
  return new TCPListener::Panel(main_window, ev_manager);
}

std::unique_ptr<Widgets::Component> createRTXIComponent(
    Widgets::Plugin* host_plugin)
{
  return std::make_unique<TCPListener::Component>(host_plugin);
}

Widgets::FactoryMethods fact;

extern "C"
{
Widgets::FactoryMethods* getFactories()
{
  fact.createPanel    = &createRTXIPanel;
  fact.createComponent = &createRTXIComponent;
  fact.createPlugin   = &createRTXIPlugin;
  return &fact;
}
};

//////////// END //////////////////////
