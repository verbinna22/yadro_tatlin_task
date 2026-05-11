#include "merge_sort.h"
#include <cstdint>
#include <limits>
#include "direction.h"

static void merge(Tape &in1, Tape &in2, Tape &out, std::uint64_t size1, std::uint64_t size2);

void merge_sort(Tape &in, Tape &out, std::span<Tape *, TMP_TAPE_NUMBER> tmp_tapes) {
    std::uint64_t busy = 0;
    Tape *to_copy = tmp_tapes[TMP_TAPE_NUMBER - 1];
    Tape *to_save = tmp_tapes[TMP_TAPE_NUMBER - 2];
    do {
        std::uint32_t number = in.read();
        to_save->write(number);
        to_save->reset();
        for (int i = 0; i < static_cast<int>(std::numeric_limits<uint64_t>::digits); ++i) {
            std::uint64_t saved = (1ULL << i);
            if (busy & saved) {
                merge(*to_save, *tmp_tapes[static_cast<std::size_t>(i)], *to_copy, saved, saved);
                std::swap(to_copy, to_save);
                busy &= (~saved); // TODO: ++
            } else {
                for (std::uint64_t j = 0; j < saved; ++j) {
                    number = to_save->read();
                    tmp_tapes[static_cast<std::size_t>(i)]->write(number);
                    to_save->move_tape(Direction::RIGHT);
                    tmp_tapes[static_cast<std::size_t>(i)]->move_tape(Direction::RIGHT);
                }
                to_save->reset();
                tmp_tapes[static_cast<std::size_t>(i)]->reset();
                busy |= saved;
                break;
            }
        }
    } while (in.move_tape(Direction::RIGHT));
    std::uint64_t written_to_save = 0;
    for (int i = 0; i < TMP_TAPE_NUMBER - 2; ++i) {
        std::uint64_t saved = (1ULL << i);
        std::uint32_t number;
        if (busy & saved) {
            if (written_to_save) {
                merge(*to_save, *tmp_tapes[static_cast<std::size_t>(i)], *to_copy, written_to_save, saved);
                std::swap(to_copy, to_save);
                written_to_save += saved;
            } else {
                for (std::uint64_t j = 0; j < saved; ++j) {
                    number = tmp_tapes[static_cast<std::size_t>(i)]->read();
                    to_save->write(number);
                    to_save->move_tape(Direction::RIGHT);
                    tmp_tapes[static_cast<std::size_t>(i)]->move_tape(Direction::RIGHT);
                }
                to_save->reset();
                tmp_tapes[static_cast<std::size_t>(i)]->reset();
                written_to_save = saved;
            }
        }
    }
    for (std::uint64_t j = 0; j < written_to_save; ++j) {
        std::uint32_t number = to_save->read();
        out.write(number);
        to_save->move_tape(Direction::RIGHT);
        out.move_tape(Direction::RIGHT);
    }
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
