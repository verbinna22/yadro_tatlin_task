#ifndef RADIX_SORT_H
#define RADIX_SORT_H

#include "tape.h"

constexpr int MAX_DIGITS = 32;

void radix_sort(Tape &in, Tape &out, Tape &t1, Tape &t0, Tape &src, Tape &tmp);

#endif // RADIX_SORT_H
