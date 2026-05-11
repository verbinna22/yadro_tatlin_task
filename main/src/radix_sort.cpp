#include "radix_sort.h"

#include <cstdint>

#include "direction.h"
#include "tape_copy.h"

static void copy_tape_n(Tape &src, Tape &t, std::uint64_t size);

void radix_sort(Tape &in, Tape &out, Tape &t1, Tape &t0, Tape &src, int log_max_value) {
    tape_for_each(in, [&src](auto num) {
        src.write(num);
        src.move_tape(Direction::RIGHT);
    });
    for (int i = 0; i < log_max_value; ++i) {
        std::uint32_t mask = static_cast<std::uint32_t>(1ULL << i);
        std::uint64_t size_0 = 0;
        std::uint64_t size_1 = 0;
        tape_for_each(src, [&mask, &t1, &size_1, &t0, &size_0](auto num) {
            Tape *dst;
            if (num & mask) {
                dst = &t1;
                if (size_1) {
                    dst->move_tape(Direction::RIGHT);
                }
                size_1++;
            } else {
                dst = &t0;
                if (size_0) {
                    dst->move_tape(Direction::RIGHT);
                }
                size_0++;
            }
            dst->write(num);
        }, Direction::LEFT);
        copy_tape_n(src, t0, size_0);
        copy_tape_n(src, t1, size_1);
    }
    src.reset();
    tape_for_each(src, [&out](auto num){
        out.write(num);
        out.move_tape(Direction::RIGHT);
    });
}

static void copy_tape_n(Tape &src, Tape &t, std::uint64_t size) {
    tape_for_each_n(t, [&src](auto num) {
            src.write(num);
            src.move_tape(Direction::RIGHT);
        }, size, Direction::LEFT);
}
