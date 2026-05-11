#ifndef TAPE_COPY_H
#define TAPE_COPY_H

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

#endif // TAPE_COPY_H
