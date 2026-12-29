# Model files: vertices, meshlets, index data

Part of the [modding notes](../modding-notes.md). Read off the game's garment models and written anew by esconvert
(`tools/esconvert/src/reskin/press.rs`, 2026-12-28), for whoever has to change how many vertices a model has.

- **Vertex data.** Its header lies at the start of the block's data: 23 words, one per kind of value, each
  `(offset / 2) << 8 | format`. At +0x60 the position's offset, +0x6C its axis, +0x70 its scale. The buffer's record
  names 52 offsets (u32) and, from +0xD0, the sizes.
- **Sizes** of vertex and index data stand at +8 of their records, in u32 words; the vertices' count takes the 0x80 bytes
  of the header in.
- **Index data**, in this order: the number of meshlets (u16), `0x8000`, the number of triangles (u32), the length of the
  vertex list (u32), 16 bytes per meshlet, the triangles, the vertex list.
- **The geometry's counts.** What a geometry points to at +0x40 names the index buffer at +0 and, from +8, the number of
  meshlets (u16), of triangles (u16) and the vertex list's length (24 bits, above 8 bits that are 0). They are the same
  numbers as in the index data (all 114 geometries looked at) and must agree.
- **A meshlet**: its number of vertices less one (7 bits) and of triangles less one (from bit 7 on; right for all 1328
  meshlets looked at), half-float radius, start in the vertex list, first triangle, the middle
  (three times 12 bits, `floor((x + 128) / 256 * 4095)`), a 20-bit cone for culling (0: never culled). At most 128
  vertices and 128 triangles. Each piece of a split meshlet needs its own sizes.
- **A triangle**: three times 7 bits, the vertices within the meshlet, and the meshlet's number from bit 21 on.
- **The number of vertices** stands once, in the vertex layout at +0x138 (what the buffer's record names at +0x40): from
  bit 10 on, below it how the first slots are packed (right for all 447 layouts looked at). A polo that had grown from
  3095 to 3817 vertices under the old number was torn (dev.4399 to 4409, 2026-12-28): the new vertices and the first 350
  or so. With this number put right alone it was whole (seen in the game).
- **A vertex's frame** (slot 4): 10 + 10 bits normal, 10 bits tangent, 2 bits (bit 30: which way the third direction
  points). The tangent is the angle `-2 pi a / 1024` from the first of two axes across the normal (Duff et al.,
  "Building an Orthonormal Basis, Revisited"; 0.2 degrees off the tangent of the texture in slot 30). These axes jump
  where the normal's z changes its sign, right at the breasts: a changed normal needs its angle counted anew.
- **Slots 9 and 11**: tangents of the other textures, unit vectors of three times 10 bits, across the normal.
- **Slot 33**: how fast each weight of the vertex (slots 16, 17) grows along the surface, for turning its normal when the
  bones move apart: the scale (half float), then a pair of bytes for each weight but the first, 7 or in the farthest
  level 3. `(byte / 255 - 1/2) * |scale|` is the growth per metre along the tangent and along the third direction. The
  mean of the triangles around the vertex, by size and by how much they face its way, gives the game's values to 5 %
  (median, 14 models). The scale's sign is a mark of unknown meaning, on 1 to 20 % of the vertices of some levels.
  Whatever changes weights, their order or the places has to work these out anew (`reskin/slopes.rs`). With the old
  ones beside new weights 50 of 668 sleeve vertices of the T-shirt `1DA98913` faced inwards on the body mb1 (computed
  with bones recorded in the game): black spots, seen there 2026-12-29. A garment without the slot is turned by its
  bones alone.
- **Growing.** The block map's byte +9 says how the physical pages are split: whole 64 KB pages, then the rest. Data up to
  64 KB does not cross a page border. Nothing lies across the border between the whole pages and the
  rest either (0 of 35 of the game's files): the game fills such a file up to whole pages.
  It reads the two into places of their own: a grown crop top whose vertices lay across the border stopped the game as it
  was drawn ("streamed resource map ... has a pointer ... outside its map", dev.4411, 2026-12-28; 5 of 21 copies).
  Behind the map's counts the file has exactly 8 bytes a piece (map + 0x10 + 8 for each virtual and physical piece). A file
  that grew from one physical piece to two made the game write the second over what lies behind and crash when it was read
  (dev.4412, 2026-12-28): a grown file keeps its pieces, one with a single physical piece is filled up to whole pages.
- **Hidden skin.** A garment's list of hidden zones counts from 0, the zone byte of the body's vertices from 1: a list's
  bit is one lower than the byte.
