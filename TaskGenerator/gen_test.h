#ifndef GEN_TEST_H_
#define GEN_TEST_H_

#include <rtxi/gen/generator.h>
#include <array>
#include <iostream>
#include <vector>

class GeneratorTest : public Generator {
    public:
        GeneratorTest();
        GeneratorTest(double freq, uint64_t n_repeat,
                        uint64_t isi_len, double signal_base,
                        uint64_t if_len, double signal_offset,
                        uint64_t task_len, double dt,
                        uint64_t rr_len, double dist, 
                        double alpha, std::array<double, 3> max_forces); 

        double get() override;

        void init(double freq, uint64_t n_repeat,
                        uint64_t isi_len, double signal_base,
                        uint64_t if_len, double signal_offset,
                        uint64_t task_len, double dt,
                        uint64_t rr_len, double dist, 
                        double alpha, std::array<double, 3> max_forces);

        double set_output(int index); 

    private:
        double m_freq;
        double m_amplitude;
        uint64_t m_n_repeat;
        uint64_t m_isi_len;
        double m_signal_base;
        uint64_t m_if_len;
        double m_signal_offset;
        uint64_t m_task_len;
        uint64_t m_rr_len;
        uint64_t m_repeat_tracker;
        uint64_t m_total_len;
        double m_output;
        double m_alpha;
        double m_dist;
        double m_max_force;
        double m_y_range;
};

#endif
