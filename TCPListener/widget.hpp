#pragma once
#include <string>
#include <vector>
#include <rtxi/widgets.hpp>
#include <rtxi/rtos.hpp>
#include "serial.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include "tcp.h"

class QComboBox;
class QSpinBox;
class QLabel;
class QGroupBox;
class QLineEdit;

namespace TCPListener
{

constexpr std::string_view MODULE_NAME = "TCPListener";

enum PARAMETER : Widgets::Variable::Id
{
};

inline std::vector<Widgets::Variable::Info> get_default_vars()
{
  return {};
}

inline std::vector<IO::channel_t> get_default_channels()
{
  return {
      {"First Channel Output Name", "First Channel Output Description", IO::OUTPUT},
      {"First Channel Input Name", "First Channel Input Description", IO::INPUT}
  };
}

class Plugin;

class Panel : public Widgets::Panel
{
  Q_OBJECT
public:
  Panel(QMainWindow* main_window, Event::Manager* ev_manager);
  void modify() override;

private:
  QLineEdit* ip_line_edit   = nullptr;
  QLineEdit* port_line_edit = nullptr;
};

class Component : public Widgets::Component
{
public:
  explicit Component(Widgets::Plugin* hplugin);
  void execute() override;

private:
  char frame_buf[16 * sizeof(float)] = {};
  int  frame_pos = 0;
  TCPListener::Plugin* cached_plugin = nullptr;
};

class Plugin : public Widgets::Plugin
{
public:
  explicit Plugin(Event::Manager* ev_manager);

  int getDataFd() const { return data_fd; }

  void connectToDevice(const std::string& ip, uint64_t port) {
    if (ip != current_ip || port != current_port || data_fd == -1) {
      if (data_fd != -1) close(data_fd);

      current_ip = ip;
      current_port = port;
      establishConnection(data_fd, current_ip, current_port);

      if (data_fd >= 0) {
        int flags = fcntl(data_fd, F_GETFL, 0);
        fcntl(data_fd, F_SETFL, flags | O_NONBLOCK);
      }
    }
  }

private:
  int data_fd      = -1;
  std::string current_ip   = "";
  uint64_t current_port = 0;
};

}  // namespace TCPListener
