#include "widget.hpp"
#include "serial.h"
#include <QComboBox>
#include <QGroupBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QRegularExpressionValidator>
#include "commands.hpp"

BiStimComm::Plugin::Plugin(Event::Manager* ev_manager)
    : Widgets::Plugin(ev_manager, std::string(BiStimComm::MODULE_NAME))
{
}

BiStimComm::Panel::Panel(QMainWindow* main_window, Event::Manager* ev_manager)
    : Widgets::Panel(std::string(BiStimComm::MODULE_NAME), main_window, ev_manager)
{
  setWhatsThis("Template Plugin");
  createGUI(BiStimComm::get_default_vars(), {
    PARAMETER::COMMAND_1_B0,
    PARAMETER::COMMAND_1_B1,
    PARAMETER::COMMAND_1_B2,
    PARAMETER::COMMAND_1_B3,
    PARAMETER::COMMAND_TYPE,
    PARAMETER::CMD_VALUE,
  });

  auto* root_layout = qobject_cast<QVBoxLayout*>(this->layout());

  // --- command selector dropdown ---
  auto* cmd_group  = new QGroupBox("Command", this);
  auto* cmd_layout = new QVBoxLayout(cmd_group);
  cmd_select = new QComboBox(cmd_group);
  cmd_select->addItem("Arm Stimulator");
  cmd_select->addItem("Disarm Stimulator");
  cmd_select->addItem("Trigger Pulse");
  cmd_select->addItem("Set Power Level A");
  cmd_select->addItem("Set Power Level B");
  cmd_select->addItem("Set Pulse Interval");
  cmd_select->addItem("Get Parameter Settings");
  cmd_select->addItem("Fallback (Raw Hex)");
  cmd_layout->addWidget(cmd_select);
  if (root_layout) root_layout->insertWidget(root_layout->count() - 1, cmd_group);

  // --- value input (shown for power/interval commands) ---
  value_group  = new QGroupBox("Value", this);
  auto* val_layout = new QHBoxLayout(value_group);
  value_label  = new QLabel("Value:", value_group);
  value_spin   = new QSpinBox(value_group);
  value_spin->setRange(0, 100);
  val_layout->addWidget(value_label);
  val_layout->addWidget(value_spin);
  value_group->setVisible(false);
  if (root_layout) root_layout->insertWidget(root_layout->count() - 1, value_group);

  // --- hex byte groups (shown for Fallback only) ---
  const char* byte_labels[] = {"B0:", "B1:", "B2:", "B3:"};

  hex_group_1 = new QGroupBox("Command 1 Bytes (Hex)", this);
  auto* hex_layout_1 = new QGridLayout(hex_group_1);
  auto* hex_val_1 = new QRegularExpressionValidator(
      QRegularExpression("[0-9A-Fa-f]{1,2}"), hex_group_1);
  for (int i = 0; i < 4; i++) {
    hex_layout_1->addWidget(new QLabel(byte_labels[i], hex_group_1), i, 0);
    hex_edits[i] = new QLineEdit("00", hex_group_1);
    hex_edits[i]->setMaxLength(2);
    hex_edits[i]->setValidator(hex_val_1);
    hex_layout_1->addWidget(hex_edits[i], i, 1);
  }
  hex_group_1->setVisible(false);
  if (root_layout) root_layout->insertWidget(root_layout->count() - 1, hex_group_1);

  // --- show/hide fields when dropdown changes ---
  connect(cmd_select, QOverload<int>::of(&QComboBox::currentIndexChanged),
          this, [this](int idx) {
    bool show_value = (idx == 3 || idx == 4 || idx == 5);
    bool show_hex   = (idx == 7);
    value_group->setVisible(show_value);
    hex_group_1->setVisible(show_hex);
    if (idx == 3 || idx == 4) {
      value_label->setText("Power Level (0–100):");
      value_spin->setRange(0, 100);
    } else if (idx == 5) {
      value_label->setText("Interval (ms, 0–999):");
      value_spin->setRange(0, 999);
    }
    resizeMe();
  });

  resizeMe();
}

BiStimComm::Component::Component(Widgets::Plugin* hplugin)
    : Widgets::Component(hplugin,
                         std::string(BiStimComm::MODULE_NAME),
                         BiStimComm::get_default_channels(),
                         BiStimComm::get_default_vars())
{
}

void BiStimComm::Panel::modify()
{
  int idx = cmd_select->currentIndex();
  getHostPlugin()->setComponentParameter<uint64_t>(PARAMETER::COMMAND_TYPE, (uint64_t)idx);

  if (idx == 3 || idx == 4 || idx == 5) {
    getHostPlugin()->setComponentParameter<int64_t>(PARAMETER::CMD_VALUE,
                                                    (int64_t)value_spin->value());
  }

  if (idx == 7) {
    const PARAMETER cmd1_ids[] = {
        PARAMETER::COMMAND_1_B0, PARAMETER::COMMAND_1_B1,
        PARAMETER::COMMAND_1_B2, PARAMETER::COMMAND_1_B3,
    };
    for (int i = 0; i < 4; i++) {
      uint64_t v = strtoul(hex_edits[i]->text().toStdString().c_str(), nullptr, 16);
      getHostPlugin()->setComponentParameter<uint64_t>(cmd1_ids[i], v);
    }
  }

  Widgets::Panel::modify();
}

void BiStimComm::Component::execute()
{
  switch (this->getState()) {
    case RT::State::EXEC:
    {
      // Periodically re-send enableRemoteControl to keep device in remote mode
      int64_t now = RT::OS::getTime();
      int64_t rate_hz = getValue<int64_t>(PARAMETER::SAMPLING_RATE);
      if (rate_hz <= 0) rate_hz = 1;
      int64_t interval_ns = 1000000000LL / rate_hz;
      if (now - last_exec_time >= interval_ns) {
        last_exec_time = now;
        enableRemoteControl(fd);
      }
      break;
    }
    case RT::State::INIT:
    {
      if (fd != -1) {
        disableRemoteControl(fd);
        serialport_close(fd);
        fd = -1;
      }
      std::string port = "/dev/ttyUSB0";
      current_baud = getValue<int64_t>(PARAMETER::BAUD_RATE);
      fd = serialport_init(port.c_str(), (int)current_baud);
      last_exec_time = 0;
      enableRemoteControl(fd);
      setPowerLevelA(fd, 0, false, false);
      setPowerLevelB(fd, 0, false, false);
      setPulseInterval(fd, 1, false, false);
      this->setState(RT::State::EXEC);
      break;
    }
    case RT::State::MODIFY:
    {
      last_exec_time = 0;
      if (fd == -1) {
        std::string port = "/dev/ttyUSB0";
        fd = serialport_init(port.c_str(), (int)current_baud);
        enableRemoteControl(fd);
      }
      int64_t new_baud = getValue<int64_t>(PARAMETER::BAUD_RATE);
      if (new_baud != current_baud) {
        disableRemoteControl(fd);
        serialport_close(fd);
        std::string port = "/dev/ttyUSB0";
        fd = serialport_init(port.c_str(), (int)new_baud);
        current_baud = new_baud;
        enableRemoteControl(fd);
      }

      uint64_t cmd_type = getValue<uint64_t>(PARAMETER::COMMAND_TYPE);
      int64_t  cmd_val  = getValue<int64_t>(PARAMETER::CMD_VALUE);

      switch (cmd_type) {
        case 0: armStimulator(fd);                        break;
        case 1: disarmStimulator(fd);                     break;
        case 2: triggerPulse(fd);                         break;
        case 3: setPowerLevelA(fd, (int)cmd_val);         break;
        case 4: setPowerLevelB(fd, (int)cmd_val);         break;
        case 5: setPulseInterval(fd, (int)cmd_val);       break;
        case 6: getParameterSettings(fd);                 break;
        case 7: {
          uint8_t cmd1_size = (uint8_t)getValue<uint64_t>(PARAMETER::COMMAND_1_SIZE);
          uint8_t data1[4] = {
              (uint8_t)getValue<uint64_t>(PARAMETER::COMMAND_1_B0),
              (uint8_t)getValue<uint64_t>(PARAMETER::COMMAND_1_B1),
              (uint8_t)getValue<uint64_t>(PARAMETER::COMMAND_1_B2),
              (uint8_t)getValue<uint64_t>(PARAMETER::COMMAND_1_B3),
          };
          runCommand(fd, cmd1_size, data1);
          break;
        }
        default: break;
      }

      this->setState(RT::State::EXEC);
      break;
    }
    case RT::State::PERIOD:
      break;
    case RT::State::PAUSE:
    {
      disableRemoteControl(fd);
      serialport_close(fd);
      fd = -1;
      break;
    }
    case RT::State::UNPAUSE:
    {
      last_exec_time = 0;
      if (fd != -1) {
        disableRemoteControl(fd);
        serialport_close(fd);
        fd = -1;
      }
      std::string port = "/dev/ttyUSB0";
      current_baud = getValue<int64_t>(PARAMETER::BAUD_RATE);
      fd = serialport_init(port.c_str(), (int)current_baud);
      this->setState(RT::State::EXEC);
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
  return std::make_unique<BiStimComm::Plugin>(ev_manager);
}

Widgets::Panel* createRTXIPanel(QMainWindow* main_window,
                                Event::Manager* ev_manager)
{
  return new BiStimComm::Panel(main_window, ev_manager);
}

std::unique_ptr<Widgets::Component> createRTXIComponent(
    Widgets::Plugin* host_plugin)
{
  return std::make_unique<BiStimComm::Component>(host_plugin);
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