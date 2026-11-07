// Borland Pascal CRT unit (segment 20).
#include "native.h"

namespace native {
namespace {

// procedure Delay(ms: Word)   (20:0A17)
// The original counts down a loop calibrated at start-up; here the time is
// waited for directly while interrupts keep running.
void Delay(Ctx &c) {
	uint16_t ms = c.argW(6);
	if (ms)
		c.m.waitUntilUs(c.m.nowUs() + (uint64_t)ms * 1000);
}

Register reg({
	{"Delay", 20, 0x0A17, 2, FAR | NO_VERIFY, Delay},
});

} // namespace
} // namespace native
