// ExtendedShops - which barber sells an NPC hairstyle or beard that suits it (see the header).
#include "shop/barber_styles.hpp"

#include "generated/barber_styles.hpp"

#include <algorithm>
#include <iterator>

namespace extshops {

int barber_at(float x, float y)
{
    // Two of the barbers stand 147 m apart: half of that never takes one for the other
    constexpr float kNear = 73.0f;
    int nearest = kNoBarber;
    float best = kNear * kNear;
    for (size_t i = 0; i < std::size(kBarberPlaces); ++i) {
        const float dx = kBarberPlaces[i].x - x, dy = kBarberPlaces[i].y - y;
        if (const float d = dx * dx + dy * dy; d < best) {
            best = d;
            nearest = static_cast<int>(i);
        }
    }
    return nearest;
}

const char* barber_name(int barber)
{
    return barber >= 0 && barber < static_cast<int>(std::size(kBarberPlaces)) ? kBarberPlaces[barber].name : "";
}

int barber_sells(uint32_t kit, int barber)
{
    if (barber < 0 || barber >= static_cast<int>(std::size(kBarberPlaces)))
        return -1;
    const auto* found = std::lower_bound(std::begin(kBarberStyles), std::end(kBarberStyles), kit,
                                         [](const BarberStyle& s, uint32_t k) { return s.kit < k; });
    if (found == std::end(kBarberStyles) || found->kit != kit)
        return -1;
    return found->barbers >> barber & 1u ? 1 : 0;
}

} // namespace extshops
