#include "gen_test.h"
#include <gsl/gsl_sf_trig.h>
#include <gsl/gsl_math.h>
#include <algorithm>
#include <cmath>
#include <QDebug>
#include <QGuiApplication>
#include <QRect>
#include <QScreen>

constexpr double TWOPI = 2 * M_PI;

GeneratorTest::GeneratorTest()
    : m_freq(1)
    , m_n_repeat(5)
    , m_isi_len(16)
    , m_signal_base(0)
    , m_if_len(2)
    , m_signal_offset(0)
    , m_task_len(100)
    , m_rr_len(2)
    , m_repeat_tracker(0)
    , m_total_len(0)
    , m_output(0)
    , m_alpha(0)
    , m_dist(0)
    , m_max_force(0)
    , m_amplitude(0)
    , m_y_range(0)
{
    setDeltaTime(1e-3);
}

GeneratorTest::GeneratorTest(double freq, uint64_t n_repeat,
                        uint64_t isi_len, double signal_base,
                        uint64_t if_len, double signal_offset,
                        uint64_t task_len, double dt,
                        uint64_t rr_len, double dist, 
                        double alpha, std::array<double, 3> max_forces)
    : m_freq(freq)
    , m_n_repeat(n_repeat)
    , m_isi_len(isi_len)
    , m_signal_base(signal_base)
    , m_if_len(if_len)
    , m_signal_offset(signal_offset)
    , m_task_len(task_len)
    , m_rr_len(rr_len)
    , m_repeat_tracker(0)
    , m_total_len(0)
    , m_output(0)
    , m_dist(dist)
    , m_alpha(alpha)
    , m_max_force(*std::max_element(max_forces.begin(), max_forces.end()))
    , m_amplitude(0)
    , m_y_range(0)
{
    setDeltaTime(dt);
}

void GeneratorTest::init(double freq, uint64_t n_repeat,
                        uint64_t isi_len, double signal_base,
                        uint64_t if_len, double signal_offset,
                        uint64_t task_len, double dt,
                        uint64_t rr_len, double dist, 
                        double alpha, std::array<double, 3> max_forces){
    m_freq = freq;
    m_max_force = *std::max_element(max_forces.begin(), max_forces.end());
    m_alpha = alpha;
    m_dist = dist;
    m_amplitude = ((10.0/(22.0*m_y_range/24.0)) * ((0.1 * m_max_force)));
    m_n_repeat = n_repeat;
    m_isi_len = isi_len;
    m_signal_base = signal_base;
    m_if_len = if_len;
    m_signal_offset = signal_offset;
    m_task_len = task_len;
    m_rr_len = rr_len;
    m_total_len = static_cast<uint64_t>((m_isi_len + m_if_len + m_task_len + m_rr_len) / dt);
    m_repeat_tracker = 0;
    setDeltaTime(dt);
    setIndex(0);

    const auto screens = QGuiApplication::screens();
    const int screenIdx = (screens.size() >= 2) ? 1 : 0;
    qDebug() << ((screens.size() >= 2) ? "There is a second monitor" : "There is not a second monitor");

    const double dpi_x = screens[screenIdx]->physicalDotsPerInchX() / 2.54;
    const double dpi_y = screens[screenIdx]->physicalDotsPerInchY() / 2.54;

    QRect monitor = screens[screenIdx]->geometry();

    double arc_len = 2 * std::tan((m_alpha / 2.0) * M_PI / 180.0) * m_dist * 100;
    double A = 0.25 * m_max_force - 0.05 * m_max_force;

    qDebug() << "setYScale: m_alpha=" << m_alpha << "m_dist=" << m_dist
           << "max_forces=" << max_forces[0] << max_forces[1] << max_forces[2]
           << "arc_len=" << arc_len << "A=" << A;

    if (arc_len == 0.0) {
        qDebug() << "setYScale: arc_len is 0, skipping scale update";
        return;
    }

    const double monitor_height_px = monitor.height();
    const double monitor_height_cm = monitor_height_px / dpi_y;
    m_y_range = monitor_height_cm * A / arc_len;

}

double GeneratorTest::get(){
    m_output = set_output(getIndex());
    if(getIndex() == static_cast<int>(m_total_len) - 1 && m_repeat_tracker < m_n_repeat - 1){
        setIndex(0);
        m_repeat_tracker++;
    }else{
        setIndex(getIndex() + 1);
    }
    return m_output;
}

double GeneratorTest::set_output(int index){
    double dt = getDeltaTime();
    if(index <= static_cast<int>(m_isi_len / dt)){
        return m_signal_base + ((10.0/(22.0*m_y_range/24.0)) * ((0 * m_max_force) - (m_y_range/24.0)));
    }else if(index <= static_cast<int>((m_isi_len + m_if_len) / dt)){
        return (m_signal_base + m_signal_offset) + ((10.0/(22.0*m_y_range/24.0)) * ((0.15 * m_max_force) - (m_y_range/24.0)));
    }else if(index <= static_cast<int>((m_isi_len + m_if_len + m_task_len) / dt)){
        int task_start = static_cast<int>((m_isi_len + m_if_len) / dt);
        return (m_amplitude * gsl_sf_sin(TWOPI * m_freq * dt * (index - task_start))) 
                + (m_signal_base + m_signal_offset) + ((10.0/(22.0*m_y_range/24.0)) * ((0.15 * m_max_force) - (m_y_range/24.0)));
    }else if(index <= static_cast<int>((m_isi_len + m_if_len + m_task_len + m_rr_len) / dt)){
        return (m_signal_base + m_signal_offset) + ((10.0/(22.0*m_y_range/24.0)) * ((0.15 * m_max_force) - (m_y_range/24.0)));
    }else{
        return (((10.0/22.0)*m_y_range/24) * ((0 * m_max_force) - (m_y_range/24)));
    }
}
