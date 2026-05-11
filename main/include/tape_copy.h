#ifndef TAPE_COPY_H
#define TAPE_COPY_H

#include "direction.h"
#include "tape.h"

void tape_copy(Tape &src, Tape &dst, std::uint64_t size = 0);

template<class F>
void tape_for_each(Tape &t, F f) {
    do {
        f(t.read());
    } while (t.move_tape(Direction::LEFT));
}

template<class F, class I>
void tape_for_each_n(Tape &t, F f, I n) {
    while (n--) {
        f(t.read());
        t.move_tape(Direction::LEFT);
    }
}

#endif // TAPE_COPY_H
