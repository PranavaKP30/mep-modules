#include "gen_tracker.h"
#include <gsl/gsl_sf_trig.h>
#include <gsl/gsl_math.h>
#include <cmath>
#include <limits>

constexpr double TWOPI = 2 * M_PI;

GeneratorTracker::GeneratorTracker()
    : m_freq(1)
    , m_n_repeat(5)
    , m_isi_len(16)
    , m_if_len(2)
    , m_task_len(100)
    , m_rr_len(2)
    , m_repeat_tracker(0)
    , m_total_len(0)
    , m_output(0)
{
    setDeltaTime(1e-3);
}

GeneratorTracker::GeneratorTracker(double freq, uint64_t n_repeat, uint64_t isi_len, uint64_t if_len,
                  uint64_t task_len, double dt, uint64_t rr_len)
    : m_freq(freq)
    , m_n_repeat(n_repeat)
    , m_isi_len(isi_len)
    , m_if_len(if_len)
    , m_task_len(task_len)
    , m_rr_len(rr_len)
    , m_repeat_tracker(0)
    , m_total_len(0)
    , m_output(0)
{
    setDeltaTime(dt);
}

void GeneratorTracker::init(double freq, uint64_t n_repeat, uint64_t isi_len, uint64_t if_len,
                  uint64_t task_len, double dt, uint64_t rr_len){
    m_freq = freq;
    m_n_repeat = n_repeat;
    m_isi_len = isi_len;
    m_if_len = if_len;
    m_task_len = task_len;
    m_rr_len = rr_len;
    m_total_len = static_cast<uint64_t>((m_isi_len + m_if_len + m_task_len + m_rr_len) / dt);
    m_repeat_tracker = 0;
    setDeltaTime(dt);
    setIndex(0);
}

double GeneratorTracker::get(){
    auto result = set_output(getIndex());
    if(getIndex() == static_cast<int>(m_total_len) - 1 && m_repeat_tracker < m_n_repeat - 1){
        setIndex(0);
        m_repeat_tracker++;
    }else{
        setIndex(getIndex() + 1);
    }
    return result.value_or(std::numeric_limits<double>::quiet_NaN());
}

std::optional<double> GeneratorTracker::set_output(int index){
    double dt = getDeltaTime();
    int total_samples = static_cast<int>((m_isi_len + m_if_len + m_task_len + m_rr_len) / dt);
    int period_samples = static_cast<int>(std::round(1.0 / (dt)));
    if(index <= total_samples && period_samples > 0 && index % period_samples == 0){
        return 9.5;
    }else if(index <= total_samples){
        return 10.0;
    }
    return std::numeric_limits<double>::quiet_NaN();
}
