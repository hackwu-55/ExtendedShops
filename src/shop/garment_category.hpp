// ExtendedShops - what an NPC garment is worn together with. The game takes off what does not go with a garment by its
// category: the kit property D4A5BD74, else the category in the kit's record. Many NPC garments lack the property, and
// the category in their record says nothing about other clothes: the swimsuit 07A0507C stayed on under a T-shirt and
// shone through it, a game swimsuit and a T-shirt take each other off (2026-12-27). They get the category their game
// garments have; engine and scripts both ask the function hooked here.
#pragma once

#include <cstdint>
#include <string>

namespace extshops {

bool hook_garment_category(uintptr_t image_base, std::string& details);

} // namespace extshops
