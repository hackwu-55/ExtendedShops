# Stance probe (developer tool)

Finds the places the game takes a lead's stance (how high the feet and the origin stand) from. Runs only with
`developer=1`. Code: the end of `src/styles/kept_styles_play_as_stance.cpp`; what is known: `docs/notes/dressing.md`.

Drop `stance.request` beside `ExtendedShops.ini`; it is read and deleted. One line:

- `walk 4`: lists every place up to four pointers (at most five) from the player's ped that holds a factor of the lead,
  its own or the played character's. Nothing is written. The walk reads 2 ms a tick, so a long one takes a while.
- `row 64`: the first 64 KB of the block behind `+38>+8>+20>+78`: every factor of the lead with what stands around it
  (0x50 bytes before, 0x30 after, the place in brackets), its start, and the fields of the block before
- `poke 1.000437 1F8`: writes the value at `+1F8` of that block, only where a factor stands
- `list`: what the places of the last walk hold now
- `put 0.945 3 7`: writes 0.945 (0.5 to 1.5) into the places 3 to 7 of the list

Each place is one line `dev: stance: place 3 = 0.9450 at +38>+8>+158>+298` in `logs\styles.log`: the pointers read one
after the other from the ped, then the place in the last block. `kinds` says what each block of the way is: the offset of its table of functions in
the game's image, `-` where it has none. Writing can crash the game (blocks are freed and used
again): write a few at a time.
