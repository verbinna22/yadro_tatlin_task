#include "sort.h"

#include <cstdint>
#include <limits>

#include "merge_sort.h"
#include "radix_sort.h"
#include "util.h"

void tape_sort(Tape &in, Tape &out, std::span<Tape *, TMP_TAPE_NUMBER> tmp_tapes) { // TODO: speed up
    std::uint64_t size = 0;
    int log_max_value = 0;
    std::int64_t max_value = std::numeric_limits<std::int64_t>::min();
    std::int64_t min_value = std::numeric_limits<std::int64_t>::max();
    // TODO: min value
    tape_for_each(in, [&size, &log_max_value, &max_value, &min_value](auto number) {
        ++size;
        max_value = std::max(max_value, static_cast<std::int64_t>(number));
        min_value = std::min(min_value, static_cast<std::int64_t>(number));
        // constant 2 was set up experimentally
        while ((1ULL << (log_max_value / 2)) < static_cast<std::uint64_t>(max_value - min_value)) {
            ++log_max_value;
        }
    });
    in.reset();
    if ((1ULL << log_max_value) < size) {
        radix_sort(in, out, *tmp_tapes[0], *tmp_tapes[1], *tmp_tapes[2], log_max_value, static_cast<std::int32_t>(min_value));
    } else {
        merge_sort(in, out, tmp_tapes);
    }
}
