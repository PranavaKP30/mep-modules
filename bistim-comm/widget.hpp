#include <string>
#include <rtxi/widgets.hpp>
#include <rtxi/rtos.hpp>

class QComboBox;
class QSpinBox;
class QLabel;
class QGroupBox;
class QLineEdit;

namespace BiStimComm
{

constexpr std::string_view MODULE_NAME = "BiStimComm";

enum PARAMETER : Widgets::Variable::Id
{
    BAUD_RATE=0,
    TIMEOUT,
    SAMPLING_RATE,
    COMMAND_1_SIZE,
    COMMAND_1_B0,
    COMMAND_1_B1,
    COMMAND_1_B2,
    COMMAND_1_B3,
    COMMAND_TYPE,   
    CMD_VALUE       
};

inline std::vector<Widgets::Variable::Info> get_default_vars()
{
  return {
      {PARAMETER::BAUD_RATE,
       "Baud Rate", "Baud Rate",
       Widgets::Variable::INT_PARAMETER, int64_t{9600}},
      {PARAMETER::TIMEOUT,
       "Timeout", "Connection Timeout (ms)",
       Widgets::Variable::INT_PARAMETER, int64_t{100000}},
      {PARAMETER::SAMPLING_RATE,
       "Sampling Rate", "Hz",
       Widgets::Variable::INT_PARAMETER, int64_t{2}},
      {PARAMETER::COMMAND_1_SIZE,
       "Command 1 Size", "Size of serial command (3 or 5)",
       Widgets::Variable::UINT_PARAMETER, uint64_t{3}},
      {PARAMETER::COMMAND_1_B0,
       "Command 1 B0", "Byte 1 (hex)",
       Widgets::Variable::UINT_PARAMETER, uint64_t{0}},
      {PARAMETER::COMMAND_1_B1,
       "Command 1 B1", "Byte 2 (hex)",
       Widgets::Variable::UINT_PARAMETER, uint64_t{0}},
      {PARAMETER::COMMAND_1_B2,
       "Command 1 B2", "Byte 3 (hex)",
       Widgets::Variable::UINT_PARAMETER, uint64_t{0}},
      {PARAMETER::COMMAND_1_B3,
       "Command 1 B3", "Byte 4 (hex)",
       Widgets::Variable::UINT_PARAMETER, uint64_t{0}},
      {PARAMETER::COMMAND_TYPE,
       "Command Type", "Index of selected command",
       Widgets::Variable::UINT_PARAMETER, uint64_t{0}},
      {PARAMETER::CMD_VALUE,
       "Command Value", "Power level (0-100) or interval (0-999 ms)",
       Widgets::Variable::INT_PARAMETER, int64_t{0}},
  };
}

inline std::vector<IO::channel_t> get_default_channels()
{
  return {
      {"First Channel Output Name", "First Channel Output Description", IO::OUTPUT},
      {"First Channel Input Name", "First Channel Input Description", IO::INPUT}
  };
}

class Panel : public Widgets::Panel
{
  Q_OBJECT
public:
  Panel(QMainWindow* main_window, Event::Manager* ev_manager);
  void modify() override;

private:
  QComboBox* cmd_select     = nullptr;
  QGroupBox* value_group    = nullptr;
  QLabel*    value_label    = nullptr;
  QSpinBox*  value_spin     = nullptr;
  QGroupBox* hex_group_1    = nullptr;
  QLineEdit* hex_edits[4]   = {};
};

class Component : public Widgets::Component
{
public:
  explicit Component(Widgets::Plugin* hplugin);
  void execute() override;

private:
  int fd = -1;
  int64_t current_baud = 9600;
  int64_t last_exec_time = 0;
};

class Plugin : public Widgets::Plugin
{
public:
  explicit Plugin(Event::Manager* ev_manager);
};

}  // namespace BiStimComm
