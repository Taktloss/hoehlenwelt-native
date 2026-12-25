#include "native.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <sstream>

#include "../fileutil.h"
#include "../host.h"

namespace native {

namespace {

std::vector<Fn> &registry() {
	static std::vector<Fn> fns;
	return fns;
}

struct Entry {
	const Fn *fn;
	uint32_t entryLin = 0; // linear address of the patched entry
	uint8_t orig[3] = {};
	bool installed = false;
	bool verify = false;
	uint16_t trapId = 0;
	uint64_t calls = 0;
	uint64_t verified = 0;
	uint64_t mismatches = 0;
	uint64_t interactive = 0; // original waited for input: not comparable
	uint64_t bounded = 0;     // compared up to a BOUNDARY call
};

// thrown by a BOUNDARY hook while a verification is running
struct BoundaryReached {
	std::vector<uint16_t> args;
};
bool boundaryArmed = false;

std::vector<Entry> entries;
uint64_t verifyLimit = 200;
bool verifying = false; // no nested verification (one snapshot at a time)

std::set<std::string> splitList(const std::string &s) {
	std::set<std::string> out;
	std::stringstream ss(s);
	std::string item;
	while (std::getline(ss, item, ','))
		if (!item.empty())
			out.insert(item);
	return out;
}

void patch(Machine &m, Entry &e, uint16_t trapId) {
	m.write8(e.entryLin, 0xF1);
	m.write16(e.entryLin + 1, trapId);
}

void unpatch(Machine &m, Entry &e) {
	for (int i = 0; i < 3; i++)
		m.write8(e.entryLin + i, e.orig[i]);
}

// return to the caller of the replaced function: pop the return address and
// the arguments
int32_t jumpOutTo = -1; // set by Ctx::jumpOut

void doReturn(Machine &m, const Fn &f) {
	Cpu &c = m.cpu;
	if (jumpOutTo >= 0) {
		c.eip = (uint32_t)jumpOutTo;
		jumpOutTo = -1;
		return;
	}
	if (f.flags & EXIT_JUMP) {
		c.eip = f.pop;
		return;
	}
	if (f.flags & INTERRUPT) {
		c.iret();
		return;
	}
	uint16_t ip = c.pop16();
	uint16_t cs = (f.flags & NEAR) ? c.s[S_CS].sel : c.pop16();
	c.set16(R_SP, (uint16_t)(c.sp() + f.pop));
	c.loadSeg(S_CS, cs);
	c.eip = ip;
}

// ---- verification snapshots
struct Snapshot {
	std::vector<uint8_t> mem, vram;
	uint8_t dac[256][3];
	int vesaBank, dacWriteIdx, dacComp;
	uint32_t r[8];
	SegReg s[6];
	uint32_t eip, flags;
	uint64_t icount;
	uint32_t top;
	Machine::AllocState alloc;
	// open DOS files: the original run moves file positions (and may open
	// or close files), the native run has to start from the same state
	struct File {
		std::string path;
		bool writable;
		long pos;
	};
	std::map<int, File> files;

	void take(Machine &m, uint32_t memTop) {
		top = memTop;
		mem.assign(m.mem.begin(), m.mem.begin() + top);
		vram = m.vram;
		memcpy(dac, m.dac, sizeof(dac));
		vesaBank = m.vesaBank;
		dacWriteIdx = m.dacWriteIdx;
		dacComp = m.dacComp;
		memcpy(r, m.cpu.r, sizeof(r));
		for (int i = 0; i < 6; i++)
			s[i] = m.cpu.s[i];
		eip = m.cpu.eip;
		flags = m.cpu.flags;
		icount = m.cpu.icount;
		alloc = m.allocState();
		files.clear();
		for (auto &f : m.files)
			files[f.first] = {f.second.path, f.second.writable, ftell(f.second.fp)};
	}
	void restore(Machine &m) const {
		std::copy(mem.begin(), mem.end(), m.mem.begin());
		m.vram = vram;
		memcpy(m.dac, dac, sizeof(dac));
		m.vesaBank = vesaBank;
		m.dacWriteIdx = dacWriteIdx;
		m.dacComp = dacComp;
		memcpy(m.cpu.r, r, sizeof(r));
		for (int i = 0; i < 6; i++)
			m.cpu.s[i] = s[i];
		m.cpu.eip = eip;
		m.cpu.flags = flags;
		m.cpu.icount = icount;
		m.setAllocState(alloc);
		for (auto it = m.files.begin(); it != m.files.end();) {
			auto s = files.find(it->first);
			if (s == files.end() || s->second.path != it->second.path) {
				fclose(it->second.fp);
				it = m.files.erase(it);
			} else {
				++it;
			}
		}
		for (auto &f : files) {
			auto it = m.files.find(f.first);
			if (it == m.files.end()) {
				FILE *fp = fsu::open(f.second.path, f.second.writable ? "r+b" : "rb");
				if (!fp)
					continue;
				it = m.files.emplace(f.first, DosFile{fp, f.second.path, f.second.writable, {}}).first;
			}
			fseek(it->second.fp, f.second.pos, SEEK_SET);
		}
	}
};

std::string describeLinear(Machine &m, uint32_t a) {
	// the segment with the nearest base below the address
	int best = 0;
	uint32_t bestBase = 0;
	for (int i = 1; i <= m.numSegs; i++) {
		uint32_t b = m.selBase(m.segSel[i]);
		if (a >= b && a < b + 0x10000 && (best == 0 || b > bestBase)) {
			best = i;
			bestBase = b;
		}
	}
	char buf[32];
	if (best != 0) {
		snprintf(buf, sizeof(buf), "seg%d:%04X", best, a - bestBase);
		return buf;
	}
	snprintf(buf, sizeof(buf), "lin %06X", a);
	return buf;
}

void report(Machine &m, Entry &e, const std::string &what) {
	if (e.mismatches <= 5)
		m.log("VERIFY %s (call %llu): %s", e.fn->name, (unsigned long long)e.calls, what.c_str());
}

// virtual time a native call takes in deterministic runs (instructions):
// without it a native loop that waits for input (a button released, a
// key) would let no time pass and never see the input
constexpr uint64_t kNativeCallCost = 100;

void runNative(Machine &m, Entry &e) {
	m.cpu.icount += kNativeCallCost;
	// a loop made only of native calls would never see timer or mouse
	// interrupts otherwise
	m.servicePoint();
	Cpu &cpu = m.cpu;
	bool isr = e.fn->flags & INTERRUPT;
	if (isr) {
		for (int r : {R_AX, R_BX, R_CX, R_DX, R_SI, R_DI})
			cpu.push16((uint16_t)cpu.r[r]);
		cpu.push16(cpu.s[S_DS].sel);
		cpu.push16(cpu.s[S_ES].sel);
		cpu.icount += 8;
	}
	Ctx c(m, *e.fn);
	uint16_t sp = cpu.sp(), bp = cpu.bp();
	e.fn->impl(c);
	cpu.set16(R_SP, sp);
	cpu.set16(R_BP, c.bpOut >= 0 ? (uint16_t)c.bpOut : bp);
	if (isr) {
		cpu.loadSeg(S_ES, cpu.pop16());
		cpu.loadSeg(S_DS, cpu.pop16());
		for (int r : {R_DI, R_SI, R_DX, R_CX, R_BX, R_AX})
			cpu.set16(r, cpu.pop16());
		cpu.icount += 9; // the pops, iret
	}
}

void verifyCall(Machine &m, Entry &e) {
	static Snapshot before, orig;
	uint32_t top = m.memTop();
	bool hold = m.holdInterrupts;
	m.holdInterrupts = true;
	m.syncWindow();
	before.take(m, top);

	// original, with every other native function switched off as well, so
	// the whole call tree below runs as original code
	// (an entry whose original is running right now through callOriginal
	// is unpatched already and has to stay so afterwards)
	std::vector<char> wasPatched(entries.size());
	for (size_t i = 0; i < entries.size(); i++)
		wasPatched[i] = m.read8(entries[i].entryLin) == 0xF1;
	auto others = [&](Entry &x) {
		return x.installed && &x != &e && !(x.fn->flags & BOUNDARY) && wasPatched[&x - entries.data()];
	};
	for (auto &x : entries)
		if (others(x))
			unpatch(m, x);
	// With interrupts held an original that waits for input (a menu, a
	// key) never returns. Such calls are given up after a budget of
	// instructions and only run natively.
	int depth = m.nestDepth;
	m.nestBudgetEnd = m.cpu.icount + 150000000;
	bool gaveUp = false, origBound = false, nativeBound = false;
	std::vector<uint16_t> origArgs, nativeArgs;
	boundaryArmed = true;
	try {
		Ctx c(m, *e.fn);
		c.callOriginal();
	} catch (NestBudgetExceeded &) {
		gaveUp = true;
	} catch (BoundaryReached &b) {
		origBound = true;
		origArgs = b.args;
		m.nestDepth = depth;
		m.nestStop = false;
	} catch (...) {
		boundaryArmed = false;
		m.nestBudgetEnd = 0;
		for (auto &x : entries)
			if (others(x))
				patch(m, x, x.trapId);
		throw;
	}
	m.nestBudgetEnd = 0;
	for (auto &x : entries)
		if (others(x))
			patch(m, x, x.trapId);
	boundaryArmed = false;
	if (gaveUp) {
		m.nestDepth = depth;
		m.nestStop = false;
		before.restore(m);
		m.holdInterrupts = hold;
		e.interactive++;
		runNative(m, e);
		return;
	}
	m.syncWindow();
	orig.take(m, top);

	// native, from the same state
	before.restore(m);
	boundaryArmed = true;
	try {
		runNative(m, e);
	} catch (BoundaryReached &b) {
		nativeBound = true;
		nativeArgs = b.args;
		m.nestDepth = depth;
		m.nestStop = false;
	} catch (...) {
		boundaryArmed = false;
		throw;
	}
	boundaryArmed = false;
	m.syncWindow();
	m.holdInterrupts = hold;
	e.verified++;

	// compare; the stack below the caller's frame is scratch space
	uint32_t ssBase = before.s[S_SS].base;
	uint32_t scratchEnd = ssBase + (uint16_t)before.r[R_SP];
	std::string diff;
	int ndiff = 0;
	for (uint32_t a = 0; a < top && ndiff < 6;) {
		if (a >= ssBase && a < scratchEnd) {
			a = scratchEnd;
			continue;
		}
		uint32_t end = (a < ssBase && ssBase < top) ? ssBase : top;
		if (memcmp(&m.mem[a], &orig.mem[a], end - a) == 0) {
			a = end;
			continue;
		}
		while (a < end && m.mem[a] == orig.mem[a])
			a++;
		if (a < end) {
			char buf[96];
			snprintf(buf, sizeof(buf), " %s=%02X(orig %02X)", describeLinear(m, a).c_str(), m.mem[a], orig.mem[a]);
			diff += buf;
			ndiff++;
			a++;
		}
	}
	if (m.vram != orig.vram) {
		for (size_t i = 0; i < m.vram.size(); i++)
			if (m.vram[i] != orig.vram[i]) {
				char buf[64];
				snprintf(buf, sizeof(buf), " vram[%zu]=%02X(orig %02X)", i, m.vram[i], orig.vram[i]);
				diff += buf;
				break;
			}
	}
	if (memcmp(m.dac, orig.dac, sizeof(orig.dac)) != 0)
		diff += " dac";
	if (m.vesaBank != orig.vesaBank)
		diff += " bank";
	{
		Machine::AllocState a = m.allocState();
		bool same = a.ldt.size() == orig.alloc.ldt.size();
		for (size_t i = 0; same && i < a.ldt.size(); i++)
			same = a.ldt[i].used == orig.alloc.ldt[i].used && a.ldt[i].base == orig.alloc.ldt[i].base &&
			       a.ldt[i].limit == orig.alloc.ldt[i].limit;
		if (!same)
			diff += " descriptors";
	}
	if (origBound != nativeBound)
		diff += origBound ? " boundary reached only by the original" : " boundary reached only natively";
	else if (origArgs != nativeArgs)
		diff += " different boundary arguments";
	uint32_t fl = (origBound || nativeBound) ? 0 : e.fn->flags; // no result registers at a boundary
	auto reg = [&](const char *name, int r, uint32_t mask) {
		if ((m.cpu.r[r] & mask) != (orig.r[r] & mask)) {
			char buf[64];
			snprintf(buf, sizeof(buf), " %s=%04X(orig %04X)", name, m.cpu.r[r] & mask, orig.r[r] & mask);
			diff += buf;
		}
	};
	if (fl & RET_AL)
		reg("al", R_AX, 0xFF);
	if (fl & (RET_AX | RET_DXAX))
		reg("ax", R_AX, 0xFFFF);
	if (fl & RET_DXAX)
		reg("dx", R_DX, 0xFFFF);
	if (fl & RET_BXCX) {
		reg("bx", R_BX, 0xFFFF);
		reg("cx", R_CX, 0xFFFF);
	}
	if (fl & RET_FLAGS) {
		uint32_t mask = F_CF | F_ZF | F_SF | F_OF;
		if ((m.cpu.flags & mask) != (orig.flags & mask)) {
			char buf[64];
			snprintf(buf, sizeof(buf), " flags=%03X(orig %03X)", m.cpu.flags & mask, orig.flags & mask);
			diff += buf;
		}
	}
	if (!diff.empty()) {
		e.mismatches++;
		report(m, e, diff);
	}
	if (origBound || nativeBound) {
		// compared up to the boundary; now run it for real
		e.bounded++;
		before.restore(m);
		verifying = false; // the room runs now: let its functions be verified
		runNative(m, e);
	}
}

} // namespace

void Ctx::jumpOut(uint16_t off) { jumpOutTo = off; }

Register::Register(std::initializer_list<Fn> fns) {
	for (const Fn &f : fns)
		registry().push_back(f);
}

Ctx::Ctx(Machine &mm, const Fn &f) : m(mm), cpu(mm.cpu), fn(f) {
	frame_ = cpu.s[S_SS].base + cpu.sp();
	memcpy(entryR, cpu.r, sizeof(entryR));
	entryFlags = cpu.flags;
}

Ptr Ctx::frame(uint16_t size) {
	cpu.push16(cpu.bp());
	cpu.set16(R_BP, cpu.sp());
	cpu.set16(R_SP, (uint16_t)(cpu.sp() - size));
	return ss(cpu.bp());
}

std::string Ctx::pstr(Ptr p) const {
	std::string s;
	int n = rb(p);
	for (int i = 1; i <= n; i++)
		s += (char)rb(p, i);
	return s;
}

void Ctx::setPstr(Ptr p, const std::string &s, int maxLen) {
	int n = std::min<int>((int)s.size(), maxLen);
	wb(p, 0, (uint8_t)n);
	for (int i = 0; i < n; i++)
		wb(p, i + 1, (uint8_t)s[i]);
}

uint32_t Ctx::callFar(int seg, uint16_t off, const Args &a) {
	return m.callGuest(m.segSel[seg], off, true, a.words);
}

uint32_t Ctx::callNear(int seg, uint16_t off, const Args &a) {
	return m.callGuest(m.segSel[seg], off, false, a.words);
}

void Ctx::callRegs(int seg, uint16_t off, bool far, Regs &r, const Args &a) {
	callRegsAt(seg < 0 ? m.trapSel : m.segSel[seg], off, far, r, a);
}

void Ctx::callRegsPtr(Ptr t, Regs &r, const Args &a) { callRegsAt(t.sel, t.off, true, r, a); }

void Ctx::callRegsAt(uint16_t sel, uint16_t off, bool far, Regs &r, const Args &a) {
	cpu.set16(R_BX, r.bx);
	cpu.set16(R_CX, r.cx);
	cpu.set16(R_SI, r.si);
	cpu.set16(R_DI, r.di);
	cpu.set16(R_AX, r.ax);
	cpu.set16(R_DX, r.dx);
	// callGuest normally restores ES; keepEs leaves the callee's ES
	uint16_t saveEs = cpu.s[S_ES].sel;
	uint16_t saveDs = cpu.s[S_DS].sel;
	cpu.loadSeg(S_ES, r.es);
	if (r.fs)
		cpu.loadSeg(S_FS, r.fs);
	if (r.gs)
		cpu.loadSeg(S_GS, r.gs);
	if (r.ds)
		cpu.loadSeg(S_DS, r.ds);
	m.keepEs = true;
	m.callGuest(sel, off, far, a.words);
	cpu.loadSeg(S_DS, saveDs);
	r.dsOut = m.guestDs;
	r.fs = cpu.s[S_FS].sel;
	r.gs = cpu.s[S_GS].sel;
	r.ax = cpu.ax();
	r.bx = (uint16_t)cpu.r[R_BX];
	r.cx = (uint16_t)cpu.r[R_CX];
	r.dx = cpu.dx();
	r.si = (uint16_t)cpu.r[R_SI];
	r.di = (uint16_t)cpu.r[R_DI];
	r.es = cpu.s[S_ES].sel;
	cpu.loadSeg(S_ES, saveEs);
}

// stubs "int n; retf" for native code, built at install time (memory
// written later would show up as a difference in the verifier)
std::map<uint8_t, uint16_t> intStubs;
const uint8_t kIntNumbers[] = {0x10, 0x16, 0x21, 0x2F, 0x31, 0x33};

uint16_t Ctx::intRegs(uint8_t n, Regs &r) {
	auto it = intStubs.find(n);
	if (it == intStubs.end())
		throw CpuException("native int without a stub");
	callRegs(-1, it->second, true, r);
	return (uint16_t)cpu.flags;
}

uint32_t Ctx::callFarPtr(Ptr t, const Args &a) {
	return m.callGuest(t.sel, t.off, true, a.words);
}

static uint16_t importStub(Machine &m, const char *module, int ordinal) {
	auto it = m.importStubs.find({module, ordinal});
	if (it == m.importStubs.end())
		throw CpuException("native call of an unknown import");
	return it->second;
}

uint32_t Ctx::callImport(const char *module, int ordinal, const Args &a) {
	return m.callGuest(m.trapSel, importStub(m, module, ordinal), true, a.words);
}

void Ctx::callImportRegs(const char *module, int ordinal, Regs &r, const Args &a) {
	callRegs(-1, importStub(m, module, ordinal), true, r, a);
}

void Ctx::poll() {
	m.waitUntilUs(m.nowUs() + 1000);
}

Regs Ctx::entryRegs() const {
	Regs r{(uint16_t)entryR[R_AX], (uint16_t)entryR[R_BX], (uint16_t)entryR[R_CX], (uint16_t)entryR[R_DX],
	       (uint16_t)entryR[R_SI], (uint16_t)entryR[R_DI], cpu.s[S_ES].sel};
	r.fs = cpu.s[S_FS].sel;
	r.gs = cpu.s[S_GS].sel;
	return r;
}

void Ctx::callOriginal() {
	Entry *e = nullptr;
	for (auto &x : entries)
		if (x.fn == &fn)
			e = &x;
	if (!e)
		return;
	// run the original in place: its return address is redirected to the
	// host's return stub, afterwards the real one is put back
	uint16_t sp0 = (uint16_t)(frame_ - cpu.s[S_SS].base);
	bool nearFn = fn.flags & NEAR;
	uint16_t ret0 = m.read16(frame_), ret1 = m.read16(frame_ + 2);
	int seg = m.segOfSel(cpu.s[S_CS].sel);
	if (nearFn) {
		m.write16(frame_, (uint16_t)m.segLen[seg]);
	} else {
		m.write16(frame_, m.nestRetFarOff);
		m.write16(frame_ + 2, m.trapSel);
	}
	unpatch(m, *e);
	memcpy(cpu.r, entryR, sizeof(entryR));
	cpu.flags = entryFlags;
	cpu.set16(R_SP, sp0);
	cpu.loadSeg(S_CS, m.segSel[fn.seg]);
	cpu.eip = fn.off;
	try {
		m.runNested();
	} catch (...) {
		patch(m, *e, e->trapId);
		m.write16(frame_, ret0); // e.g. a verifier boundary: leave the caller's frame as it was
		m.write16(frame_ + 2, ret1);
		throw;
	}
	patch(m, *e, e->trapId);
	cpu.set16(R_SP, sp0);
	m.write16(frame_, ret0);
	m.write16(frame_ + 2, ret1);
	cpu.loadSeg(S_CS, m.segSel[fn.seg]);
}

void install(Machine &m, const std::string &spec, const std::string &verifySpec) {
	m.installNearReturnStubs();
	for (uint8_t n : kIntNumbers)
		intStubs[n] = m.makeStub([]() {}, {0xCD, n, 0xCB});
	if (const char *lim = getenv("HWSAGA_VERIFY_MAX"))
		verifyLimit = strtoull(lim, nullptr, 10);
	std::set<std::string> list = splitList(spec), vlist = splitList(verifySpec);
	bool none = spec == "none";
	bool all = spec.empty() || spec == "all" || list.count("all");
	bool onlyList = !all && !none;
	for (const auto &n : list)
		if (n[0] == '-')
			onlyList = false, all = true;
	bool verifyAll = verifySpec == "all" || verifySpec == "1";

	entries.clear();
	entries.reserve(registry().size());
	for (const Fn &f : registry()) {
		Entry e;
		e.fn = &f;
		e.entryLin = m.selBase(m.segSel[f.seg]) + f.off;
		for (int i = 0; i < 3; i++)
			e.orig[i] = m.read8(e.entryLin + i);
		bool on = !none && (all ? !list.count(std::string("-") + f.name) : (onlyList && list.count(f.name)));
		e.installed = on;
		e.verify = on && !(f.flags & NO_VERIFY) && (verifyAll || vlist.count(f.name));
		entries.push_back(e);
	}
	for (size_t i = 0; i < entries.size(); i++) {
		Entry &e = entries[i];
		if (!e.installed)
			continue;
		uint16_t id = (uint16_t)m.traps.size();
		e.trapId = id;
		m.traps.push_back([&m, i]() {
			Entry &en = entries[i];
			en.calls++;
			if ((en.fn->flags & BOUNDARY) && boundaryArmed) {
				Ctx c(m, *en.fn);
				BoundaryReached b;
				int base = (en.fn->flags & NEAR) ? 4 : 6;
				for (int k = 0; k < en.fn->pop / 2; k++)
					b.args.push_back(c.argW(base + 2 * k));
				throw b;
			}
			if (en.verify && en.verified < verifyLimit && !verifying) {
				verifying = true;
				try {
					verifyCall(m, en);
				} catch (...) {
					verifying = false;
					throw;
				}
				verifying = false;
			} else
				runNative(m, en);
			doReturn(m, *en.fn);
		});
		patch(m, e, id);
	}
	int n = 0;
	for (auto &e : entries)
		n += e.installed;
	m.log("native: %d of %zu registered functions active", n, entries.size());
}

void printStatus(Machine &m) {
	for (auto &e : entries)
		m.log("  %-28s %2d:%04X  %s", e.fn->name, e.fn->seg, e.fn->off, e.installed ? "native" : "original");
}

void printVerifyReport() {
	bool any = false;
	for (auto &e : entries) {
		if (!e.verify)
			continue;
		if (!any)
			fprintf(stderr, "[hw] verification:\n");
		any = true;
		std::string extra;
		if (e.interactive)
			extra += "  interactive " + std::to_string(e.interactive);
		if (e.bounded)
			extra += "  up to boundary " + std::to_string(e.bounded);
		fprintf(stderr, "[hw]   %-28s calls %8llu  verified %6llu  mismatches %llu%s\n", e.fn->name,
		        (unsigned long long)e.calls, (unsigned long long)e.verified, (unsigned long long)e.mismatches,
		        extra.c_str());
	}
}

} // namespace native
