// ExtendedShops - whether a rack's tab can have changed just now, for the numbers on the tiles (tile_places.hpp).
//
// The game tells nobody when the player opens another tab: a tab's first garment bound out of turn in "All" is the only
// sign. Two other things bind one like that (2026-12-27, dev.4375): a purchase binds the garments anew from its start
// on, 0.3 s before the item is put in (18:49:22, tiles 7 to 13 read 1 2 1 1 2 3 4), and one step left from the first
// tile binds the last page at once, whatever tile it starts with (18:59:47, tiles 19 to 35 read 1 1 2 3 ...). Putting on
// a piece the player owns binds them anew too, without a purchase (20:29:13, tiles 4 to 9 read 1 to 6). Neither a move
// of the focus nor a confirm changes the tab, so the press before the tiles tells.
#pragma once

#include <atomic>
#include <cstdint>

namespace extshops {

class TabChange {
public:
    void note_staying(uint64_t now) { stayed_.store(now, std::memory_order_relaxed); } // an arrow, Enter, wear
    void note_other(uint64_t now) { other_.store(now, std::memory_order_relaxed); }    // any other key, a click
    void note_bought(uint64_t now) { bought_.store(now, std::memory_order_relaxed); }  // a purchase starts or is done
    // False: what the menu binds now belongs to the tab that was open before.
    bool possible(uint64_t now) const
    {
        const uint64_t stayed = stayed_.load(std::memory_order_relaxed);
        const uint64_t bought = bought_.load(std::memory_order_relaxed);
        const bool stays = stayed > other_.load(std::memory_order_relaxed) && now - stayed < kPressBindsWithinMs;
        return !stays && !(bought && now - bought < kBoughtBindsWithinMs);
    }

private:
    static constexpr uint64_t kPressBindsWithinMs = 1500, kBoughtBindsWithinMs = 3000;
    std::atomic<uint64_t> stayed_{0}, other_{0}, bought_{0};
};

} // namespace extshops
