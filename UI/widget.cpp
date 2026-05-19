#include "widget.hpp"
#include "scope.hpp"
#include <QMouseEvent>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QButtonGroup>
#include <QComboBox>
#include <QGroupBox>
#include <QLineEdit>
#include <QTabWidget>
#include <QPushButton>
#include <QLabel>
#include <QRadioButton>
#include <QDoubleValidator>
#include <QPixmap>
#include <QFont>
#include <QPainter>
#include <QPen>
#include <fmt/format.h>
#include <qwt_plot_renderer.h>
#include <algorithm>
#include <any>
#include <cmath>

UI::RTWindow::RTWindow(QWidget* parent)
  : QWidget(parent)
  , scopeWindow(new Oscilloscope::Scope(this))
  , layout(new QVBoxLayout)
  , scopeGroup(new QWidget(this))
{
  auto* scopeLayout = new QHBoxLayout();
  scopeLayout->setContentsMargins(0, 0, 0, 0);
  scopeLayout->addWidget(scopeWindow);
  scopeGroup->setLayout(scopeLayout);

  layout->setContentsMargins(0, 0, 0, 0);
  layout->addWidget(scopeGroup, 1);
  setLayout(layout);

  setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
  setMinimumSize(400, 300);
  resize(700, 500);
}

void UI::RTWindow::mousePressEvent(QMouseEvent* event)
{
  if (event->button() == Qt::LeftButton) {
    m_dragging = true;
    m_dragPos = event->globalPos() - frameGeometry().topLeft();
    event->accept();
  }
}

void UI::RTWindow::mouseMoveEvent(QMouseEvent* event)
{
  if (m_dragging && (event->buttons() & Qt::LeftButton)) {
    move(event->globalPos() - m_dragPos);
    event->accept();
  }
}

void UI::RTWindow::mouseReleaseEvent(QMouseEvent* event)
{
  if (event->button() == Qt::LeftButton) {
    m_dragging = false;
    event->accept();
  }
}

void UI::RTWindow::mouseDoubleClickEvent(QMouseEvent* event)
{
  if (event->button() == Qt::LeftButton) {
    if (isFullScreen()) {
      showNormal();
    } else {
      showFullScreen();
    }
    event->accept();
  }
}

void UI::Panel::updateChannelScale(IO::endpoint probe_info)
{
  const auto scale = scalesList->currentData().value<double>();
  m_realtime_display->getScope()->setChannelScale(probe_info, scale);
}

void UI::Panel::updateChannelOffset(IO::endpoint probe_info)
{
  const double chanoffset = offsetsEdit->text().toDouble()
      * offsetsList->currentData().value<double>();
  m_realtime_display->getScope()->setChannelOffset(probe_info, chanoffset);
}

void UI::Panel::updateChannelPen(IO::endpoint endpoint)
{
  QPen pen;
  pen.setColor(colorsList->currentData().value<QColor>());
  pen.setWidth(widthsList->currentData().value<int>());
  pen.setStyle(stylesList->currentData().value<Qt::PenStyle>());
  m_realtime_display->getScope()->setChannelPen(endpoint, pen);
}

void UI::Panel::updateChannelLabel(IO::endpoint probe_info)
{
  const QString chanlabel = QString::number(probe_info.block->getID()) + " "
      + QString(probe_info.block->getName().c_str()) + " "
      + scalesList->currentText();
  m_realtime_display->getScope()->setChannelLabel(probe_info, chanlabel);
}

void UI::Panel::updateWindowTimeDiv()
{
  m_realtime_display->getScope()->setDivT(timesList->currentData().value<int64_t>());
}

void UI::Panel::enableChannel()
{
  if (!activateButton->isChecked()) {
    return;
  }
  auto* chanblock = blocksListDropdown->currentData().value<IO::Block*>();
  auto chanport = channelsList->currentData().value<size_t>();
  auto chandirection = typesList->currentData().value<IO::flags_t>();
  const IO::endpoint endpoint {chanblock, chanport, chandirection};
  RT::OS::Fifo* probe_fifo = m_plugin->createProbe(endpoint);
  if (probe_fifo == nullptr) {
    ERROR_MSG("UI::Panel::enableChannel Unable to create probing channel for block {}",
              chanblock->getName());
    return;
  }
  m_realtime_display->getScope()->createChannel(endpoint, probe_fifo);
  updateChannelOffset(endpoint);
  updateChannelScale(endpoint);
  updateChannelPen(endpoint);
}

void UI::Panel::disableChannel()
{
  if (!activateButton->isChecked()) {
    return;
  }
  auto* chanblock = blocksListDropdown->currentData().value<IO::Block*>();
  auto chanport = channelsList->currentData().value<size_t>();
  auto chandirection = typesList->currentData().value<IO::flags_t>();
  const IO::endpoint probe {chanblock, chanport, chandirection};
  m_realtime_display->getScope()->removeChannel(probe);
  m_plugin->deleteProbe(probe);
}

void UI::Panel::activateChannel(bool active)
{
  const bool enable = active && blocksListDropdown->count() > 0 && channelsList->count() > 0;
  scalesList->setEnabled(enable);
  offsetsEdit->setEnabled(enable);
  offsetsList->setEnabled(enable);
  colorsList->setEnabled(enable);
  widthsList->setEnabled(enable);
  stylesList->setEnabled(enable);
  activateButton->setChecked(enable);
}

void UI::Panel::apply()
{
  auto* scope = m_realtime_display->getScope();
  scope->setMaxForce(force_1, force_2, force_3);
  scope->setAlpha(alpha);
  scope->setDist(dist);
  scope->setYScale();

  switch (tabWidget->currentIndex()) {
    case 0: applyChannelTab(); break;
    case 1: applyDisplayTab(); break;
    default: ERROR_MSG("UI::Panel::apply : invalid tab\n");
  }
}

void UI::Panel::buildChannelList()
{
  if (blocksListDropdown->count() <= 0) {
    return;
  }
  if (blocksListDropdown->currentIndex() < 0) {
    blocksListDropdown->setCurrentIndex(0);
  }
  auto* block = blocksListDropdown->currentData().value<IO::Block*>();
  if (block == nullptr) {
    return;
  }
  auto chanport = channelsList->currentData().value<size_t>();
  auto type = typesList->currentData().value<IO::flags_t>();
  channelsList->clear();
  for (size_t i = 0; i < block->getCount(type); ++i) {
    channelsList->addItem(QString(block->getChannelName(type, i).c_str()),
                          QVariant::fromValue(i));
  }
  channelsList->setCurrentIndex(channelsList->findData(QVariant::fromValue(chanport)));
  showChannelTab();
}

void UI::Panel::showTab(int index)
{
  switch (index) {
    case 0: showChannelTab(); break;
    case 1: showDisplayTab(); break;
    default: ERROR_MSG("UI::Panel::showTab : invalid tab\n");
  }
}

void UI::Panel::applyChannelTab()
{
  if (m_plugin == nullptr) {
    m_plugin = dynamic_cast<UI::Plugin*>(this->getHostPlugin());
  }
  if (m_plugin == nullptr) { return; }
  if (blocksListDropdown->count() <= 0 || channelsList->count() <= 0) { return; }
  auto* block = blocksListDropdown->currentData().value<IO::Block*>();
  if (block == nullptr) { return; }

  auto port = channelsList->currentData().value<size_t>();
  auto type = typesList->currentData().value<IO::flags_t>();
  const IO::endpoint probeInfo {block, port, type};
  auto* scope = m_realtime_display->getScope();
  scope->setPause(true);
  if (!activateButton->isChecked()) {
    scope->removeChannel(probeInfo);
    m_plugin->deleteProbe(probeInfo);
  } else {
    if (!scope->channelRegistered(probeInfo)) {
      RT::OS::Fifo* fifo = m_plugin->createProbe(probeInfo);
      if (fifo != nullptr) {
        scope->createChannel(probeInfo, fifo);
      }
    }
    updateChannelScale(probeInfo);
    updateChannelOffset(probeInfo);
    updateChannelPen(probeInfo);
    updateChannelLabel(probeInfo);
  }
  scope->replot();
  scope->setPause(false);
  syncChannelProperties();
  showChannelTab();
}

void UI::Panel::setForce(double f1, double f2, double f3){
  force_1 = f1;
  force_2 = f2;
  force_3 = f3;
}

void UI::Panel::setAlpha(double a){
  alpha = a;
}

void UI::Panel::setDist(double d){
  dist = d;
}

void UI::Panel::applyDisplayTab()
{
  auto* scope = m_realtime_display->getScope();
  scope->setMaxForce(force_1, force_2, force_3);
  scope->setAlpha(alpha);
  scope->setDist(dist);
  scope->setYScale();
  updateTrigger();
  updateWindowTimeDiv();
  scope->replot();
  showDisplayTab();
}

void UI::Panel::buildBlockList()
{
  Event::Object event(Event::Type::IO_BLOCK_QUERY_EVENT);
  m_ev_manager->postEvent(&event);
  auto blocklist = std::any_cast<std::vector<IO::Block*>>(event.getParam("blockList"));
  auto* previous_block = blocksListDropdown->currentData().value<IO::Block*>();
  blocksListDropdown->clear();
  for (auto* block : blocklist) {
    if (block->getName().find("Probe") != std::string::npos
        || block->getName().find("Recording") != std::string::npos)
    {
      continue;
    }
    blocksListDropdown->addItem(
        QString(block->getName().c_str()) + " " + QString::number(block->getID()),
        QVariant::fromValue(block));
  }
  blocksListDropdown->setCurrentIndex(
      blocksListDropdown->findData(QVariant::fromValue(previous_block)));
}

QWidget* UI::Panel::createChannelTab(QWidget* parent)
{
  auto* page = new QWidget(parent);
  auto* bttnLayout = new QGridLayout(page);

  // Row 1: block, type, channel, scale, offset
  auto* row1Layout = new QHBoxLayout;
  row1Layout->addWidget(new QLabel(tr("Channel:"), page));
  blocksListDropdown = new QComboBox(page);
  blocksListDropdown->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  blocksListDropdown->setSizeAdjustPolicy(QComboBox::AdjustToContents);
  QObject::connect(blocksListDropdown, QOverload<int>::of(&QComboBox::activated),
                   this, &UI::Panel::buildChannelList);
  row1Layout->addWidget(blocksListDropdown);

  typesList = new QComboBox(page);
  typesList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  typesList->setSizeAdjustPolicy(QComboBox::AdjustToContents);
  typesList->addItem("Output", QVariant::fromValue(IO::OUTPUT));
  typesList->addItem("Input", QVariant::fromValue(IO::INPUT));
  QObject::connect(typesList, QOverload<int>::of(&QComboBox::activated),
                   this, &UI::Panel::buildChannelList);
  row1Layout->addWidget(typesList);

  channelsList = new QComboBox(page);
  channelsList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  channelsList->setSizeAdjustPolicy(QComboBox::AdjustToContents);
  QObject::connect(channelsList, QOverload<int>::of(&QComboBox::activated),
                   this, &UI::Panel::showChannelTab);
  row1Layout->addWidget(channelsList);

  row1Layout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
  row1Layout->addWidget(new QLabel(tr("Scale:"), page));
  scalesList = new QComboBox(page);
  scalesList->setFont(QFont("DejaVu Sans Mono"));
  std::array<std::string, 6> unit_array = {"V", "mV", "µV", "nV", "pV", "fV"};
  size_t unit_array_index = 0;
  const std::array<double, 4> fixed_values = {10, 5, 2.5, 2};
  double value_scale = 1.0;
  const std::string formatting = "{:.1f} {}/div";
  double temp_value = 0.0;
  while (unit_array_index < unit_array.size()) {
    for (auto current_fixed_value : fixed_values) {
      temp_value = current_fixed_value * std::pow(1e3, unit_array_index) * value_scale;
      if (temp_value < 1) {
        unit_array_index++;
        if (unit_array_index >= 6) { break; }
        temp_value = current_fixed_value * std::pow(1e3, unit_array_index) * value_scale;
      }
      scalesList->addItem(
          QString(fmt::format(formatting, temp_value, unit_array.at(unit_array_index)).c_str()),
          current_fixed_value * value_scale);
    }
    value_scale = value_scale / 10.0;
  }
  row1Layout->addWidget(scalesList);

  row1Layout->addWidget(new QLabel(tr("Offset:"), page));
  offsetsEdit = new QLineEdit(page);
  offsetsEdit->setMaximumWidth(offsetsEdit->minimumSizeHint().width() * 2);
  offsetsEdit->setValidator(new QDoubleValidator(offsetsEdit));
  row1Layout->addWidget(offsetsEdit);
  offsetsList = new QComboBox(page);
  offsetsList->addItem("V", 1.0);
  offsetsList->addItem("mV", 1e-3);
  offsetsList->addItem(QString::fromUtf8("µV"), 1e-6);
  offsetsList->addItem("nV", 1e-9);
  offsetsList->addItem("pV", 1e-12);
  row1Layout->addWidget(offsetsList);

  // Row 2: color, width, style, enable button
  auto* row2Layout = new QHBoxLayout;
  row2Layout->setAlignment(Qt::AlignLeft);
  row2Layout->addWidget(new QLabel(tr("Color:"), page));
  colorsList = new QComboBox(page);
  colorsList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  colorsList->setSizeAdjustPolicy(QComboBox::AdjustToContents);
  QPixmap tmp(25, 25);
  for (size_t i = 0; i < Oscilloscope::penColors.size(); i++) {
    tmp.fill(Oscilloscope::penColors.at(i));
    colorsList->addItem(tmp, QString(Oscilloscope::color2string.at(i).data()),
                        Oscilloscope::penColors.at(i));
  }
  row2Layout->addWidget(colorsList);

  row2Layout->addWidget(new QLabel(tr("Width:"), page));
  widthsList = new QComboBox(page);
  widthsList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  widthsList->setSizeAdjustPolicy(QComboBox::AdjustToContents);
  tmp.fill(Qt::white);
  QPainter painter(&tmp);
  for (int i = 1; i < 6; i++) {
    painter.setPen(QPen(Oscilloscope::penColors.at(Oscilloscope::ColorID::Black), i));
    painter.drawLine(0, 12, 25, 12);
    widthsList->addItem(tmp, QString::number(i) + QString(" Pixels"), i);
  }
  row2Layout->addWidget(widthsList);

  row2Layout->addWidget(new QLabel(tr("Style:"), page));
  stylesList = new QComboBox(page);
  stylesList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  stylesList->setSizeAdjustPolicy(QComboBox::AdjustToContents);
  for (size_t i = 0; i < Oscilloscope::penStyles.size(); i++) {
    tmp.fill(Qt::white);
    painter.setPen(QPen(Oscilloscope::penColors.at(Oscilloscope::ColorID::Black),
                        3, Oscilloscope::penStyles.at(i)));
    painter.drawLine(0, 12, 25, 12);
    stylesList->addItem(tmp, QString(Oscilloscope::penstyles2string.at(i).data()),
                        QVariant::fromValue(Oscilloscope::penStyles.at(i)));
  }
  row2Layout->addWidget(stylesList);

  row2Layout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
  activateButton = new QPushButton("Enable Channel", page);
  activateButton->setCheckable(true);
  activateButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  QObject::connect(activateButton, &QPushButton::toggled, this, &UI::Panel::activateChannel);
  activateChannel(false);
  row2Layout->addWidget(activateButton);

  bttnLayout->addLayout(row1Layout, 0, 0);
  bttnLayout->addLayout(row2Layout, 1, 0);

  QObject::connect(blocksListDropdown, &QComboBox::currentTextChanged,
                   this, &UI::Panel::syncChannelProperties);
  QObject::connect(typesList, &QComboBox::currentTextChanged,
                   this, &UI::Panel::syncChannelProperties);
  QObject::connect(channelsList, &QComboBox::currentTextChanged,
                   this, &UI::Panel::syncChannelProperties);
  return page;
}

QWidget* UI::Panel::createDisplayTab(QWidget* parent)
{
  auto* page = new QWidget(parent);
  auto* displayTabLayout = new QGridLayout(page);

  auto* row1Layout = new QHBoxLayout;
  row1Layout->addWidget(new QLabel(tr("Time/Div:"), page));
  timesList = new QComboBox(page);
  timesList->setFont(QFont("DejaVu Sans Mono"));
  timesList->addItem("5 s/div",   QVariant::fromValue(5000000000LL));
  timesList->addItem("2 s/div",   QVariant::fromValue(2000000000LL));
  timesList->addItem("1 s/div",   QVariant::fromValue(1000000000LL));
  timesList->addItem("500 ms/div",QVariant::fromValue(500000000LL));
  timesList->addItem("200 ms/div",QVariant::fromValue(200000000LL));
  timesList->addItem("100 ms/div",QVariant::fromValue(100000000LL));
  timesList->addItem("50 ms/div", QVariant::fromValue(50000000LL));
  timesList->addItem("20 ms/div", QVariant::fromValue(20000000LL));
  timesList->addItem("10 ms/div", QVariant::fromValue(10000000LL));
  timesList->addItem("5 ms/div",  QVariant::fromValue(5000000LL));
  timesList->addItem("2 ms/div",  QVariant::fromValue(2000000LL));
  timesList->addItem("1 ms/div",  QVariant::fromValue(1000000LL));
  timesList->addItem(QString::fromUtf8("500 µs/div"), QVariant::fromValue(500000LL));
  timesList->addItem(QString::fromUtf8("200 µs/div"), QVariant::fromValue(200000LL));
  timesList->addItem(QString::fromUtf8("100 µs/div"), QVariant::fromValue(100000LL));
  timesList->addItem(QString::fromUtf8("50 µs/div"),  QVariant::fromValue(50000LL));
  timesList->addItem(QString::fromUtf8("20 µs/div"),  QVariant::fromValue(20000LL));
  timesList->addItem(QString::fromUtf8("10 µs/div"),  QVariant::fromValue(10000LL));
  timesList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  timesList->setSizeAdjustPolicy(QComboBox::AdjustToContents);
  row1Layout->addWidget(timesList);

  row1Layout->addWidget(new QLabel(tr("Refresh:"), page));
  refreshDropdown = new QComboBox(page);
  refreshDropdown->addItem("60 Hz",  QVariant::fromValue(Oscilloscope::FrameRates::HZ60));
  refreshDropdown->addItem("120 Hz", QVariant::fromValue(Oscilloscope::FrameRates::HZ120));
  refreshDropdown->addItem("240 Hz", QVariant::fromValue(Oscilloscope::FrameRates::HZ240));
  row1Layout->addWidget(refreshDropdown);

  row1Layout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
  row1Layout->addWidget(new QLabel(tr("Buffer Size (MB):"), page));
  sizesEdit = new QLineEdit(page);
  sizesEdit->setMaximumWidth(sizesEdit->minimumSizeHint().width() * 3);
  sizesEdit->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
  const auto total_bytes = static_cast<double>(
      m_realtime_display->getScope()->getDataSize() * sizeof(UI::sample));
  sizesEdit->setText(QString::number(total_bytes / 1e6));
  sizesEdit->setEnabled(false);
  row1Layout->addWidget(sizesEdit);

  auto* row2Layout = new QHBoxLayout;
  row2Layout->addWidget(new QLabel(tr("Edge:"), page));
  trigsGroup = new QButtonGroup(page);
  auto* off = new QRadioButton(tr("Off"), page);
  trigsGroup->addButton(off, Oscilloscope::Trigger::NONE);
  row2Layout->addWidget(off);
  auto* plus = new QRadioButton(tr("+"), page);
  trigsGroup->addButton(plus, Oscilloscope::Trigger::POS);
  row2Layout->addWidget(plus);
  auto* minus = new QRadioButton(tr("-"), page);
  trigsGroup->addButton(minus, Oscilloscope::Trigger::NEG);
  row2Layout->addWidget(minus);

  row2Layout->addWidget(new QLabel(tr("Channel:"), page));
  trigsChanList = new QComboBox(page);
  trigsChanList->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  trigsChanList->setSizeAdjustPolicy(QComboBox::AdjustToContents);
  row2Layout->addWidget(trigsChanList);

  row2Layout->addWidget(new QLabel(tr("Threshold:"), page));
  trigsThreshEdit = new QLineEdit(page);
  trigsThreshEdit->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
  trigsThreshEdit->setMaximumWidth(trigsThreshEdit->minimumSizeHint().width() * 3);
  trigsThreshEdit->setValidator(new QDoubleValidator(trigsThreshEdit));
  row2Layout->addWidget(trigsThreshEdit);
  trigsThreshList = new QComboBox(page);
  trigsThreshList->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
  trigsThreshList->addItem("V",  1.0);
  trigsThreshList->addItem("mV", 1e-3);
  trigsThreshList->addItem(QString::fromUtf8("µV"), 1e-6);
  trigsThreshList->addItem("nV", 1e-9);
  trigsThreshList->addItem("pV", 1e-12);
  row2Layout->addWidget(trigsThreshList);

  displayTabLayout->addLayout(row1Layout, 0, 0);
  displayTabLayout->addLayout(row2Layout, 1, 0);
  return page;
}

void UI::Panel::syncBlockInfo()
{
  buildBlockList();
  buildChannelList();
  showChannelTab();
}

void UI::Panel::showChannelTab()
{
  auto type = static_cast<IO::flags_t>(typesList->currentData().toInt());
  auto* block = blocksListDropdown->currentData().value<IO::Block*>();
  auto port = channelsList->currentData().value<size_t>();
  const IO::endpoint chan {block, port, type};
  auto* scope = m_realtime_display->getScope();
  const double scale = scope->getChannelScale(chan);
  double offset = scope->getChannelOffset(chan);
  scalesList->setCurrentIndex(static_cast<int>(round(4 * (log10(1 / scale) + 1))));
  int offsetUnits = 0;
  if (offset > 0.0 && offset < 1.0) {
    while (fabs(offset) < 1 && offsetUnits < offsetsList->count()) {
      offset *= 1000;
      offsetUnits++;
    }
  }
  offsetsEdit->setText(QString::number(offset));
  offsetsList->setCurrentIndex(offsetUnits);
  activateButton->setChecked(scope->channelRegistered(chan));
}

void UI::Panel::showDisplayTab()
{
  auto* scope = m_realtime_display->getScope();
  timesList->setCurrentIndex(timesList->findData(QVariant::fromValue(scope->getDivT())));

  auto* trigBtn = trigsGroup->button(static_cast<int>(scope->getTriggerDirection()));
  if (trigBtn != nullptr) { trigBtn->setChecked(true); }

  IO::endpoint trigger_endpoint = scope->getTriggerEndpoint();
  trigsChanList->clear();
  std::vector<IO::endpoint> endpoint_list;
  if (m_plugin == nullptr) {
    m_plugin = dynamic_cast<UI::Plugin*>(this->getHostPlugin());
  }
  if (m_plugin != nullptr) {
    endpoint_list = m_plugin->getTrackedEndpoints();
  }
  for (const auto& endpoint : endpoint_list) {
    std::string direction_str = endpoint.direction == IO::INPUT ? "INPUT" : "OUTPUT";
    trigsChanList->addItem(
        QString(endpoint.block->getName().c_str()) + " "
        + QString(direction_str.c_str()) + " "
        + QString::number(endpoint.port),
        QVariant::fromValue(endpoint));
  }
  trigsChanList->addItem("<None>");
  trigsChanList->setCurrentIndex(trigsChanList->findData(QVariant::fromValue(trigger_endpoint)));

  int trigThreshUnits = 0;
  double trigThresh = scope->getTriggerThreshold();
  if (trigThresh * std::pow(10, -3 * trigsThreshList->count() - 1) < 1) {
    trigThreshUnits = 0;
    trigThresh = 0;
  } else {
    while (fabs(trigThresh) < 1 && trigThreshUnits < trigsThreshList->count()) {
      trigThresh *= 1000;
      ++trigThreshUnits;
    }
  }
  trigsThreshList->setCurrentIndex(trigThreshUnits);
  trigsThreshEdit->setText(QString::number(trigThresh));
  sizesEdit->setText(
      QString::number(static_cast<double>(scope->getDataSize() * sizeof(UI::sample)) / 1e6));
}

void UI::Panel::screenshot()
{
  QwtPlotRenderer renderer;
  renderer.exportTo(m_realtime_display->getScope(), "screenshot.pdf");
}

void UI::Panel::removeBlockChannels(IO::Block* block)
{
  m_realtime_display->getScope()->removeBlockChannels(block);
  if (m_plugin == nullptr) {
    return;
  }
  m_plugin->deleteAllProbes(block);
}

void UI::Panel::syncChannelProperties()
{
  IO::endpoint probe_info {};
  probe_info.block = blocksListDropdown->currentData().value<IO::Block*>();
  probe_info.direction = typesList->currentData().value<IO::flags_t>();
  probe_info.port = channelsList->currentData().value<size_t>();

  auto* scope = m_realtime_display->getScope();
  if (!scope->channelRegistered(probe_info)) {
    return;
  }
  colorsList->setCurrentIndex(colorsList->findData(scope->getChannelColor(probe_info)));
  widthsList->setCurrentIndex(widthsList->findData(scope->getChannelWidth(probe_info)));
  stylesList->setCurrentIndex(
      stylesList->findData(QVariant::fromValue(scope->getChannelStyle(probe_info))));
  double offset = scope->getChannelOffset(probe_info);
  const double scale = scope->getChannelScale(probe_info);
  scalesList->setCurrentIndex(static_cast<int>(round(4 * (log10(1 / scale) + 1))));
  int offsetUnits = 0;
  if (offset * std::pow(10, -3 * offsetsList->count() - 3) < 1) {
    offset = 0;
    offsetUnits = 0;
  } else {
    while (fabs(offset) < 1 && offsetUnits < offsetsList->count()) {
      offset *= 1000;
      offsetUnits++;
    }
  }
  offsetsEdit->setText(QString::number(offset));
  offsetsList->setCurrentIndex(offsetUnits);
}

void UI::Panel::updateTrigger()
{
  auto* scope = m_realtime_display->getScope();
  scope->setTriggerDirection(
      static_cast<Oscilloscope::Trigger::trig_t>(trigsGroup->checkedId()));
  scope->setTriggerThreshold(trigsThreshEdit->text().toDouble()
      * trigsThreshList->currentData().value<double>());
}

void UI::Panel::adjustDataSize()
{
  auto* scope = m_realtime_display->getScope();
  const double size_mb = sizesEdit->text().toDouble();
  const size_t size = static_cast<size_t>(size_mb * 1e6 / sizeof(UI::sample));
  if (size > 0) {
    scope->setDataSize(size);
  }
  sizesEdit->setText(
      QString::number(static_cast<double>(scope->getDataSize() * sizeof(UI::sample)) / 1e6));
}

UI::Panel::Panel(QMainWindow* main_window, Event::Manager* ev_manager)
    : Widgets::Panel(std::string(UI::MODULE_NAME), main_window, ev_manager)
{
  setWhatsThis("UI Plugin");
  createGUI(UI::get_default_vars(), {});

  m_plugin = dynamic_cast<UI::Plugin*>(this->getHostPlugin());
  m_ev_manager = ev_manager;

  // Create the scope window eagerly so createDisplayTab can query its state
  m_realtime_display = new UI::RTWindow(nullptr);

  // Build tab widget and add to panel layout
  tabWidget = new QTabWidget(this);
  tabWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
  QObject::connect(tabWidget, &QTabWidget::currentChanged, this, &UI::Panel::showTab);
  tabWidget->addTab(createChannelTab(this), "Channel");
  tabWidget->addTab(createDisplayTab(this), "Display");

  // Apply / Screenshot / Show buttons
  auto* bttnLayout = new QHBoxLayout();
  applyButton = new QPushButton("Apply", this);
  QObject::connect(applyButton, &QPushButton::released, this, &UI::Panel::apply);
  settingsButton = new QPushButton("Screenshot", this);
  QObject::connect(settingsButton, &QPushButton::released, this, &UI::Panel::screenshot);
  auto* showButton = new QPushButton("Show Graph", this);
  QObject::connect(showButton, &QPushButton::released, this, &UI::Panel::showRealTimeDisplay);
  bttnLayout->addWidget(applyButton);
  bttnLayout->addWidget(settingsButton);
  bttnLayout->addWidget(showButton);

  auto* widget_layout = dynamic_cast<QVBoxLayout*>(this->layout());
  widget_layout->addWidget(tabWidget);
  widget_layout->addLayout(bttnLayout);

  qRegisterMetaType<IO::Block*>("IO::Block*");
  QObject::connect(this, &UI::Panel::updateBlockInfo,    this, &UI::Panel::syncBlockInfo);
  QObject::connect(this, &UI::Panel::updateBlockChannels,this, &UI::Panel::removeBlockChannels);

  adjustDataSize();
  showDisplayTab();
  this->updateBlockInfo();
  this->buildChannelList();
  m_realtime_display->getScope()->replot();

  resizeMe();
}

void UI::Panel::showRealTimeDisplay()
{
  m_realtime_display->show();
}

void UI::Panel::hideRealTimeDisplay()
{
  m_realtime_display->hide();
}

UI::Component::Component(Widgets::Plugin* hplugin)
    : Widgets::Component(hplugin,
                         std::string(UI::MODULE_NAME),
                         UI::get_default_channels(),
                         UI::get_default_vars())
{
  RT::OS::getFifo(this->fifo, 16384 * sizeof(UI::sample));
  dynamic_cast<UI::Plugin*>(hplugin)->setDefaultFifo(this->fifo.get());
}

void UI::Component::execute()
{
  switch (this->getState()) {
    case RT::State::EXEC:
      sample.time = RT::OS::getTime();
      sample.value = this->readinput(0);
      this->fifo->writeRT(&sample, sizeof(UI::sample));
      break;
    case RT::State::INIT:
      this->setState(RT::State::EXEC);
      break;
    case RT::State::MODIFY: {
      auto* plugin = dynamic_cast<UI::Plugin*>(this->getHostPlugin());
      auto* panel  = plugin->getUIPanel();
      panel->setForce(
        getValue<double>(UI::PARAMETER::MAX_FORCE_1),
        getValue<double>(UI::PARAMETER::MAX_FORCE_2),
        getValue<double>(UI::PARAMETER::MAX_FORCE_3));
      panel->setAlpha(getValue<double>(UI::PARAMETER::ALPHA));
      panel->setDist(getValue<double>(UI::PARAMETER::DIST));
      break;
    }
    case RT::State::PERIOD:
      break;
    case RT::State::PAUSE:
      break;
    case RT::State::UNPAUSE:
      this->setState(RT::State::EXEC);
      break;
    default:
      break;
  }
}

UI::Plugin::Plugin(Event::Manager* ev_manager)
    : Widgets::Plugin(ev_manager, std::string(UI::MODULE_NAME))
{
}

void UI::Plugin::setDefaultFifo(RT::OS::Fifo* fifo)
{
  m_default_fifo = fifo;
}

RT::OS::Fifo* UI::Plugin::getDefaultFifo()
{
  return m_default_fifo;
}

UI::Panel* UI::Plugin::getUIPanel()
{
  return dynamic_cast<UI::Panel*>(this->getPanel());
}

void UI::Plugin::receiveEvent(Event::Object* event) {
  auto* module_panel = dynamic_cast<UI::Panel*>(this->getPanel());
  switch (event->getType()) {
    case Event::Type::RT_THREAD_INSERT_EVENT:
    case Event::Type::RT_DEVICE_INSERT_EVENT:
      //module_panel->updateBlockInfo();
      break;
    case Event::Type::RT_THREAD_REMOVE_EVENT:
      //module_panel->updateBlockChannels(
          //std::any_cast<RT::Thread*>(event->getParam("thread")));
      //module_panel->updateBlockInfo();
      break;
    case Event::Type::RT_DEVICE_REMOVE_EVENT:
      //module_panel->updateBlockChannels(
          //std::any_cast<RT::Device*>(event->getParam("device")));
      //module_panel->updateBlockInfo();
      break;
    default:
      break;
  }
}

void UI::Component::flushFifo()
{
  while (this->fifo->read(&sample, sizeof(UI::sample)) > 0) {
  }
}

UI::Plugin::~Plugin()
{
  std::vector<Event::Object> unloadEvents;
  for (auto& registry_entry : this->m_component_registry) {
    unloadEvents.emplace_back(Event::Type::RT_THREAD_REMOVE_EVENT);
    unloadEvents.back().setParam(
        "thread",
        std::any(static_cast<RT::Thread*>(registry_entry.component.get())));
  }
  this->getEventManager()->postEvent(unloadEvents);
}

RT::OS::Fifo* UI::Plugin::createProbe(IO::endpoint probe_info)
{
  auto probe_loc = std::find_if(this->m_component_registry.begin(),
                                this->m_component_registry.end(),
                                [&](const registry_entry_t& entry)
                                { return entry.endpoint == probe_info; });
  if (probe_loc != this->m_component_registry.end()) {
    return probe_loc->component->getFifoPtr();
  }
  const std::string comp_name =
      fmt::format("{} Probe for Block {} Channel {} {} with Id {} ",
                  std::string(UI::MODULE_NAME),
                  probe_info.block->getName(),
                  probe_info.direction == IO::OUTPUT ? "Output " : "Input ",
                  probe_info.port,
                  probe_info.block->getID());
  this->m_component_registry.push_back(
      {probe_info, std::make_unique<UI::Component>(this)});
  UI::Component* measuring_component =
      this->m_component_registry.back().component.get();
  measuring_component->setActive(/*act=*/true);
  RT::block_connection_t connection;
  connection.src = probe_info.block;
  connection.src_port_type = probe_info.direction;
  connection.src_port = probe_info.port;
  connection.dest = measuring_component;
  connection.dest_port = 0;
  std::vector<Event::Object> events;
  events.emplace_back(Event::Type::RT_THREAD_INSERT_EVENT);
  events.back().setParam(
      "thread", std::any(static_cast<RT::Thread*>(measuring_component)));
  events.emplace_back(Event::Type::IO_LINK_INSERT_EVENT);
  events.back().setParam("connection", std::any(connection));
  this->getEventManager()->postEvent(events);
  return measuring_component->getFifoPtr();
}

void UI::Plugin::deleteProbe(IO::endpoint probe_info)
{
  auto probe_loc = std::find_if(this->m_component_registry.begin(),
                                this->m_component_registry.end(),
                                [&](const registry_entry_t& entry)
                                { return entry.endpoint == probe_info; });
  if (probe_loc == this->m_component_registry.end()) {
    return;
  }
  UI::Component* measuring_component = probe_loc->component.get();
  Event::Object event(Event::Type::RT_THREAD_REMOVE_EVENT);
  event.setParam("thread",
                 std::any(static_cast<RT::Thread*>(measuring_component)));
  this->getEventManager()->postEvent(&event);
  this->m_component_registry.erase(probe_loc);
}

void UI::Plugin::deleteAllProbes(IO::Block* block)
{
  std::vector<IO::endpoint> all_endpoints;
  for (auto& entry : this->m_component_registry) {
    if (entry.endpoint.block == block) {
      all_endpoints.push_back(entry.endpoint);
    }
  }
  for (auto endpoint : all_endpoints) {
    this->deleteProbe(endpoint);
  }
}

void UI::Plugin::setProbeActivity(IO::endpoint endpoint, bool activity)
{
  auto probe_loc = std::find_if(this->m_component_registry.begin(),
                                this->m_component_registry.end(),
                                [&](const registry_entry_t& entry)
                                { return entry.endpoint == endpoint; });
  if (probe_loc == this->m_component_registry.end()) {
    return;
  }
  const Event::Type event_type = activity
      ? Event::Type::RT_THREAD_PAUSE_EVENT
      : Event::Type::RT_THREAD_UNPAUSE_EVENT;
  Event::Object activity_event(event_type);
  activity_event.setParam("thread",
                          static_cast<RT::Thread*>(probe_loc->component.get()));
  this->getEventManager()->postEvent(&activity_event);
}

std::vector<IO::endpoint> UI::Plugin::getTrackedEndpoints()
{
  std::vector<IO::endpoint> result;
  result.reserve(this->m_component_registry.size());
  for (const auto& entry : this->m_component_registry) {
    result.push_back(entry.endpoint);
  }
  return result;
}

void UI::Plugin::setAllProbesActivity(bool activity)
{
  std::vector<Event::Object> events;
  events.reserve(this->m_component_registry.size());
  const Event::Type event_type = activity
      ? Event::Type::RT_THREAD_PAUSE_EVENT
      : Event::Type::RT_THREAD_UNPAUSE_EVENT;
  for (const auto& entry : this->m_component_registry) {
    events.emplace_back(event_type);
    events.back().setParam("thread",
                           static_cast<RT::Thread*>(entry.component.get()));
  }
  this->getEventManager()->postEvent(events);
}

UI::Component* UI::Plugin::getProbeComponentPtr(IO::endpoint endpoint)
{
  auto iter = std::find_if(this->m_component_registry.begin(),
                           this->m_component_registry.end(),
                           [&](const registry_entry_t& entry)
                           { return entry.endpoint == endpoint; });
  if (iter == this->m_component_registry.end()) {
    return nullptr;
  }
  return iter->component.get();
}

///////// DO NOT MODIFY BELOW //////////

std::unique_ptr<Widgets::Plugin> createRTXIPlugin(Event::Manager* ev_manager)
{
  return std::make_unique<UI::Plugin>(ev_manager);
}

Widgets::Panel* createRTXIPanel(QMainWindow* main_window,
                                Event::Manager* ev_manager)
{
  return new UI::Panel(main_window, ev_manager);
}

std::unique_ptr<Widgets::Component> createRTXIComponent(
    Widgets::Plugin* host_plugin)
{
  return std::make_unique<UI::Component>(host_plugin);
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
