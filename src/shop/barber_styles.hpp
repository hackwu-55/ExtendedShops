// ExtendedShops - which barber sells an NPC hairstyle or beard that suits it (ini barber_matching_hair, 2026-12-27).
// The table (generated/barber_styles.hpp, tools/gen_barber_styles.py) compares the styles with the cuts the game
// sells at each barber; a barber is known by where it stands. Every style is sold at one barber at least.
#pragma once

#include <cstdint>

namespace extshops {

constexpr int kNoBarber = -1;

// The barber at a place of the map, kNoBarber when none is near
int barber_at(float x, float y);
const char* barber_name(int barber);
// 1 sold there, 0 not; -1: the table does not say (no barber, or no NPC hairstyle or beard with a known 3D model)
int barber_sells(uint32_t kit, int barber);

} // namespace extshops
