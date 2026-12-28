# Walk style test (developer tool)

Does the player's ped take the walk style of the character it plays as, and do the forearms of an XXL body then stay
outside its belly? Only with `developer=1`. Code: `src/styles/kept_styles_walk_style.cpp`, `src/styles/walk_styles.cpp`.

Drop `walk_style.request` beside `ExtendedShops.ini`; within a second it is read and deleted. One word:

| Word | What it does |
|---|---|
| `measure` | sets nothing: what a player sees today |
| `own` (or an empty file) | the style of the character the lead plays as |
| `407F5545` | any style by its hash |
| `clear` | the lead's own style again |

Then ten seconds are measured. `logs\styles.log` (`dev: walk style:`) gets one line: how far hands and elbows were from
the trunk's axis, on average and at the nearest, and how far the lead walked. The style stays until `clear` or until the
game makes the ped anew.

A round: play as Shanese, on even ground, `measure` standing and once more walking, `own`, the same again, then run,
aim, get into a car and out, and `clear`. The same with somebody of the lead's own build (Raina, a police officer).
