// The CD (segment 23): MSCDEX through DPMI. Requests go to the CD driver
// (INT 2Fh AX=1510h) in real-mode memory: the request header and the
// IOCTL buffer are copied into DOS blocks (GlobalDosAlloc), the call made
// through DPMI 0300h with the registers in g_dpmiRegs, and copied back.
#include "globals.h"
#include "native.h"

namespace native {
namespace {

// the DPMI real-mode register structure
constexpr uint16_t RM_BX = 0x10, RM_CX = 0x18, RM_AX = 0x1C, RM_ES = 0x22, RM_SIZE = 0x32;
// the device driver request header
constexpr uint16_t RQ_LENGTH = 0, RQ_SUBUNIT = 1, RQ_COMMAND = 2, RQ_STATUS = 3, RQ_MEDIA = 0xD,
                   RQ_TRANSFER = 0xE, RQ_COUNT = 0x12, RQ_START = 0x14, RQ_VOLUME = 0x16, RQ_SIZE = 0x1A;
constexpr uint8_t CMD_IOCTL_INPUT = 3, CMD_PLAY_AUDIO = 0x84, CMD_STOP_AUDIO = 0x85;
constexpr uint16_t IOCTL_BUFFER = 7; // bytes copied of an IOCTL buffer
constexpr uint8_t TRACK_INFO_SIZE = 7;
constexpr uint16_t STATUS_DONE = 0x100;

// GlobalDosAlloc: DX the real-mode segment, AX the selector (0: none)
uint32_t dosAlloc(Ctx &c, uint16_t size) { return c.callImport("KERNEL", 184, Args().d(size)); }
uint32_t dosFree(Ctx &c, uint16_t sel) { return c.callImport("KERNEL", 185, Args().w(sel)); }
void moveBytes(Ctx &c, Ptr src, Ptr dst, uint16_t n) { c.callFar(25, 0x1BE8, Args().p(src).p(dst).w(n)); }

// 23:2CF5  function DpmiRealModeInt(n: Byte; var regs): Boolean
// DPMI 0300h: interrupt n in real mode with the registers at regs
bool dpmiRealModeInt(Ctx &c, uint8_t n, Ptr regs) {
	Regs r = c.entryRegs();
	r.ax = 0x300;
	r.bx = n;
	r.cx = 0;
	r.di = regs.off;
	r.es = regs.sel;
	uint16_t fl = c.intRegs(0x31, r);
	c.cpu.loadSeg(S_ES, r.es);
	return !(fl & F_CF);
}
void DpmiRealModeInt(Ctx &c) { c.retW(dpmiRealModeInt(c, c.argB(8), P(c.argW(6), c.argW(4)))); }

// the request header (at a DOS block, real-mode segment seg) sent to the
// CD driver
void sendRequest(Ctx &c, uint16_t seg) {
	c.callFar(25, 0x1C0C, Args().p(c.ds(g_dpmiRegs)).w(RM_SIZE).w(0)); // SYS_FillChar
	c.s16(g_dpmiRegs + RM_AX, 0x1510);
	c.s16(g_dpmiRegs + RM_BX, 0);
	c.s16(g_dpmiRegs + RM_CX, c.g16(g_cdDrive));
	c.s16(g_dpmiRegs + RM_ES, seg);
	dpmiRealModeInt(c, 0x2F, c.ds(g_dpmiRegs));
}

// the request header in g_cdRequest
void setRequest(Ctx &c, uint8_t length, uint8_t command, uint32_t transfer, uint16_t count, uint16_t start) {
	c.s8(g_cdRequest + RQ_LENGTH, length);
	c.s8(g_cdRequest + RQ_SUBUNIT, 0);
	c.s8(g_cdRequest + RQ_COMMAND, command);
	c.s16(g_cdRequest + RQ_STATUS, 0);
	c.s8(g_cdRequest + RQ_MEDIA, 0);
	c.s32(g_cdRequest + RQ_TRANSFER, transfer);
	c.s16(g_cdRequest + RQ_COUNT, count);
	c.s16(g_cdRequest + RQ_START, start);
	c.s16(g_cdRequest + RQ_VOLUME, 0);
	c.s16(g_cdRequest + RQ_VOLUME + 2, 0);
}

// 23:2D14  function MscdexRequest(command: Byte; var buf; start, count:
// Word): Word  the driver's status word. The IOCTL buffer goes along (its
// first 7 bytes). Without DOS memory the result is the original's
// uninitialised local (0 here).
uint16_t mscdexRequest(Ctx &c, uint8_t command, Ptr buf, uint16_t start, uint16_t count) {
	uint16_t status = 0;
	uint32_t data = dosAlloc(c, IOCTL_BUFFER);
	if (data) {
		uint16_t dataSel = (uint16_t)data, dataSeg = (uint16_t)(data >> 16);
		moveBytes(c, buf, P(dataSel, 0), IOCTL_BUFFER);
		setRequest(c, 0xD, command, (uint32_t)dataSeg << 16, count, start);
		uint32_t rq = dosAlloc(c, RQ_SIZE);
		if (rq) {
			uint16_t rqSel = (uint16_t)rq;
			moveBytes(c, c.ds(g_cdRequest), P(rqSel, 0), RQ_SIZE);
			sendRequest(c, (uint16_t)(rq >> 16));
			moveBytes(c, P(rqSel, 0), c.ds(g_cdRequest), RQ_SIZE);
			moveBytes(c, P(dataSel, 0), buf, IOCTL_BUFFER);
			dosFree(c, dataSel);
			dosFree(c, rqSel);
			status = c.g16(g_cdRequest + RQ_STATUS);
		}
	}
	c.cpu.set16(R_CX, 0);
	return status;
}
void MscdexRequest(Ctx &c) {
	c.retW(mscdexRequest(c, c.argB(12), P(c.argW(10), c.argW(8)), c.argW(6), c.argW(4)));
}

// function MscdexPresent: Boolean   (23:2E4A)
// INT 2Fh AX=1500h: one CD drive (BX), its number into g_cdDrive (CX)
void MscdexPresent(Ctx &c) {
	c.s16(g_dpmiRegs + RM_AX, 0x1500);
	c.s16(g_dpmiRegs + RM_BX, 0);
	dpmiRealModeInt(c, 0x2F, c.ds(g_dpmiRegs));
	c.s16(g_cdDrive, c.g16(g_dpmiRegs + RM_CX));
	c.cpu.set16(R_AX, c.g16(g_cdDrive));
	c.retB(c.g16(g_dpmiRegs + RM_BX) == 1);
}

// function CdStatus: Word   (23:3012)  the driver's status word of a
// device status request (bit 8: done, bit 9: busy playing)
uint16_t cdStatus(Ctx &c) {
	c.s8(g_cdDevStatus, 6);
	return mscdexRequest(c, CMD_IOCTL_INPUT, c.ds(g_cdDevStatus), 0, 7);
}
void CdStatus(Ctx &c) { c.retW(cdStatus(c)); }

// procedure CdMusicRestartIfDone   (23:2E7F)
// The CD music played out (done, not busy): the music started again
// (piece 1, or on the first piece piece 2 if that has a CD track).
void CdMusicRestartIfDone(Ctx &c) {
	Regs r = c.entryRegs();
	r.ax = cdStatus(c);
	r.dx = c.cpu.dx();
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.cx = (uint16_t)c.cpu.r[R_CX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	if (r.ax == STATUS_DONE) {
		uint16_t piece = (c.g8(g_musicTrack) == 1 && c.g8(g_cdPieceTrack + 1)) ? 2 : 1;
		c.callRegs(23, 0x1D97, true, r, Args().w(piece).w(1)); // MusicPlay
	}
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.loadSeg(S_ES, r.es);
}

// 23:2EC1  function CdMsfToSector(msf: Longint): Longint
// minute, second, frame (bytes 2, 1, 0) as a sector (75 frames a second,
// less the 2-second lead-in)
uint32_t msfToSector(uint32_t msf) {
	uint32_t minute = (msf >> 16) & 0xFF, second = (msf >> 8) & 0xFF, frame = msf & 0xFF;
	return (minute * 60 + second) * 75 + frame - 150;
}
void CdMsfToSector(Ctx &c) {
	c.cpu.set16(R_BX, 0);
	c.cpu.set16(R_CX, 0x4B);
	c.retD(msfToSector((uint32_t)c.argW(6) << 16 | c.argW(4)));
}

// procedure CdGetAudioDiskInfo   (23:2FFA): the first and last track and
// the lead-out into g_cdDiskInfo
void CdGetAudioDiskInfo(Ctx &c) {
	c.s8(g_cdDiskInfo, 0xA);
	mscdexRequest(c, CMD_IOCTL_INPUT, c.ds(g_cdDiskInfo), 0, 7);
}

// procedure CdReadToc   (23:2F4E)
// Each track's info: its control byte and its first sector; the lead-out
// as the sector behind the last track.
void CdReadToc(Ctx &c) {
	c.s32(g_cdLeadOut, c.g32(g_cdDiskInfo + 3));
	int first = c.g8(g_cdDiskInfo + 1), last = c.g8(g_cdDiskInfo + 2);
	for (int t = first; t <= last; t++) {
		uint16_t info = (uint16_t)(g_cdTrackInfo + t * TRACK_INFO_SIZE);
		c.s8(info, 0xB);
		c.s8(info + 1, (uint8_t)t);
		mscdexRequest(c, CMD_IOCTL_INPUT, c.ds(info), 0, 0xF5);
		c.s8((uint16_t)(g_cdTrackControl + t), c.g8(info + 6));
		c.s32((uint16_t)(g_cdTrackStart + t * 4), msfToSector(c.g32(info + 2)));
	}
	c.s32((uint16_t)(g_cdTrackStart + (c.g8(g_cdDiskInfo + 2) + 1) * 4), msfToSector(c.g32(g_cdLeadOut)));
}

// 23:3031  procedure CdPlayAudio(var start: Longint; count: Longint)
// Play count sectors from sector start (the start copied through a DOS
// block as well, unused there).
void CdPlayAudio(Ctx &c) {
	c.frame(0x1E);
	Ptr start = P(c.argW(10), c.argW(8));
	uint32_t count = (uint32_t)c.argW(6) << 16 | c.argW(4);
	uint16_t ax = 0;
	uint32_t data = dosAlloc(c, 4);
	ax = (uint16_t)(data | data >> 16);
	if (data) {
		uint16_t dataSel = (uint16_t)data;
		moveBytes(c, start, P(dataSel, 0), 4);
		// play audio: the start sector at the transfer address, the count a longint
		setRequest(c, 0xD, CMD_PLAY_AUDIO, c.rd(start), (uint16_t)count, (uint16_t)(count >> 16));
		uint32_t rq = dosAlloc(c, RQ_SIZE);
		ax = (uint16_t)(rq | rq >> 16);
		if (rq) {
			uint16_t rqSel = (uint16_t)rq;
			moveBytes(c, c.ds(g_cdRequest), P(rqSel, 0), RQ_SIZE);
			sendRequest(c, (uint16_t)(rq >> 16));
			moveBytes(c, P(rqSel, 0), c.ds(g_cdRequest), RQ_SIZE);
			moveBytes(c, P(dataSel, 0), start, 4);
			dosFree(c, dataSel);
			ax = (uint16_t)dosFree(c, rqSel);
		}
	}
	c.cpu.set16(R_AX, ax);
	c.cpu.set16(R_CX, 0);
}

// procedure CdPlayTrack(t: Byte)   (23:3165): track t to its end (less 10
// sectors)
void CdPlayTrack(Ctx &c) {
	uint8_t t = c.argB(6);
	uint32_t from = c.g32((uint16_t)(g_cdTrackStart + t * 4)), to = c.g32((uint16_t)(g_cdTrackStart + (t + 1) * 4));
	c.callNear(23, 0x3031, Args().p(c.ds((uint16_t)(g_cdTrackStart + t * 4))).d(to - from - 10)); // CdPlayAudio
}

// procedure CdStop   (23:31B0)
void CdStop(Ctx &c) {
	uint16_t ax, dx;
	setRequest(c, 0, CMD_STOP_AUDIO, 0, 0, 0);
	uint32_t rq = dosAlloc(c, RQ_SIZE);
	ax = (uint16_t)(rq | rq >> 16);
	dx = (uint16_t)(rq >> 16);
	if (rq) {
		uint16_t rqSel = (uint16_t)rq;
		moveBytes(c, c.ds(g_cdRequest), P(rqSel, 0), RQ_SIZE);
		sendRequest(c, (uint16_t)(rq >> 16));
		moveBytes(c, P(rqSel, 0), c.ds(g_cdRequest), RQ_SIZE);
		uint32_t res = dosFree(c, rqSel);
		ax = (uint16_t)res;
		dx = (uint16_t)(res >> 16);
	}
	c.cpu.set16(R_AX, ax);
	c.cpu.set16(R_CX, 0);
	c.cpu.set16(R_DX, dx);
}

void CdStopUnitInit(Ctx &) {}

// the original's ES comes out unchanged (the DPMI call sets it)
template <void (*fn)(Ctx &)> void keepEs(Ctx &c) {
	uint16_t es = c.cpu.s[S_ES].sel;
	fn(c);
	c.cpu.loadSeg(S_ES, es);
}

Register reg({
	{"DpmiRealModeInt", 23, 0x2CF5, 6, NEAR | RET_AX, DpmiRealModeInt},
	{"MscdexRequest", 23, 0x2D14, 10, NEAR | RET_AX, keepEs<MscdexRequest>},
	{"MscdexPresent", 23, 0x2E4A, 0, FAR | RET_AL, keepEs<MscdexPresent>},
	{"CdMusicRestartIfDone", 23, 0x2E7F, 0, FAR, keepEs<CdMusicRestartIfDone>},
	{"CdMsfToSector", 23, 0x2EC1, 4, NEAR | RET_DXAX, keepEs<CdMsfToSector>},
	{"CdReadToc", 23, 0x2F4E, 0, FAR, keepEs<CdReadToc>},
	{"CdGetAudioDiskInfo", 23, 0x2FFA, 0, FAR, keepEs<CdGetAudioDiskInfo>},
	{"CdStatus", 23, 0x3012, 0, FAR | RET_AX, keepEs<CdStatus>},
	{"CdPlayAudio", 23, 0x3031, 8, NEAR, keepEs<CdPlayAudio>},
	{"CdPlayTrack", 23, 0x3165, 2, FAR, keepEs<CdPlayTrack>},
	{"CdStop", 23, 0x31B0, 0, FAR, keepEs<CdStop>},
	{"CdStopUnitInit", 23, 0x3274, 0, FAR, CdStopUnitInit},
});

} // namespace
} // namespace native
