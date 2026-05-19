#ifndef GEN_TEST_H_
#define GEN_TEST_H_

#include <rtxi/gen/generator.h>
#include <iostream>
#include <vector>

class GeneratorTest : public Generator {
    public:
        GeneratorTest();
        GeneratorTest(double freq, uint64_t n_repeat,
                        uint64_t isi_len, double isi_data,
                        uint64_t if_len, double if_data,
                        uint64_t task_len, double dt,
                        uint64_t rr_len, double rr_data,
                        double amplitude);

        double get() override;

        void init(double freq, uint64_t n_repeat,
                        uint64_t isi_len, double isi_data,
                        uint64_t if_len, double if_data,
                        uint64_t task_len, double dt,
                        uint64_t rr_len, double rr_data,
                        double amplitude);

        double set_output(int index);

    private:
        double m_freq;
        double m_amplitude;
        uint64_t m_n_repeat;
        uint64_t m_isi_len;
        double m_isi_data;
        uint64_t m_if_len;
        double m_if_data;
        uint64_t m_task_len;
        uint64_t m_rr_len;
        double m_rr_data;
        uint64_t m_repeat_tracker;
        uint64_t m_total_len;
        double m_output;
};

#endif
