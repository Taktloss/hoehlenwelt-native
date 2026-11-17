// Memory helpers of the game (segment 9).
#include "native.h"

namespace native {
namespace {

// procedure MemMove(var src, dst; count: Word)   (9:3F19)
// copies count div 4 dwords forward
void MemMove(Ctx &c) {
	Ptr src = c.argP(12), dst = c.argP(8);
	uint16_t n = (uint16_t)(c.argW(6) >> 2);
	for (uint16_t i = 0; i < n; i++)
		c.wd(dst, i * 4, c.rd(src, i * 4));
}

// procedure MemCopyToVram(var src, dst; count: Word)   (9:3E5E)
// copies count bytes forward (words, then the odd byte)
void MemCopyToVram(Ctx &c) {
	Ptr src = c.argP(12), dst = c.argP(8);
	uint16_t n = c.argW(6);
	for (uint16_t i = 0; i < n / 2; i++) {
		c.ww(dst, 0, c.rw(src));
		src.off = (uint16_t)(src.off + 2);
		dst.off = (uint16_t)(dst.off + 2);
	}
	if (n & 1)
		c.wb(dst, 0, c.rb(src));
}

Register reg({
	{"MemMove", 9, 0x3F19, 10, FAR, MemMove},
	{"MemCopyToVram", 9, 0x3E5E, 10, FAR, MemCopyToVram},
});

} // namespace
} // namespace native
