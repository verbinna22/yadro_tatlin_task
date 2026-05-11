#include "mock_tape.h"

MockTape::MockTape(std::vector<std::uint32_t> &data)
    : data(data),
      pos(0)
{}

std::uint32_t MockTape::read() {
    return data[pos];
}

void MockTape::write(std::uint32_t value) {
    data[pos] = value;
}

bool MockTape::move_tape(Direction dir) {
    switch (dir) {
        case Direction::LEFT:
            if (pos == 0) {
                return false;
            }
            pos--;
            break;
        
        case Direction::RIGHT:
            if (pos == data.size() - 1) {
                return false;
            }
            pos++;
            break;
    }
    return true;
}

void MockTape::reset() {
    pos = 0;
}

