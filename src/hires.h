// High-resolution drawing of scaled sprites (the hero walking in the
// distance): the game shrinks a sprite by leaving out lines and columns
// (DrawObjectScaled). The native draw records each such sprite here, unscaled,
// with its place on the 640x480 screen; when the picture is shown at a larger
// window size, the host draws it again from the full sprite at the output
// resolution. The game's own picture (and every screenshot) stays as it is.
//
// Occlusion is taken from the finished low-resolution frame: a screen pixel
// shows the sprite if the game drew the sprite there and the pixel still has
// that colour, or if the game left it out (dropped column, transparent edge)
// but the depth mask let the sprite through and the pixel still has the
// colour from before the sprite was drawn.
#pragma once

#include <cstdint>
#include <vector>

namespace hires {

struct Sprite {
	uint32_t key = 0;            // the object record's linear address
	int x0 = 0, y0 = 0, w = 0, h = 0; // drawn rectangle on the screen
	int srcW = 0, srcH = 0;      // the unscaled sprite
	std::vector<uint8_t> src;    // srcW*srcH colour indices, 0 = transparent
	std::vector<float> sx, sy;   // source position of each screen column / line centre
	uint8_t map[256];            // colour as drawn (shading table)
	std::vector<int16_t> drawn;  // per rectangle pixel: colour the game drew, -1 none
	std::vector<uint8_t> before; // back buffer before the sprite was drawn
	std::vector<uint8_t> allowed; // the depth mask lets the sprite through
	std::vector<uint8_t> vis;    // filled by prepare(): sprite on top at this pixel
};

// set by the host when the output is larger than 640x480
extern bool enabled;
// --hires-soft: each output pixel averages the sprite area under it (smooth
// edges like the xbr filter) instead of sharp bilinear texels
extern bool soft;

// a scaled sprite was drawn (replaces the record of the same object)
void record(Sprite &&s);
// the object was drawn some other way
void forget(uint32_t key);
// the back buffer was copied to the screen: what was recorded since is
// shown now (until then the screen shows the previous frame)
void commit();
// the host takes a picture of the screen: the sprites shown now go with it
void latch();
void clear();
bool any();

// before filtering: decide visibility against the final frame (vram, 640x480
// indices), drop sprites the frame no longer shows, and put the background
// back where the sprite is visible in `base` (640x480 ARGB, the frame)
void prepare(const uint8_t *vram, const uint32_t pal[256], uint32_t *base);
// after filtering: draw the sprites into `out` (640*factor x 480*factor)
void composite(const uint32_t pal[256], uint32_t *out, int factor);

} // namespace hires
