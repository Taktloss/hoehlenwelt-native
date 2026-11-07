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

Register reg({
	{"MemMove", 9, 0x3F19, 10, FAR, MemMove},
});

} // namespace
} // namespace native
