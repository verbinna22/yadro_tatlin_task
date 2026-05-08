#include "tape_copy.h"
#include <cstdint>
#include "direction.h"

void tape_copy(Tape &src, Tape &dst, std::uint64_t size) {
    bool check_move = (size == 0);
    do {
        std::uint32_t num = src.read();
        dst.write(num);
        dst.move_tape(Direction::RIGHT);
    } while (src.move_tape(Direction::RIGHT) && (check_move || (--size)));
    src.reset();
    dst.reset();
}
