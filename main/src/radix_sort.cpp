#include "radix_sort.h"
#include <cstdint>
#include <limits>
#include "direction.h"

void radix_sort(Tape &in, Tape &out, Tape &t1, Tape &t0, Tape &src) { // TODO: refactor
    do {
        std::uint32_t num = in.read();
        src.write(num);
        src.move_tape(Direction::RIGHT);
    } while (in.move_tape(Direction::RIGHT));
    // src.reset();
    // in.reset();
    for (int i = 0; i < std::numeric_limits<uint32_t>::digits; ++i) { // TODO not all, zeros
        std::uint32_t mask = static_cast<std::uint32_t>(1ULL << i);
        std::uint64_t size_0 = 0;
        std::uint64_t size_1 = 0;
        do {
            std::uint32_t num = src.read();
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
        } while (src.move_tape(Direction::LEFT));
        // t1.reset();
        // t0.reset();
        // src.reset();
        for (std::uint64_t j = 0; j < size_0; ++j) {
            src.write(t0.read());
            src.move_tape(Direction::RIGHT);
            t0.move_tape(Direction::LEFT);
        }
        for (std::uint64_t j = 0; j < size_1; ++j) {
            src.write(t1.read());
            src.move_tape(Direction::RIGHT);
            t1.move_tape(Direction::LEFT);
        }
        // t1.reset();
        // t0.reset();
        // src.reset();
    }
    src.reset();
    do {
        std::uint32_t num = src.read();
        out.write(num);
        out.move_tape(Direction::RIGHT);
    } while (src.move_tape(Direction::RIGHT));
}
