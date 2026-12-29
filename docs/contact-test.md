# Contact test (developer tool)

Do hands and faces meet in scenes of two people while a lead plays as somebody taller or smaller (issue 1028)? Such
scenes are made for Lucia's and Jason's own heights. Only with `developer=1`. Code:
`src/styles/kept_styles_contact_test.cpp`, `src/styles/contact_scenes.hpp`.

Stand on even ground with the other lead beside you and drop `contact_test.request` beside `ExtendedShops.ini`; within a
second it is read and deleted. The file holds words, an empty one means `all`:

| Word | What it does |
|---|---|
| `kiss`, `long_kiss`, `hug`, `fist_bump` | one of the game's own clips of Lucia and Jason, played on both |
| `hands` | the game's own hand holding, ten seconds; walk to see it moving |
| `as_it_is` | nothing is done about the height: what a player sees today |
| `shifted` | both keep their height; one goes up, the other down, by half of what is missing |
| `lead_height` | the played lead has its own height as long as the scene runs |
| `watch` | plays nothing, keeps the character's height (see "The lead's own height during a scene"); measures whenever the game itself plays a scene with the player, one of the greetings of the two leads, or hands or mouths of the two come together |
| `watch lead_height` | the same, with the lead's own height during the scene (not for a mere touch) |
| `bring` | puts the other lead before the player, face to face, for the game's own greeting; a watch goes on. Use it indoors: it does not look for ground, on a balcony it puts him behind the railing |
| `bring stay` | the same, and it stands still for a minute |
| `stop` | ends the test or the watch |

Without a scene or a way named, all of them run one after the other, about two minutes. A lead that plays as nobody gets
`as_it_is` only: run it once like that, its numbers are what the others are compared with.

`logs\styles.log` (`dev: contact test:`) gets a line per round: how near mouths and hands came, and how much higher the
lead's were. `dev\contact_test.tsv` has the places of mouth, hands, chest and feet of both, every 50 ms.

## Along with another test round

About six minutes, no walking, no buying, any build that holds this tool:

1. Lucia on even ground outdoors, Jason within a few steps, no menu, shop or car. The line `the other lead is not here`
   or `too far away` in the log means: not the place for it.
2. As herself (Play as off): drop an empty `contact_test.request`, wait for the line `dev: contact test: done`. Keep
   `dev\contact_test.tsv` under another name (`contact_test_lucia.tsv`): the next run starts the file anew.
3. Play as Bailey Moore (taller, 1.000 against 0.942), wait until the look is on, drop the empty file again, wait for
   `done`, keep the table as `contact_test_bailey.tsv`. One screenshot in each of the three ways of `kiss` helps.
4. The game's own scenes: see below.
5. Put the tables and `logs\styles.log` aside for whoever works on issue 1028.

Do not put a new build in while a round runs: both stand without gravity until its end, and a hot reload forgets that.

## The game's own scenes

The clips the test plays itself say little about a scene the game starts: it may place both in another way and
fit the feet to the ground. `watch` measures those. `dev\contact_watch.tsv` has the same columns as the other table, `scene` is the time
of day the scene began, `way` the way and the lead's height (`as_itself` when it plays as nobody). The file is added to,
never begun anew; it takes the first minute of a scene. `logs\styles.log` gets a line at the start, at the end and
whenever something changes.

The same scenes in three runs, each at the same place:

| Run | Lead | Words |
|---|---|---|
| 1 | as herself | `watch` |
| 2 | as Bailey Moore | `watch` |
| 3 | as Bailey Moore | `watch lead_height` |

1. The bed in the penthouse (prompt at 4.9, -950.8, heading 0.0): lie down, get up. The bed does not
   move, so the runs can be compared in world places: that stands for every scene with an object.
2. Jason beside her: greet him through the game's own prompt, several times (the game picks the greeting).
3. Sit down or lean somewhere, if the game offers it nearby.
4. `stop` after each run.

A scene that brings no line `watch: ... begins` is not told by any of the signs above: note its time and what it was, that
is a result too. In the penthouse Jason walked away and no prompt to greet him was seen (2026-12-28); 3 has not been
tried.

## The lead's own height during a scene

`src/styles/kept_styles_scene_height.cpp`, on (setting `play_as_scene_height`) whenever the lead plays as somebody of
another height; only `watch` alone and the rounds of the test hold it off. While the game plays an anim scene, a scripted scene or a greeting
with the lead, the lead goes over to its own height within half a second, and back after it while it walks, by 3 % of the height a second. `logs\styles.log`:
`scene height: a scene runs ...` and `scene height: the scene is over`.

Measured in the bed (dev.4417, Bailey Moore against Lucia, lying still): with the character's height the feet lie 36 to
38 mm beside Lucia's, mouth and hands 22 to 24 mm higher; with her own height all is within 6 mm sideways, the body 12
to 18 mm lower (why, is not known).

Tried with dev.4424 (2026-12-29, Bailey Moore, the bed): the height holds for the whole scene, also through a dressing;
the start falls into the cut of the camera, the growing at the end is hardly seen. Car and salon chair are no scene.

Tried with dev.4446 (2026-12-29, Shanese and Bailey Moore): the game's scripts ask for five kinds of anim scene at once
(31). The bed and the mirror are kind 1 from start to end. A held Ctrl makes the lead strike a pose (standing, leaning
on a railing, sitting at a pool): kind 4 for some seconds, then kind 1 inside a scenario, over only when the lead walks.
So kind 4 and whatever runs in a scenario are no scene here (`contact_scenes.hpp`), the lead keeps the character's height
in a pose. No scene at all: the phone, a rack in a store, freshening up at the basin.

Checked with dev.4450 (2026-12-29, both characters): poses in the street, at a railing and at a pool write no line, bed
and mirror one beginning and one end each, also the bed right after a pose (gone to by teleport, not on foot).

Still open:

- Greeting, kiss: Jason was not met in any round.
- Somebody much taller or smaller than the lead.

## Starting the game's own greeting

It needs a pad (a virtual one works), the right mouse button does nothing. With the other lead near: hold LT. The first
time it offers "Hang out" (Y), press it once; from then on LT offers the heart (B), Talk (X) and Hold hands (RT). Hold LT
and B together for about 1.2 s: hug and kiss come in turns. RT held is holding hands, also while walking. The game tells
hug and kiss only as an anim scene, without a clip name, and holding hands not at all.

Measured on 2026-12-29 (played as somebody 6 % taller, own height off / on, the lead herself): hug, mouth above the
other's 54 / 6 / 14 mm; kiss, closest mouths 14 / 21 / 16 mm (the game brings them together itself); hands need nothing.

The tallest and smallest people met so far (dev.4454, 2026-12-29; mouth above or below the other's at the closest
moment in mm, character's height / own height; the leads themselves: kiss 11 to 17 mm apart, hug 115 to 120):

| Lead as | Factor | Kiss apart | Hug apart | Hug, mouth |
|---|---|---|---|---|
| Lucia as Beu Bosses | 1.116 | 9 / 5 | 146 / 134 | +32 / -10 |
| Lucia as Strip Club Dancers | 0.884 | 33 / 13 | 119 / 129 | -38 / -8 |
| Jason as Bar Aviator1 | 0.890 | 14 / 5 | 110 / 123 | -52 / -45 |
| Jason as Vagrant | 0.918 | 11 / 8 | 109 / 118 | -43 / -40 |
| Jason as Clb Party 2 | 1.082 | 26 / 14 | 104 / 114 | -55 / -34 |
| both, Lucia 1.116 and Jason 0.890 | | 80 / 2 | 248 / 144 | +189 / -6 |
