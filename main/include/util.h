#ifndef TAPE_COPY_H
#define TAPE_COPY_H

#include <bit>

#include "direction.h"
#include "tape.h"

template<class F>
void tape_for_each(Tape &t, F f, Direction dir = Direction::RIGHT) {
    do {
        f(t.read());
    } while (t.move_tape(dir));
}

template<class F, class I>
void tape_for_each_n(Tape &t, F f, I n, Direction dir = Direction::RIGHT) {
    while (n--) {
        f(t.read());
        t.move_tape(dir);
    }
}

template<Direction dst_dir = Direction::RIGHT, Direction src_dir = Direction::RIGHT>
void copy_tape_n(Tape &dst, Tape &src, auto size) {
    tape_for_each_n(src, [&dst](auto num) {
            dst.write(num);
            dst.move_tape(dst_dir);
        }, size, src_dir);
}

template<class F, Direction dst_dir = Direction::RIGHT>
void tape_transform(Tape &src, Tape &dst, F f) {
    tape_for_each(src, [&f, &dst](auto num){
        dst.write(f(num));
        dst.move_tape(dst_dir);
    });
}

constexpr std::uint32_t swap_endian(std::uint32_t value) {
    if constexpr (std::endian::native == std::endian::big) {
        return value;
    } else {
        return ((value & 0x000000FF) << 24) |
               ((value & 0x0000FF00) << 8)  |
               ((value & 0x00FF0000) >> 8)  |
               ((value & 0xFF000000) >> 24);
    }
}

constexpr std::uint32_t operator"" _big(unsigned long long val) {
    return swap_endian(static_cast<std::uint32_t>(val));
}

#endif // TAPE_COPY_H
