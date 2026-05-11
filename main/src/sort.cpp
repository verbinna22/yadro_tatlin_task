#include "sort.h"
#include <cstdint>
#include <iostream>
#include "merge_sort.h"
#include "radix_sort.h"
#include "tape_copy.h"

void tape_sort(Tape &in, Tape &out, std::span<Tape *, TMP_TAPE_NUMBER> tmp_tapes) { // TODO: speed up
    std::uint64_t size = 0;
    int log_max_value = 0;
    // TODO: min value
    tape_for_each(in, [&size, &log_max_value](auto number) {
        ++size;
        while ((1ULL << log_max_value) < static_cast<std::uint64_t>(number)) {
            ++log_max_value;
        }
    });
    in.reset(); // TODO
    if ((1ULL << log_max_value) < size) {
        radix_sort(in, out, *tmp_tapes[0], *tmp_tapes[1], *tmp_tapes[2], log_max_value);
    } else {
        merge_sort(in, out, tmp_tapes);
    }
}
