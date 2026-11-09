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

// 20:0A35  the calibrated delay loop (registers: DX:AX count, ES:DI the
// BIOS tick byte, BL its value): counts down until the count runs out (CF)
// or the timer interrupt changes the tick. Only the start-up calibration
// uses it now (Delay above waits for the time itself). Timed like the
// interpreter runs the original: five instructions per iteration, and as a
// spinning loop it idles 1 ms after about 2048 iterations (runSlice), so
// the calibrated count comes out about the same.
void DelayLoop(Ctx &c) {
	Regs r = c.entryRegs();
	uint32_t n = ((uint32_t)r.dx << 16) | r.ax;
	uint8_t bl = (uint8_t)r.bx;
	Ptr tick = P(r.es, r.di);
	uint32_t f = c.cpu.flags & ~(uint32_t)(F_CF | F_ZF | F_SF | F_OF | F_AF | F_PF);
	for (int k = 0;; k++) {
		c.m.cpu.icount += 3; // sub, sbb, jb
		bool out = n == 0;
		n--;
		if (out) {
			f |= F_CF | F_SF | F_AF | F_PF; // sbb dx, 0 from 0 with borrow: FFFF
			break;
		}
		c.m.cpu.icount += 2; // cmp, je
		if ((k & 2047) == 2047) {
			// end of the slice: timers, then the idle millisecond; a timer
			// interrupt raised here is taken before the next comparison
			c.m.servicePoint();
			c.m.waitIdle(1000);
		}
		uint8_t v = c.rb(tick);
		if (v != bl) {
			uint8_t d = (uint8_t)(bl - v);
			if (bl < v)
				f |= F_CF;
			if (d & 0x80)
				f |= F_SF;
			if (((bl ^ v) & (bl ^ d)) & 0x80)
				f |= F_OF;
			if ((bl ^ v ^ d) & 0x10)
				f |= F_AF;
			uint8_t p = (uint8_t)(d ^ (d >> 4));
			p ^= p >> 2;
			p ^= p >> 1;
			if (!(p & 1)) // even number of set bits
				f |= F_PF;
			break;
		}
	}
	c.cpu.set16(R_AX, (uint16_t)n);
	c.cpu.set16(R_DX, (uint16_t)(n >> 16));
	c.cpu.flags = f;
}

Register reg({
	{"Delay", 20, 0x0A17, 2, FAR | NO_VERIFY, Delay},
	{"DelayLoop", 20, 0x0A35, 0, NEAR | NO_VERIFY, DelayLoop},
});

} // namespace
} // namespace native
