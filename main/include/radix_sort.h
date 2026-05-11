#ifndef RADIX_SORT_H
#define RADIX_SORT_H

#include <climits>
#include <cstdint>
#include "tape.h"

constexpr int MAX_DIGITS = 32;

void radix_sort(Tape &in, Tape &out, Tape &t1, Tape &t0, Tape &src, int log_max_value, std::int32_t min_value = INT_MIN);

#endif // RADIX_SORT_H
