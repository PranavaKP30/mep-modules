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
  _ISI_LEN_,
  _SIGNAL_BASE_,
  _IF_LEN_,
  _SIGNAL_OFFSET_,
  _TASK_LEN_,
  _RR_LEN_,
  N_REPEAT, 
  MAX_FORCE_1,
  MAX_FORCE_2,
  MAX_FORCE_3,
  ALPHA,
  DIST
};

inline std::vector<Widgets::Variable::Info> get_default_vars()
{
  return {
      {PARAMETER::FREQ,
       "Freq (Hz)",
       "Frequency (Hz)",
       Widgets::Variable::DOUBLE_PARAMETER,
       1.0},
      {PARAMETER::_ISI_LEN_,
       "ISI Length",
       "Length (in samples) of the inter-stimulus interval",
       Widgets::Variable::UINT_PARAMETER,
       uint64_t{16}},
      {PARAMETER::_SIGNAL_BASE_,
       "Signal Base",
       "Base ISI voltage",
       Widgets::Variable::DOUBLE_PARAMETER,
       0.0},
      {PARAMETER::_IF_LEN_,
       "IF Length",
       "Length (in samples) of the inter-flash interval",
       Widgets::Variable::UINT_PARAMETER,
       uint64_t{2}},
      {PARAMETER::_SIGNAL_OFFSET_,
       "Signal Offset",
       "Voltage offset between Base ISI voltage and rest",
       Widgets::Variable::DOUBLE_PARAMETER,
       0.0},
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
      {PARAMETER::N_REPEAT,
       "Repeat Number",
       "Number of times task generator will be repeated",
       Widgets::Variable::UINT_PARAMETER,
       uint64_t{5}},      {PARAMETER::MAX_FORCE_1,
       "Max Force 1",
       "Max Force 1",
       Widgets::Variable::DOUBLE_PARAMETER,
       double{45.0}},
      {PARAMETER::MAX_FORCE_2,
       "Max Force 2",
       "Max Force 2",
       Widgets::Variable::DOUBLE_PARAMETER,
       double{39.0}},
      {PARAMETER::MAX_FORCE_3,
       "Max Force 3",
       "Max Force 3",
       Widgets::Variable::DOUBLE_PARAMETER,
       double{38.0}},
      {PARAMETER::ALPHA,
       "Alpha Value",
       "Alpha Value",
       Widgets::Variable::DOUBLE_PARAMETER,
       double{5.0}},
      {PARAMETER::DIST,
       "Dist Value",
       "Dist Value",
       Widgets::Variable::DOUBLE_PARAMETER,
       double{1.0}},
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
