# Mod menu stage: camera and slow world (2026-12-19)

What the game did when the mod menu put the character in its middle.

## Slow world

- `MISC::SET_TIME_SCALE(float)` slows everything, the player too (tested at 0.35 and 0.1 on LarpCity).
- `TASK::SET_ANIM_RATE(ped, rate, 0, false)` and `PED::SET_PED_MOVE_RATE_OVERRIDE(ped, rate)` (every frame) both
  return without error but change nothing visible on the slowed player.
- `PLAYER::_SPECIAL_ABILITY_ACTIVATE(player index, 0)`: the world runs on at normal speed (1.2.2-dev.3170).
- No call that slows only the world is known, so the slow-world test was removed in 1.2.2-dev.3201 (maybe
  later).

## Wall check

- `SHAPETEST` line probe from the character to the camera (flags 1 | 16) finds glass doors and walls; the result's
  hit point comes back packed or padded, both are read.

## Opened while running (2026-12-22)

- Reported: opened while running, the character runs out of the picture. The camera was aimed once, at the place of
  the opening. It now follows them as it follows a rolling car, and they are turned to the front again once they stand.
- Not measured yet: how far they run on although the controls are blocked and `TASK_TURN_PED_TO_FACE_COORD` was given
  (`mod menu stage: the character ran on N m` in `styles.log`).

## Head below the page's tabs (2026-12-23, answered another way 2026-12-27)

- The tabs of the page Shops stood across the picture at 24 to 28.5 % of the height, over the character's face. The
  camera looked higher on that page to bring the head below them, so the character sank by about a fifth of the
  picture when the page opened; that was not wanted.
- Now the tabs run along the top edge (2.6 to 7.4 %), above the head, and the camera is the same on every page.

## Sharp on a scaled screen (2026-12-27)

- A runner that does not tell Windows it knows the display scale gets its windows stretched: at 4K and 175 % the
  menu was drawn at 2194 x 1234 and enlarged. The threads of the mod's windows now hold a `ScreenPixelScope`.

## Not seen on Linux (issue 998, 2026-12-27)

- Wine leaves a popup as large as the screen to the Linux window manager, which keeps the active fullscreen window
  above every "always on top" one. The menu was open and took keys, but lay behind the game. Smaller windows (the
  mod's messages) are not handed over and stay visible.
- Seen with a test program under Wine 9 with KWin and with Openbox (X11): without an owner the window is covered, with
  the game's window as its owner it is on top in both. `ui/wine_window.cpp` sets the owner, in Wine only.
- Not tried: the game itself on Linux, Proton, Wayland without X11.

## Keys (2026-12-23)

- Larp More Better 0.9 (2026-12-27, read from `larp_runtime.dll` 0.9.1): the runner's code is in that library, and
  `larp.exe` imports no `GetAsyncKeyState`, so a key filter on the program's imports found nothing (`ui.log`:
  "GetAsyncKeyState no, GetKeyState no"). The library asks `GetAsyncKeyState` for every key from 8 to 0xFE
  (`+0x4A2770`, called by `+0x1247F0`, once per poll at `+0x11E020`), makes the pad buttons and the keyboard of that
  one list, and hands both to the game (`+0x130370`; Esc is bound to the pad's Menu button). Raw input is only the
  mouse there. So the filter goes into the library's import where there is one (`game/module_imports.hpp`): the keys of
  the random look panel, the mod's key combos and the Esc held to close the pause menu work as on the other runners.
- While the mod's window is open the mod also answers the game's three questions to a reading: slot 14 key count, 15
  key state, 22 gamepad state (`ui/pad_press.cpp`), so nothing made of the mouse arrives either. That pauses while the
  window holds Esc for the game.
- The pad's mask does not stop the keyboard: the runners make a pad of it themselves through `GetAsyncKeyState`. A
  panel of the mod that uses keys must hide them there too (`gui_hide_panel_keys`), or arrow up also opens the phone
  and Esc the pause menu.
