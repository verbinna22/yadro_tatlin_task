#ifndef RADIX_SORT_H
#define RADIX_SORT_H

#include <cstdint>
#include <limits>

#include "tape.h"

constexpr int MAX_DIGITS = 32;

void radix_sort(Tape &in, Tape &out, Tape &t1, Tape &t0, Tape &src, int log_max_value, std::int32_t min_value = std::numeric_limits<std::int32_t>::min());

#endif // RADIX_SORT_H
