// A press of the D-pad the mod makes for the player (the tile hops), for a player with a pad: a runner may keep the
// keyboard from the game (Larp More Better with keyboard and mouse off), so arrow keys never arrive (2026-12-26: the
// tattoo studio's camera stayed as it was and took 1.4 s for every press).
#pragma once

#include <windows.h>

namespace extshops {

// Holds the D-pad's button for the arrow key `vk` in what the game reads of the pad, in place of the player's own D-pad.
// False: the runner's pad reading was not found, or `vk` is no arrow key.
bool pad_press(WORD vk);
void pad_release(); // the game reads the pad as it is again; also at the unload

} // namespace extshops
