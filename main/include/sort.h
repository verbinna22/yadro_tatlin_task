#ifndef SORT_H
#define SORT_H

#include <span>

#include "merge_sort.h"
#include "tape.h"

void sort(const Tape &in, Tape &out, std::span<Tape, TMP_TAPE_NUMBER> tmp_tapes);

#endif // SORT_H
