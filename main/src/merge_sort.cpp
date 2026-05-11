#include "merge_sort.h"
#include <cstdint>
#include <limits>
#include "direction.h"
#include "tape_copy.h"

static void merge(Tape &in1, Tape &in2, Tape &out, std::uint64_t size1, std::uint64_t size2);

void merge_sort(Tape &in, Tape &out, std::span<Tape *, TMP_TAPE_NUMBER> tmp_tapes) {
    std::uint64_t busy = 0;
    Tape *to_copy = tmp_tapes[TMP_TAPE_NUMBER - 1];
    Tape *to_save = tmp_tapes[TMP_TAPE_NUMBER - 2];
    tape_for_each(in, [&to_save, &busy, &to_copy, &tmp_tapes](std::uint32_t number){
        to_save->write(number);
        for (int i = 0; i < static_cast<int>(std::numeric_limits<uint64_t>::digits); ++i) {
            std::uint64_t saved = (1ULL << i);
            if (busy & saved) {
                merge(*to_save, *tmp_tapes[static_cast<std::size_t>(i)], *to_copy, saved, saved);
                std::swap(to_copy, to_save);
            } else {
                tape_for_each_n(*to_save, [&tmp_tapes, &i](auto num){
                    tmp_tapes[static_cast<std::size_t>(i)]->write(num);
                    tmp_tapes[static_cast<std::size_t>(i)]->move_tape(Direction::RIGHT);
                }, saved);
                to_save->reset();
                tmp_tapes[static_cast<std::size_t>(i)]->reset();
                busy++;
                break;
            }
        }
    });
    std::uint64_t written_to_save = 0;
    for (int i = 0; i < TMP_TAPE_NUMBER - 2; ++i) {
        std::uint64_t saved = (1ULL << i);
        if (busy & saved) {
            if (written_to_save) {
                merge(*to_save, *tmp_tapes[static_cast<std::size_t>(i)], *to_copy, written_to_save, saved);
                std::swap(to_copy, to_save);
                written_to_save += saved;
            } else {
                tape_for_each_n(*tmp_tapes[static_cast<std::size_t>(i)], [&to_save](auto number){
                    to_save->write(number);
                    to_save->move_tape(Direction::RIGHT);
                }, saved);
                to_save->reset();
                tmp_tapes[static_cast<std::size_t>(i)]->reset();
                written_to_save = saved;
            }
        }
    }
    tape_for_each_n(*to_save, [&out](std::uint32_t number){
        out.write(number);
        out.move_tape(Direction::RIGHT);
    }, written_to_save);
}

static void merge(Tape &in1, Tape &in2, Tape &out, std::uint64_t size1, std::uint64_t size2) {
    std::uint32_t num1 = in1.read();
    std::uint32_t num2 = in2.read();
    while (size1 && size2) {
        if (num1 <= num2) {
            out.write(num1);
            in1.move_tape(Direction::RIGHT);
            out.move_tape(Direction::RIGHT);
            num1 = in1.read();
            --size1;
        } else {
            out.write(num2);
            in2.move_tape(Direction::RIGHT);
            out.move_tape(Direction::RIGHT);
            num2 = in2.read();
            --size2;
        }
    }
    while (size1) {
        out.write(num1);
        in1.move_tape(Direction::RIGHT);
        out.move_tape(Direction::RIGHT);
        num1 = in1.read();
        --size1;
    }
    while (size2) {
        out.write(num2);
        in2.move_tape(Direction::RIGHT);
        out.move_tape(Direction::RIGHT);
        num2 = in2.read();
        --size2;
    }
    in1.reset();
    in2.reset();
    out.reset();
}
