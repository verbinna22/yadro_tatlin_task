#ifndef MOCK_TAPE_H
#define MOCK_TAPE_H

#include <cstdint>
#include <vector>

#include "tape.h"

class MockTape : public Tape {
public:
    explicit MockTape(std::vector<std::uint32_t> &data);
    MockTape(MockTape &&) noexcept = default;
    MockTape(const MockTape &) = default;
    MockTape &operator=(MockTape &&) noexcept = delete;
    MockTape &operator=(const MockTape &) = delete;
    ~MockTape() = default;

    std::uint32_t read() override;
    void write(std::uint32_t value) override;
    bool move_tape(Direction dir) override;
    void reset() override;
private:
    std::vector<std::uint32_t> &data;
    std::uint64_t pos;
};

#endif // MOCK_TAPE_H
