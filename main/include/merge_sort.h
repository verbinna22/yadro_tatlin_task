#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include <span>

#include "tape.h"

constexpr int TMP_TAPE_NUMBER = 65;

void merge_sort(const Tape &in, Tape &out, std::span<Tape, TMP_TAPE_NUMBER> tmp_tapes);

#endif // MERGE_SORT_H
