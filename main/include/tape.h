#ifndef TAPE_H
#define TAPE_H

#include <cstdint>

#include "direction.h"

class Tape
{
public:
    Tape() noexcept = default;
    Tape(Tape &&) noexcept = default;
    Tape(const Tape &) = default;
    Tape &operator=(Tape &&) noexcept = default;
    Tape &operator=(const Tape &) = default;
    virtual ~Tape() = default;

    virtual std::uint32_t read() const = 0;
    virtual void write(std::uint32_t value) = 0;
    virtual bool move_tape(Direction dir) = 0;
    virtual void reset() = 0;
};

#endif // TAPE_H
