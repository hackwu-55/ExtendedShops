# Hair shape test (developer tool)

Long hair of a lead goes through the nape and back of a big or XXL body. The game keeps hair off a body with invisible
capsules, the `haircollisions_*` files (type 88, like the strands). Its asset map gives such a file to hoods, hats and
one wig (`wigsbob_fr1_000_straight_l05_non_sf_n_full`) as one of the model's parts. Does a hairstyle take one the same
way? Only with `developer=1`. Code: `src/dev/hair_shape_test.cpp`.

Drop `hair_shape.request` beside `ExtendedShops.ini`; within a second it is read and deleted. It holds hairstyles (8 hex
digits) and shapes (16 hex digits), for example `59A05B59 E5B081A3 1439EDCA0BA3A73B`. An empty file ends the test. Then
put the hairstyle on anew: the shapes are named when the look is built. `logs\fit.log` (`dev: hair shape test:`) says
which models were found and when the game got the longer list.

| Shape | File |
|---|---|
| `3CBD711009639867` | `haircollisions_fr1_shoulder` |
| `BE2DCE78A5014DB1` | `haircollisions_fr1_body` |
| `1439EDCA0BA3A73B` | `haircollisions_fb1_shoulder` |
| `EE5D780B65E0CB8E` | `haircollisions_fb1_lowerbody` |
| `EBFE02A5FE0DB51D` | `haircollisions_mb1_body` |
| `25B10DBDFE5DA9EC` | `haircollisions_mo1_shoulder` |

A round: play as Raina with `59A05B59`, photos of the nape from behind and from the side, standing and after ten seconds
of walking; first without the test, then with `haircollisions_mb1_body` (the largest, for a plain yes or no), then with
the two `fb1` ones. The same as Shanese with `mb1_body` and `mo1_shoulder`.
