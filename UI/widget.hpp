#pragma once

#include <string>
#include <rtxi/widgets.hpp>
#include <QWidget>
#include <rtxi/rt.hpp>
#include <rtxi/fifo.hpp>
#include <rtxi/rtos.hpp>

namespace Event {
class Manager;
class Object;
}

#include "scope.hpp"
class QTabWidget; 
class QGroupBox;
class QVBoxLayout;
class QLineEdit;
class QButtonGroup;
class QComboBox;
class QPushButton;
class QMainWindow;

namespace UI
{

class Plugin;

constexpr std::string_view MODULE_NAME = "UI";

enum PARAMETER : Widgets::Variable::Id
{
  MAX_FORCE_1,
  MAX_FORCE_2,
  MAX_FORCE_3,
  ALPHA,
  DIST
};

inline std::vector<Widgets::Variable::Info> get_default_vars()
{
  return {
      {PARAMETER::MAX_FORCE_1,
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
      {"Probing Channel", "Input channel that collects data from another plugin's output", IO::INPUT},
  };
}

class RTWindow : public QWidget
{
  Q_OBJECT
public:
  RTWindow(QWidget* parent);
  Oscilloscope::Scope* getScope() const { return scopeWindow; }

protected:
  void mousePressEvent(QMouseEvent* event) override;
  void mouseMoveEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;
  void mouseDoubleClickEvent(QMouseEvent* event) override;

private:
  Oscilloscope::Scope* scopeWindow = nullptr;
  QVBoxLayout* layout = nullptr;
  QWidget* scopeGroup = nullptr;
  QPoint m_dragPos;
  bool m_dragging = false;
};

struct sample {
  int64_t time;
  double value;
};

class Panel : public Widgets::Panel
{
  Q_OBJECT
public:
  Panel(QMainWindow* main_window, Event::Manager* ev_manager);
  void adjustDataSize();
  void updateTrigger();

  void setForce(double f1, double f2, double f3);
  void setAlpha(double a);
  void setDist(double d);

signals:
  void updateBlockInfo();
  void updateBlockChannels(IO::Block* block);

public slots:
  void showRealTimeDisplay();
  void hideRealTimeDisplay();

private slots:
  void syncBlockInfo();
  void showChannelTab();
  void showDisplayTab();
  void buildChannelList();
  void screenshot();
  void apply();
  void showTab(int index);
  void activateChannel(bool active);
  void removeBlockChannels(IO::Block* block);
  void syncChannelProperties();

private:
  void buildBlockList();
  void enableChannel();
  void disableChannel();
  void applyChannelTab();
  void applyDisplayTab();
  QWidget* createChannelTab(QWidget* parent);
  QWidget* createDisplayTab(QWidget* parent);
  void updateChannelLabel(IO::endpoint probe_info);
  void updateChannelScale(IO::endpoint probe_info);
  void updateChannelOffset(IO::endpoint probe_info);
  void updateChannelPen(IO::endpoint endpoint);
  void updateWindowTimeDiv();

  UI::Plugin* m_plugin = nullptr;
  Event::Manager* m_ev_manager = nullptr;
  RTWindow* m_realtime_display = nullptr;

  QTabWidget* tabWidget = nullptr;

  // Display tab
  QLineEdit* sizesEdit = nullptr;
  QButtonGroup* trigsGroup = nullptr;
  QComboBox* timesList = nullptr;
  QComboBox* trigsChanList = nullptr;
  QComboBox* trigsThreshList = nullptr;
  QComboBox* refreshDropdown = nullptr;
  QLineEdit* trigsThreshEdit = nullptr;

  // Channel tab
  QComboBox* blocksListDropdown = nullptr;
  QComboBox* typesList = nullptr;
  QComboBox* channelsList = nullptr;
  QComboBox* colorsList = nullptr;
  QComboBox* offsetsList = nullptr;
  QComboBox* scalesList = nullptr;
  QComboBox* stylesList = nullptr;
  QComboBox* widthsList = nullptr;
  QLineEdit* offsetsEdit = nullptr;

  // Buttons
  QPushButton* settingsButton = nullptr;
  QPushButton* applyButton = nullptr;
  QPushButton* activateButton = nullptr;

  double force_1 = 40.0;
  double force_2 = 39.0;
  double force_3 = 38.0;
  double alpha = 5.0;
  double dist = 1.0;
};

class Component : public Widgets::Component
{
public:
  explicit Component(Widgets::Plugin* hplugin);
  void execute() override;
  void flushFifo();
  RT::OS::Fifo* getFifoPtr() { return this->fifo.get(); }

private:
  std::unique_ptr<RT::OS::Fifo> fifo;
  UI::sample sample;

};

class Plugin : public Widgets::Plugin
{
public:
  explicit Plugin(Event::Manager* ev_manager);

  Plugin(const Plugin&) = delete;
  Plugin(Plugin&&) = delete;
  Plugin& operator=(const Plugin&) = delete;
  Plugin& operator=(Plugin&&) = delete;
  ~Plugin() override;

  void receiveEvent(Event::Object* event) override;
  RT::OS::Fifo* createProbe(IO::endpoint probe_info);
  void deleteProbe(IO::endpoint probe_info);
  void deleteAllProbes(IO::Block* block);
  void setProbeActivity(IO::endpoint endpoint, bool activity);
  std::vector<IO::endpoint> getTrackedEndpoints();
  void setAllProbesActivity(bool activity);
  UI::Component* getProbeComponentPtr(IO::endpoint endpoint);

  void setDefaultFifo(RT::OS::Fifo* fifo);
  RT::OS::Fifo* getDefaultFifo();
  UI::Panel* getUIPanel();

private:
  struct registry_entry_t
  {
    IO::endpoint endpoint;
    std::unique_ptr<UI::Component> component;
  };
  std::vector<registry_entry_t> m_component_registry;
  RT::OS::Fifo* m_default_fifo = nullptr;
};

}  // namespace UI
