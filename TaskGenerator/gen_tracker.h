#ifndef GEN_TRACKER_H_
#define GEN_TRACKER_H_

#include <rtxi/gen/generator.h>
#include <iostream>
#include <optional>
#include <vector>

class GeneratorTracker : public Generator {
    public:
        GeneratorTracker();
        GeneratorTracker(double freq, uint64_t n_repeat, uint64_t isi_len, uint64_t if_len,
                  uint64_t task_len, double dt, uint64_t rr_len);

        double get() override;
 
        void init(double freq, uint64_t n_repeat, uint64_t isi_len, uint64_t if_len,
                  uint64_t task_len, double dt, uint64_t rr_len);
                  
        std::optional<double> set_output(int index);

    private:
        double m_freq;
        uint64_t m_n_repeat;
        uint64_t m_isi_len;
        uint64_t m_if_len;
        uint64_t m_task_len;
        uint64_t m_rr_len;
        uint64_t m_repeat_tracker;
        uint64_t m_total_len;
        double m_output;
};

#endif // GEN_TRACKER_H_
