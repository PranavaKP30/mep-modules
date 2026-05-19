/*
 Copyright (C) 2011 Georgia Institute of Technology

 This program is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with this program.  If not, see <http://www.gnu.org/licenses/>.

 */

#include <QComboBox>
#include <string>


#include "gen_tracker.h"
#include "gen_test.h"
#include <rtxi/widgets.hpp>

namespace TaskGen
{

constexpr std::string_view MODULE_NAME = "Task Generator"; 

enum PARAMETER : Widgets::Variable::Id
{
  FREQ,
  AMPLITUDE,
  _ISI_LEN_,
  _ISI_DATA_,
  _IF_LEN_,
  _IF_DATA_,
  _TASK_LEN_,
  _RR_LEN_,
  _RR_DATA_,
  N_REPEAT
};

inline std::vector<Widgets::Variable::Info> get_default_vars()
{
  return {
      {PARAMETER::FREQ,
       "Freq (Hz)",
       "Frequency (Hz)",
       Widgets::Variable::DOUBLE_PARAMETER,
       1.0},
      {PARAMETER::AMPLITUDE,
       "Amplitude (V)",
       "Amplitude of the task signal",
       Widgets::Variable::DOUBLE_PARAMETER,
       1.0},
      {PARAMETER::_ISI_LEN_,
       "ISI Length",
       "Length (in samples) of the inter-stimulus interval",
       Widgets::Variable::UINT_PARAMETER,
       uint64_t{16}},
      {PARAMETER::_ISI_DATA_,
       "ISI Data",
       "Output value during ISI",
       Widgets::Variable::DOUBLE_PARAMETER,
       0.0},
      {PARAMETER::_IF_LEN_,
       "IF Length",
       "Length (in samples) of the inter-flash interval",
       Widgets::Variable::UINT_PARAMETER,
       uint64_t{2}},
      {PARAMETER::_IF_DATA_,
       "IF Data",
       "Output value during IF",
       Widgets::Variable::DOUBLE_PARAMETER,
       15.0},
      {PARAMETER::_TASK_LEN_,
       "Task Length",
       "Length (in samples) of the task signal",
       Widgets::Variable::UINT_PARAMETER,
       uint64_t{100}},
      {PARAMETER::_RR_LEN_,
       "RR Length",
       "Length (in samples) of the reward/response window",
       Widgets::Variable::UINT_PARAMETER,
       uint64_t{2}},
      {PARAMETER::_RR_DATA_,
       "RR Data",
       "Output value during RR window",
       Widgets::Variable::DOUBLE_PARAMETER,
       15.0},
      {PARAMETER::N_REPEAT,
       "Repeat Number",
       "Number of times task generator will be repeated",
       Widgets::Variable::UINT_PARAMETER,
       uint64_t{5}},
  };
}

inline std::vector<IO::channel_t> get_default_channels()
{
  return {
      {"Test Generator Output", "Test Generator Output", IO::OUTPUT},
      {"Time Tracker Output", "Time Tracker Output", IO::OUTPUT}};
}

class Panel : public Widgets::Panel
{
  Q_OBJECT
public:
  Panel(QMainWindow* main_window, Event::Manager* ev_manager);

  void customizeGUI();

public slots:
  void refresh() override;

private:
  QComboBox* waveShape;

private slots:
  void updateMode(int);
};

class Component : public Widgets::Component
{
public:
  explicit Component(Widgets::Plugin* hplugin);
  void execute() override;

private:
  void initParameters();
  void initStimulus();

  GeneratorTest testWave;
  GeneratorTracker trackerWave;

  double dt;
};

class Plugin : public Widgets::Plugin
{
public:
  explicit Plugin(Event::Manager* ev_manager);
};

}  // namespace TaskGen
