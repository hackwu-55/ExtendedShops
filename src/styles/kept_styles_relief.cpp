// ExtendedShops - tight tops over a breast piercing at a clothing rack (fit/piercing_cover.hpp). The copies through which
// the piercing shows are made for the whole rack as soon as it opens, and a preview that was put on before its copy was
// there is dressed anew in place. The store builds the looks of the tiles beside the focused one ahead and puts such a look
// on as it is: a top stood there smooth until the player came back to it (2026-12-28).
#include "fit/copies.hpp"
#include "shop/native_aliases.hpp"
#include "shop/npc_garments.hpp"
#include "shop/rack_colours.hpp"
#include "shop/rack_overview.hpp"
#include "styles/kept_styles_internal.hpp"

#include <algorithm>
#include <cstdint>
#include <tuple>
#include <utility>
#include <vector>

namespace extshops::kept_styles_parts {
namespace {

// The rack's garments whose copies were not asked for yet: most come into the kit store only while the player looks around.
class RackReliefs {
public:
    void tick(EntityHandle lead)
    {
        if (const uint32_t asks = rack_list_asks(); asks != asks_) {
            asks_ = asks;
            left_.clear();
            if (const std::vector<TabItem>* const items = rack_list_asked_last())
                for (const TabItem& item : *items)
                    left_.push_back(item.item);
        }
        // a few a tick, round and round: each asks the kit store
        constexpr size_t kPerTick = 16;
        const size_t count = std::min(kPerTick, left_.size());
        if (!count)
            return;
        std::vector<uint32_t> some(left_.begin(), left_.begin() + std::ptrdiff_t(count));
        left_.erase(left_.begin(), left_.begin() + std::ptrdiff_t(count));
        copies_make_reliefs(lead.lo, lead.hi, some);
        left_.insert(left_.end(), some.begin(), some.end());
    }
    void forget()
    {
        left_.clear();
        asks_ = 0;
    }

private:
    uint32_t asks_ = 0;
    std::vector<uint32_t> left_;
};

// Looks once at each tile's garment when it is on the preview, and again after copies were registered.
void show_relief_on_preview()
{
    static uint32_t last = 0;
    static bool to_look_at = false;
    const uint32_t focused = focused_tile_this_tick();
    if (!focused)
        return;
    if (std::exchange(last, focused) != focused)
        to_look_at = true;
    if (copies_take_relief_news())
        to_look_at = true;
    if (!to_look_at || !(is_npc_garment(focused) || is_game_garment(focused)))
        return;
    const EntityHandle ped = store_ped_shown();
    bool worn = false;
    const uint32_t missing = copies_relief_missing(ped.lo, ped.hi, focused, worn);
    // once per focus, news and answer: why a top stays smooth (dev.4413: three did, nothing told why)
    static std::tuple<uint32_t, uint64_t, bool, uint32_t> told;
    if (const auto now = std::make_tuple(focused, ped.lo, worn, missing); std::exchange(told, now) != now)
        log("dev: top %08X on the preview %llX: %s, relief to put on %08X", focused,
            static_cast<unsigned long long>(ped.lo), worn ? "worn" : "not worn yet", missing);
    if (!worn)
        return; // its look is not on the preview yet
    if (missing && !rack_show_in_place(focused))
        return; // another garment is being put on: the next tick
    to_look_at = false;
    if (missing)
        log("top %08X shows the piercing now, it is put on the preview in place", focused);
}

} // namespace
} // namespace extshops::kept_styles_parts

namespace extshops {

void reliefs_tick()
{
    using namespace kept_styles_parts;
    static RackReliefs rack;
    copies_set_worn_pair(kept_styles_active_of_model(kLuciaModel), shop_menu_open() && !rack_kit_asked_for());
    // each step that can end this one (dev.4413: nothing told why no rack was made ahead)
    static std::tuple<uint32_t, bool, bool, uint32_t> told;
    if (const auto now =
            std::make_tuple(rack_lead_model(), shop_menu_open(), rack_leads_ped().valid(), rack_list_asks());
        std::exchange(told, now) != now)
        log("dev: reliefs: lead %08X, menu %d, the rack's ped known %d, lists asked %u", std::get<0>(now),
            int(std::get<1>(now)), int(std::get<2>(now)), std::get<3>(now));
    if (!is_lucia_model(rack_lead_model()))
        return;
    const EntityHandle played = current_player_ped(), served = rack_leads_ped();
    const EntityHandle lead = served.valid() ? served : played;
    copies_make_reliefs_of_worn(lead.lo, lead.hi);
    if (!shop_menu_open()) {
        rack.forget();
        return;
    }
    rack.tick(lead);
    show_relief_on_preview();
}

} // namespace extshops
