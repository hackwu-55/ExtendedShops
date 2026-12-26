// The game reads the pad from the runner through Microsoft's GameInput: IGameInputReading::GetGamepadState. This finds
// that function's place in the runner's method table of a reading. The table is told by its form: a runner answers the
// keyboard and the gamepad, every other question goes to one function that says no. Header only for the tests.
#pragma once

#include <cstddef>
#include <cstdint>
#include <iterator>

namespace extshops {

// Places in IGameInputReading as Microsoft's header lists them (GameInput.h, version 0).
constexpr size_t kReadingInputKind = 3, kReadingFirstOther = 7, kReadingKeyCount = 14, kReadingKeyState = 15,
                 kReadingGamepadState = 22, kReadingMethods = 25;

template <typename IsCode>
bool is_pad_reading_table(const uintptr_t* table, IsCode is_code)
{
    const uintptr_t no = table[kReadingFirstOther];
    const uintptr_t answered[] = {table[kReadingKeyCount], table[kReadingKeyState], table[kReadingGamepadState]};
    for (size_t i = kReadingFirstOther; i < kReadingMethods; ++i)
        if (table[i] != no && i != kReadingKeyCount && i != kReadingKeyState && i != kReadingGamepadState)
            return false;
    for (size_t i = 0; i < std::size(answered); ++i)
        if (answered[i] == no || answered[i] == answered[(i + 1) % std::size(answered)] || !is_code(answered[i]))
            return false;
    return table[0] != no && table[kReadingInputKind] != no && is_code(no) && is_code(table[0]) &&
           is_code(table[kReadingInputKind]);
}

} // namespace extshops
