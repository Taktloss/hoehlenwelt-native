// Shows what can be clicked in a room (F12, an option): the game keeps the
// clickable places of a room as rectangles. Everything else is dimmed, the
// places keep their colours and glow softly at the edge, the one under the
// mouse more. Drawn by the host over the finished picture; the game's own
// picture does not change.
#pragma once

#include <cstdint>
#include <vector>

struct Spot {
	int id;             // the hotspot's number in the game
	int x0, y0, x1, y1; // inclusive
	bool operator==(const Spot &o) const {
		return id == o.id && x0 == o.x0 && y0 == o.y0 && x1 == o.x1 && y1 == o.y1;
	}
};

struct SpotScene {
	std::vector<Spot> spots; // later ones win where they overlap, as in the game
	int hover = 0;           // id under the mouse, 0 none
	int top = 0, bottom = 400; // lines left alone above / from here on (inventory bar, status line)
	bool operator==(const SpotScene &o) const {
		return spots == o.spots && hover == o.hover && top == o.top && bottom == o.bottom;
	}
};

class SpotLayer {
public:
	static constexpr int W = 640, H = 400;
	// W x H ARGB, translucent
	const std::vector<uint32_t> &render(const SpotScene &scene);

private:
	std::vector<uint8_t> label_, near_, dist_;
	std::vector<uint32_t> out_;
};
