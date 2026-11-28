# Frame profile of the retail 1.000 client in play (R-060 (6), 2026-11-27)

What the retail 1.000 client's CPU time goes to on the owner's PC, from the lab's Windows Performance Recorder trace
(`from_lab/r060/`, README section (6): 46,142 CPU samples with stacks, run `2026-11-27_r0601000_auto_4`), mapped to
retail 1.000 functions by the reconstruction (`scripts/sample_stacks.py`; names marked ? are guesses, confidence 0.85,
taken from the Tribes function of the same code). One machine, one scene: AMD OpenGL driver (`atioglxx.dll`), the game
in a DxWnd window, the community `mem.dll` loaded, the empty flat map, standing still, about 13.5 fps (74 ms a frame).

## 1. The three busy threads (all samples of the trace)
| thread | share of the process | whose | where its samples land |
|---|---|---|---|
| 29456 | 67 % | AMD's OpenGL driver (started by it; no game code on any stack) | `atioglxx.dll` 92 %, kernel 8 % |
| 20048 | 21 % | the game's own thread | `atioglxx.dll` 48 %, the exe 32 %, kernel 8 %, `opengl32.dll` 6 %, `ntdll` 5 %, DxWnd 0.8 % |
| 25468 | 11 % | AMD's OpenGL driver | `atioglxx.dll` 71 %, kernel 21 % |

The process takes about 97 % of ONE logical core (R-060 (2)) and the three shares add up to it: the threads mostly run
one after another, so a frame's time is about their sum. Of a 74 ms frame: about 58 ms in the driver's own threads,
about 10 ms of the game's thread inside driver, `opengl32` and kernel calls, about 5 ms in the game's own code.
**The game's own work is about 7 % of the frame.**

## 2. The game's thread: which retail code calls into the driver (share of that thread's 9,584 samples)
| share | retail function | what the samples are |
|---|---|---|
| 30.1 % (with callees) | 0x630674 `OpenGL::EmitPoly2Pass` ? | draws ONE polygon in two passes: texture, then lightmap blended over it |
| 21.7 % (with callees) | 0x5e7810 `GridRender::drawSquareOGL` ? | the terrain: one call per terrain square, through EmitPoly2Pass |
| 11.4 % | 0x62c5d0 `OpenGL::Surface::TextureCache::setTexture` ? | `glBindTexture` (return address 0x62c645) |
| 11.0 % | 0x62c664 `OpenGL::Surface::TextureCache::setLightmap` ? | `glBindTexture` (0x62c6db) |
| 13.3 % | 0x635174 `glVertex4fv` thunk | one call per vertex, per pass |
| 9.0 % | EmitPoly2Pass itself | `glBlendFunc` (0x630891, 0x630969): once per pass |
| 6.7 % | 0x6331b0 `glBegin` thunk | twice per polygon |
| 4.7 % | 0x448474, 0x448508 | the heap (malloc/free through `mem.dll` into `ntdll`) |
| about 12 % | `GridRender::buildPolyList`, `faceVisibility`, `getDistance`, ... ? | the terrain's own arithmetic (in the exe) |

So per terrain square and frame the game makes: bind the square's texture, set the blend function, begin, a texture
coordinate and a vertex per corner, end; bind the square's lightmap, set the blend function, begin, the corners again,
end. Every polygon changes the texture twice; nothing is batched.

## 3. Why two passes: the multitexture path is switched off on a present-day driver
Retail 1.000 holds the extension names `GL_SGIS_multitexture` and `GL_ARB_multitextureBOOGY` (strings of the exe; the
calls it resolves are `glMultiTexCoord2fvSGIS`, `glMultiTexCoord4fvSGIS`). The one-pass path (texture and lightmap in
one draw) is taken only when the driver lists the SGIS extension, a 1998 name that today's drivers no longer list; the
ARB name, which every driver lists, was made unmatchable on purpose by the developers ("BOOGY"). So on any current
card the OpenGL renderer draws all lightmapped polygons twice. The trace shows the two-pass branch running (the
`glBlendFunc` return addresses above are in it).

## 4. Readings (not tested)
- The frame rate here is held by the AMD driver's handling of this stream of tiny draws with a texture change before
  each (immediate mode, about one state change per three or four vertices), not by the game's arithmetic. The owner's
  observation that zooming in raises the frame rate fits: fewer terrain squares in view, fewer draws.
- Not known: whether another vendor's driver is as slow with the same stream; whether the Glide run of R-060 (4) was
  really drawn by nGlide (its thread shares equal the OpenGL run's to the percent: asked in R-061); the software
  renderer.
- Nothing is patched (owner: diagnose first). Candidates for later are collected in the reconstruction's
  after-reconstruction list.
