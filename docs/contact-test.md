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
| `watch` | plays nothing; writes a line whenever the game starts or ends a scene with the player, one of the clips above, or the leads' hands come together |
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
4. Optional: a file with the word `watch` for the rest of the round, `stop` at its end.
5. Put both tables and `logs\styles.log` aside for whoever works on issue 1028.

Do not put a new build in while a round runs: both stand without gravity until its end, and a hot reload forgets that.
The test only counts for the clips it plays itself. How the game's own scenes are told is what `watch` is for.
