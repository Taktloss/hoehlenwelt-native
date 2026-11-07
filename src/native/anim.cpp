// Delta animations (segment 4): frame decoder for full-screen animations.
//
// Animation slot state in the data segment:
//   word  [0x306 + slot*2]          read position in the current buffer
//   byte  [0x30D + slot]            buffer index + 1 after the last frame
//   byte  [0x311 + slot]            current buffer index (1-based)
//   ptr   [0x1C4 + slot*0x50 + i*4] buffer i of the slot (i = 1..20)
//   word  [0x316]                   frame counter
#include "native.h"

namespace native {
namespace {

constexpr uint16_t G_ANIM_POS = 0x306;
constexpr uint16_t G_ANIM_LAST = 0x30D;
constexpr uint16_t G_ANIM_BUF = 0x311;
constexpr uint16_t G_ANIM_BUFFERS = 0x1C4;
constexpr uint16_t G_FRAME_COUNT = 0x316;
constexpr uint16_t G_VESA_WIN_SIZE_M1 = 0x0030;
constexpr uint16_t G_WINDOW_SEL = 0x012E;

// function AnimDecodeFrame(slot, frames, vsyncs: Byte): Boolean   (4:2C36)
//
// Decodes one frame of the slot's delta stream directly into the VESA
// window, starting in bank 0, then waits `vsyncs` retraces. Returns True
// when the stream is finished (code 0xFF); the slot then restarts.
//
// Codes: 0/1 skip 1, 2 skip u8, 3 skip u16, 4 one literal byte,
// 5 fill u8 count with byte, 6 fill u16 count with byte, 7 copy u8 count,
// 0xC7 next bank, 0xFD end of frame, 0xFE next buffer, 0xFF end of stream,
// any other code: copy u16 count bytes.
void AnimDecodeFrame(Ctx &c) {
	uint8_t vsyncs = c.argB(6), frames = c.argB(8), slot = c.argB(10);
	Machine &m = c.m;

	c.s16(G_FRAME_COUNT, (uint16_t)(c.g16(G_FRAME_COUNT) + frames));
	uint16_t pos = c.g16((uint16_t)(G_ANIM_POS + slot * 2));
	uint8_t buf = c.g8((uint16_t)(G_ANIM_BUF + slot));
	auto bufferPtr = [&](int i) { return c.gp((uint16_t)(G_ANIM_BUFFERS + slot * 0x50 + i * 4)); };
	// the original copies the buffer table at entry
	Ptr table[21];
	table[0] = bufferPtr(buf);
	for (int i = 2; i <= 20; i++)
		table[i - 1] = bufferPtr(i);

	uint16_t bankStep = (uint16_t)(0xFFFF / c.g16(G_VESA_WIN_SIZE_M1));
	uint16_t bank = 0;
	m.setBank(bank);

	Ptr dst{0, c.g16(G_WINDOW_SEL)};
	Ptr src = table[0] + pos;
	bool streamEnd = false;
	uint32_t base = m.selBase(dst.sel);
	auto put = [&](uint8_t v) {
		m.write8(base + dst.off, v);
		dst.off++;
	};
	auto get8 = [&]() {
		uint8_t v = c.rb(src);
		src.off++;
		return v;
	};
	auto get16 = [&]() {
		uint16_t v = c.rw(src);
		src.off += 2;
		return v;
	};
	auto copy = [&](uint16_t n) {
		for (uint16_t i = 0; i < n; i++)
			put(get8());
	};
	auto fill = [&](uint16_t n, uint8_t v) {
		for (uint16_t i = 0; i < n; i++)
			put(v);
	};

	for (;;) {
		uint8_t code = get8();
		if (code == 0xFD) {
			for (int i = 0; i < vsyncs; i++)
				m.waitUntilUs(m.nextRetraceUs());
			// the original's "dec frames; xor di,di; jne" never loops
			c.setArgB(8, (uint8_t)(frames - 1));
			break;
		}
		if (code == 0xFE) {
			src = table[buf];
			buf++;
			continue;
		}
		if (code == 0xFF) {
			streamEnd = true;
			break;
		}
		switch (code) {
		case 0xC7:
			bank = (uint16_t)(bank + bankStep);
			m.setBank(bank);
			dst.off = 0;
			break;
		case 0:
		case 1: dst.off++; break;
		case 2: dst.off = (uint16_t)(dst.off + get8()); break;
		case 3: dst.off = (uint16_t)(dst.off + get16()); break;
		case 4: put(get8()); break;
		case 5: {
			uint16_t w = get16();
			fill(w & 0xFF, (uint8_t)(w >> 8));
			break;
		}
		case 6: {
			uint16_t n = get16();
			fill(n, get8());
			break;
		}
		case 7: copy(get8()); break;
		default: copy(get16()); break;
		}
	}

	uint8_t result = 0;
	if (streamEnd) {
		result = 1;
		buf = 0xDE;
	}
	c.s8((uint16_t)(G_ANIM_LAST + slot), (uint8_t)(c.g8((uint16_t)(G_ANIM_BUF + slot)) + 1));
	c.s16((uint16_t)(G_ANIM_POS + slot * 2), src.off);
	c.s8((uint16_t)(G_ANIM_BUF + slot), buf);
	if (buf == 0xDE) {
		c.s16((uint16_t)(G_ANIM_POS + slot * 2), 0);
		c.s8((uint16_t)(G_ANIM_BUF + slot), 1);
	} else {
		c.s16((uint16_t)(G_ANIM_POS + slot * 2), (uint16_t)(src.off - bufferPtr(buf).off));
	}
	c.retB(result);
}

Register reg({
	{"AnimDecodeFrame", 4, 0x2C36, 6, FAR | RET_AL, AnimDecodeFrame},
});

} // namespace
} // namespace native
