# Model files: vertices, meshlets, index data

Part of the [modding notes](../modding-notes.md). Read off the game's garment models and written anew by esconvert
(`tools/esconvert/src/reskin/press.rs`, 2026-12-28), for whoever has to change a model's mesh.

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
- **The number of vertices must stay the game's** (not proven yet, tried in dev.4410). It stands nowhere in a file. A polo
  that had grown from 3095 to 3817 vertices was torn (dev.4399 to 4409, 2026-12-28): laid over the photo, exactly the new
  vertices and the first 350 or so. That is what comes out when the moved vertices of a frame lie as normals (8 bytes)
  and then positions (16 bytes) in a place made for 3095: the normals of 722 new ones cover the first 361 positions.
  So new vertices take the places of others that flat cloth can do without. Ruled out as the cause: the counts beside the
  index data, a split meshlet's sizes, and the geometry's content name (8 bytes at +0x30, the low byte 0, the same for
  geometries with the same content; a name of its own changed nothing in dev.4409).
- **The physical block.** The block map's byte +9 says how the physical pages are split: whole 64 KB pages, then the rest. Data up to
  64 KB does not cross a page border.
- **Hidden skin.** A garment's list of hidden zones counts from 0, the zone byte of the body's vertices from 1: a list's
  bit is one lower than the byte.
