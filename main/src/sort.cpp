#include "sort.h"
#include <cstdint>

void sort(const Tape &in, Tape &out, std::span<Tape, TMP_TAPE_NUMBER> tmp_tapes) {
    std::uint64_t size = 0;
    int log_max_value = 0;
    // TODO: determine in size & log max value
    if ((1ULL << log_max_value) < size) {
        // TODO: radix sort
    } else {
        // TODO: merge sort
    }
}
