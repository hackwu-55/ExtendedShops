# Walk style test (developer tool)

Does the player's ped take the walk style of the character it plays as, and do the forearms of an XXL body then stay
outside its belly? Only with `developer=1`. Code: `src/styles/kept_styles_walk_style.cpp`, `src/styles/walk_styles.cpp`.

Drop `walk_style.request` beside `ExtendedShops.ini`; within a second it is read and deleted. One word:

| Word | What it does |
|---|---|
| `measure` | sets nothing: what a player sees today |
| `own` (or an empty file) | the set of animations of the character the lead plays as |
| `407F5545` | any set by its hash |
| `407F5545:754FE513` | the same, but asks for that motion first and waits for it, 5 seconds at most |
| `clear` | the lead's own set again |

Then ten seconds are measured. `logs\styles.log` (`dev: walk style:`) gets the set before, how far hands and elbows were
from the trunk's axis, on average and at the nearest, how far the lead walked, and the set after it: `shows` is the
one the animations use, `given` the one written. The set stays until `clear` or until the game makes the ped anew.

A round: play as Shanese, on even ground, `measure` standing and once more walking, `own`, the same again, then run,
aim, get into a car and out, and `clear`. The same with somebody of the lead's own build (Raina, a police officer).
