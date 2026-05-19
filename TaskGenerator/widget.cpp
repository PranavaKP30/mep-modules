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

#include <QGroupBox> 
#include <QMdiSubWindow>
#include <QVBoxLayout>

#include "widget.hpp"

#include <math.h>
#include <rtxi/rtos.hpp>

std::unique_ptr<Widgets::Plugin> createRTXIPlugin(Event::Manager* ev_manager)
{
  return std::make_unique<TaskGen::Plugin>(ev_manager);
}

Widgets::Panel* createRTXIPanel(QMainWindow* main_window,
                                Event::Manager* ev_manager)
{
  return new TaskGen::Panel(main_window, ev_manager);
}

std::unique_ptr<Widgets::Component> createRTXIComponent(
    Widgets::Plugin* host_plugin)
{
  return std::make_unique<TaskGen::Component>(host_plugin);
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

TaskGen::Plugin::Plugin(Event::Manager* ev_manager)
    : Widgets::Plugin(ev_manager, std::string(TaskGen::MODULE_NAME))
{
}

TaskGen::Panel::Panel(QMainWindow* main_window, Event::Manager* ev_manager)
    : Widgets::Panel(std::string(TaskGen::MODULE_NAME), main_window, ev_manager)
{
  setWhatsThis(
      "<p><b>Task Generator:</b></p><p>Generates noise of the type specified "
      "with the relevant parameters<br><br>");
  createGUI(TaskGen::get_default_vars(),
            {});
  customizeGUI();
}

TaskGen::Component::Component(Widgets::Plugin* hplugin)
    : Widgets::Component(hplugin,
                         std::string(TaskGen::MODULE_NAME),
                         TaskGen::get_default_channels(),
                         TaskGen::get_default_vars())
    , dt(static_cast<double>(RT::OS::getPeriod()) * 1e-9)
{
}

void TaskGen::Component::execute()
{
  switch (this->getState()) {
    case RT::State::EXEC:
      writeoutput(0, this->testWave.get());
      writeoutput(1, this->trackerWave.get());
      break;
    case RT::State::INIT:
      this->initParameters();
      this->setState(RT::State::PAUSE);
      break;
    case RT::State::MODIFY:
      initStimulus();
      this->setState(RT::State::PAUSE);
      break;
    case RT::State::PERIOD:
      this->dt =
          static_cast<double>(RT::OS::getPeriod()) * 1e-9;
      initStimulus();
      this->setState(RT::State::EXEC);
      break;
    case RT::State::PAUSE:
      writeoutput(0, 0);
      writeoutput(1, std::numeric_limits<double>::quiet_NaN());
      break;
    case RT::State::UNPAUSE:
      initStimulus();
      this->setState(RT::State::EXEC);
      break;
    default:
      break;
  }
}

void TaskGen::Component::initParameters()
{
  this->setValue<double>(TaskGen::PARAMETER::FREQ, 1.0);
  this->setValue<uint64_t>(TaskGen::PARAMETER::_ISI_LEN_, 16);
  this->setValue<double>(TaskGen::PARAMETER::_SIGNAL_BASE_, 0.0);
  this->setValue<uint64_t>(TaskGen::PARAMETER::_IF_LEN_, 2);
  this->setValue<uint64_t>(TaskGen::PARAMETER::_TASK_LEN_, 100);
  this->setValue<uint64_t>(TaskGen::PARAMETER::_RR_LEN_, 2);
  this->setValue<double>(TaskGen::PARAMETER::_SIGNAL_OFFSET_, 0.0);
  this->setValue<uint64_t>(TaskGen::PARAMETER::N_REPEAT, 5);
  this->dt = static_cast<double>(RT::OS::getPeriod()) * 1e-9;
  this->initStimulus();
}

void TaskGen::Component::initStimulus()
{
  this->dt = static_cast<double>(RT::OS::getPeriod()) * 1e-9;
  auto freq      = getValue<double>(TaskGen::PARAMETER::FREQ);
  auto isi_len   = getValue<uint64_t>(TaskGen::PARAMETER::_ISI_LEN_);
  auto signal_base  = getValue<double>(TaskGen::PARAMETER::_SIGNAL_BASE_);
  auto if_len    = getValue<uint64_t>(TaskGen::PARAMETER::_IF_LEN_);
  auto signal_offset   = getValue<double>(TaskGen::PARAMETER::_SIGNAL_OFFSET_);
  auto task_len  = getValue<uint64_t>(TaskGen::PARAMETER::_TASK_LEN_);
  auto rr_len    = getValue<uint64_t>(TaskGen::PARAMETER::_RR_LEN_);
  auto n_repeat  = getValue<uint64_t>(TaskGen::PARAMETER::N_REPEAT);
  auto dist = getValue<double>(TaskGen::PARAMETER::DIST);
  auto alpha = getValue<double>(TaskGen::PARAMETER::ALPHA);
  std::array<double, 3> max_forces = {getValue<double>(TaskGen::PARAMETER::MAX_FORCE_1),
                                      getValue<double>(TaskGen::PARAMETER::MAX_FORCE_2),
                                      getValue<double>(TaskGen::PARAMETER::MAX_FORCE_3)};

  testWave.clear();
  testWave.init(freq, n_repeat, isi_len, signal_base, if_len, signal_offset,
                  task_len, this->dt, rr_len, dist, alpha, max_forces);

  trackerWave.clear();
  trackerWave.init(freq, n_repeat, isi_len, if_len,
                  task_len, this->dt, rr_len);
}

void TaskGen::Panel::updateMode(int index) {}

void TaskGen::Panel::refresh() {}

void TaskGen::Panel::customizeGUI() {}
