#ifndef TAPE_COPY_H
#define TAPE_COPY_H

#include "direction.h"
#include "tape.h"

template<class F>
void tape_for_each(Tape &t, F f) {
    do {
        f(t.read());
    } while (t.move_tape(Direction::RIGHT));
}

template<class F, class I>
void tape_for_each_n(Tape &t, F f, I n) {
    while (n--) {
        f(t.read());
        t.move_tape(Direction::RIGHT);
    }
}

#endif // TAPE_COPY_H
