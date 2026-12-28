// ExtendedShops - the mod's styles in a lead's stored appearance while another mod's face is on.
//
// Shops fill the lead's look from the stored appearance (outfit 3DB5F65A), not from the ped, and a load leaves the mod's
// styles out of it. The mod writes the whole look anew after its dressing, but never with a face that is not the lead's:
// then a clothing store left the lead bald, or gave back the tied-back hair of the studio (beside Mandy's ReLove,
// 2026-12-28). So only the mod's worn styles go in there, in place of what holds their place.
#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

namespace extshops {

struct StoredAppearanceChange {
    std::vector<uint32_t> take_out;
    std::vector<uint64_t> put_in; // the key in the low half, its tag in the high half
};

// `worn` and `stored` hold such entries, under the game's names. is_kept tells the mod's kept styles, one_place whether
// two styles cannot be worn together.
template <class IsKept, class OnePlace>
StoredAppearanceChange stored_appearance_change(const std::vector<uint64_t>& worn, const std::vector<uint64_t>& stored,
                                                IsKept is_kept, OnePlace one_place)
{
    const auto holds = [](const std::vector<uint64_t>& entries, uint32_t key) {
        return std::any_of(entries.begin(), entries.end(), [key](uint64_t e) { return uint32_t(e) == key; });
    };
    StoredAppearanceChange change;
    for (const uint64_t entry : worn) {
        const auto style = static_cast<uint32_t>(entry);
        if (!is_kept(style))
            continue;
        for (const uint64_t other : stored)
            if (const auto rival = static_cast<uint32_t>(other); !holds(worn, rival) && one_place(style, rival))
                change.take_out.push_back(rival);
        if (!holds(stored, style))
            change.put_in.push_back(entry);
    }
    return change;
}

} // namespace extshops
