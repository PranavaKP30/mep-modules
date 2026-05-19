#include "gen_test.h"
#include <gsl/gsl_sf_trig.h>
#include <gsl/gsl_math.h>

constexpr double TWOPI = 2 * M_PI;

GeneratorTest::GeneratorTest()
    : m_freq(1)
    , m_amplitude(1)
    , m_n_repeat(5)
    , m_isi_len(16)
    , m_isi_data(0)
    , m_if_len(2)
    , m_if_data(15)
    , m_task_len(100)
    , m_rr_len(2)
    , m_rr_data(15)
    , m_repeat_tracker(0)
    , m_total_len(0)
    , m_output(0)
{
    setDeltaTime(1e-3);
}

GeneratorTest::GeneratorTest(double freq, uint64_t n_repeat,
                        uint64_t isi_len, double isi_data,
                        uint64_t if_len, double if_data,
                        uint64_t task_len, double dt,
                        uint64_t rr_len, double rr_data,
                        double amplitude)
    : m_freq(freq)
    , m_amplitude(amplitude)
    , m_n_repeat(n_repeat)
    , m_isi_len(isi_len)
    , m_isi_data(isi_data)
    , m_if_len(if_len)
    , m_if_data(if_data)
    , m_task_len(task_len)
    , m_rr_len(rr_len)
    , m_rr_data(rr_data)
    , m_repeat_tracker(0)
    , m_total_len(0)
    , m_output(0)
{
    setDeltaTime(dt);
}

void GeneratorTest::init(double freq, uint64_t n_repeat,
                        uint64_t isi_len, double isi_data,
                        uint64_t if_len, double if_data,
                        uint64_t task_len, double dt,
                        uint64_t rr_len, double rr_data,
                        double amplitude){
    m_freq = freq;
    m_amplitude = amplitude;
    m_n_repeat = n_repeat;
    m_isi_len = isi_len;
    m_isi_data = isi_data;
    m_if_len = if_len;
    m_if_data = if_data;
    m_task_len = task_len;
    m_rr_len = rr_len;
    m_rr_data = rr_data;
    m_total_len = static_cast<uint64_t>((m_isi_len + m_if_len + m_task_len + m_rr_len) / dt);
    m_repeat_tracker = 0;
    setDeltaTime(dt);
    setIndex(0);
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
        return m_isi_data;
    }else if(index <= static_cast<int>((m_isi_len + m_if_len) / dt)){
        return m_if_data;
    }else if(index <= static_cast<int>((m_isi_len + m_if_len + m_task_len) / dt)){
        int task_start = static_cast<int>((m_isi_len + m_if_len) / dt);
        return (m_amplitude * gsl_sf_sin(TWOPI * m_freq * dt * (index - task_start))) + m_if_data;
    }else if(index <= static_cast<int>((m_isi_len + m_if_len + m_task_len + m_rr_len) / dt)){
        return m_rr_data;
    }else{
        return 0;
    }
}
