// ExtendedShops - which tops are worn together: a T-shirt under a shirt, sweatshirt or hoodie. By the game's own table of
// what comes off for what (generated/top_layers.hpp, tools/gen_top_layers.py), which the garments of NPCs go by as well.
#pragma once

#include <cstdint>
#include <vector>

namespace extshops {

// Whether the game wears one of the two tops under the other. False for two of one layer, crop tops and tank tops.
bool are_tops_worn_together(uint32_t a, uint32_t b);

// Of `tops` (is_main_top) those that come off: the one put on last, `newest`, stays, and of the others what is worn
// together with all that stay. Without it the game's own top stays, for want of one the last in the list.
std::vector<uint32_t> tops_giving_way(const std::vector<uint32_t>& tops, uint32_t newest);

} // namespace extshops
