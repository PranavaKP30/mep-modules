#pragma once
#include <string>
#include <vector>
#include <mutex>
#include <atomic>
#include <rtxi/widgets.hpp>
#include <rtxi/rtos.hpp>
#include "serial.h"
#include <stdlib.h>
#include <string>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include "tcp.h"
#include <pthread.h>
#include <vector>
#include <iostream>

class QComboBox;
class QSpinBox;
class QLabel;
class QGroupBox;
class QLineEdit;
class QPushButton;

namespace TCPComm
{ 

constexpr std::string_view MODULE_NAME = "TCPComm";

enum PARAMETER : Widgets::Variable::Id
{
  SENSOR_NUMBER
};

inline std::vector<Widgets::Variable::Info> get_default_vars()
{
  return {
      {PARAMETER::SENSOR_NUMBER,
       "Sensor Number",
       "Sensor Number",
       Widgets::Variable::UINT_PARAMETER,
       uint64_t{0}}
  };
}

inline std::vector<IO::channel_t> get_default_channels()
{
  return {
      {"Sensor Data", "Data stream for a selected sensor", IO::OUTPUT},
  };
}

class Panel : public Widgets::Panel
{
  Q_OBJECT
public:
  Panel(QMainWindow* main_window, Event::Manager* ev_manager);
  void modify() override;

private:
  QLineEdit* ip_line_edit = nullptr;
  QLineEdit* cmd_line_edit = nullptr;
  QLineEdit* terminator_line_edit = nullptr;
  QComboBox* cmd_select = nullptr;
  QGroupBox* text_group = nullptr;
  QLineEdit* port_cmd_line_edit = nullptr;
  QLineEdit* port_data_line_edit = nullptr;
};

class Plugin;

class Component : public Widgets::Component
{
public:
  explicit Component(Widgets::Plugin* hplugin);
  ~Component();
  void execute() override;

  static void* thread_bridge(void* arg);
  void recieveData();

private:
  static constexpr int NUM_SENSORS = 16;
  static constexpr int FRAME_BYTES = NUM_SENSORS * static_cast<int>(sizeof(float));
  static constexpr int BUF_SIZE = 4096;

  pthread_t thread_id = 0;
  std::atomic<bool> thread_running{true};
  std::atomic<float> latest_frame[NUM_SENSORS];
  int sensor_idx = 0;
};

class Plugin : public Widgets::Plugin
{
public:
  explicit Plugin(Event::Manager* ev_manager);

  void connectToCmdPort(std::string new_ip, int64_t new_port){
    if (new_ip != this->current_ip || new_port != this->current_port_cmd || this->cmd_fd == -1) {
      if(this->cmd_fd != -1) close(this->cmd_fd);

      this->current_ip = new_ip;
      this->current_port_cmd = new_port;
      establishConnection(this->cmd_fd, this->current_ip,  this->current_port_cmd, true);

      if (this->cmd_fd >= 0) {
        int flags = fcntl(cmd_fd, F_GETFL, 0);
        fcntl(cmd_fd, F_SETFL, flags | O_NONBLOCK);
      }
    }
  }

  int getDataFd() const { return data_fd; }

  void connectToDataPort(const std::string& ip, uint64_t port) {
    if (ip != current_ip || port != current_port_data || data_fd == -1) {
      if (data_fd != -1) close(data_fd);

      current_ip = ip;
      current_port_data = port;
      establishConnection(data_fd, current_ip, current_port_data, false);

      if (data_fd >= 0) {
        int flags = fcntl(data_fd, F_GETFL, 0);
        fcntl(data_fd, F_SETFL, flags | O_NONBLOCK);
      }
    }
  }

  void sendCommand(int idx, const std::string& cmd, const std::string& terminator){
    switch (idx)
    {
    case 0:
    {
      sendStringCommand(this->cmd_fd, cmd, terminator);
      break;
    }
    default:
      break;
    }
    if (this->cmd_fd >= 0) {
      int flags = fcntl(cmd_fd, F_GETFL, 0);
      fcntl(cmd_fd, F_SETFL, flags | O_NONBLOCK);
    }
  }
  
private:
  int cmd_fd = -1;
  int data_fd = -1;
  std::string current_ip = "";
  int64_t current_port_cmd = 0;
  int64_t current_port_data = 0;
};

}  // namespace TCPComm
