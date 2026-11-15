// Calls of the original game procedures with many parameters, with the
// parameters named. Each wrapper pushes exactly the words the original call
// pushes (Pascal order: first parameter first) and calls the procedure at
// its address, so the native or the original implementation runs as before.
// (calls.h includes verbs.h: DefineHotspot calls name their verbs.)
// The generators (tools/derive_room.py call_wrappers) write calls this way.
#pragma once

#include "native.h"
#include "verbs.h"

#include <initializer_list>

namespace native {

// A resource reference: file number * 10000000 + offset in HW.00<file> (the
// loaders split it with div/mod 10000000)
constexpr uint32_t resource(uint32_t file, uint32_t offset) { return file * 10000000u + offset; }
// "no resource" (MusicLoad: keep the current music)
constexpr uint32_t RES_NONE = 99999999u;

namespace call {

// a verb of a hotspot's popup menu and its argument (verb record, see
// DefineHotspot); unused entries are {0, 0}
// (int members: the generated arguments are int expressions; each is pushed
// as a word like before)
struct VerbArg {
	int verb, arg;
};
struct Rect {
	int x1, y1, x2, y2;
};
struct Point {
	int x, y;
};
// an object slot, whether its animation stops (mode 0), and its frame
struct ObjState {
	int obj, stop, frame;
};
// an object slot and its frame
struct ObjFrame {
	int obj, frame;
};

inline Args &verbArgs(Args &a, std::initializer_list<VerbArg> verbs) {
	size_t n = 0;
	for (const VerbArg &v : verbs) {
		a.w(v.verb).w(v.arg);
		n++;
	}
	for (; n < 5; n++)
		a.w(0).w(0);
	return a;
}

} // namespace call

// DefineHotspot(v1, t1, .. v5, t5; name; index, cursor; x1, y1, x2, y2;
// enabled; walkX, walkY; dir)   (22:0A4F)
inline void defineHotspot(Ctx &c, std::initializer_list<call::VerbArg> verbs, Ptr name, uint16_t id,
                          uint16_t cursor, call::Rect r, uint16_t enabled, call::Point walk, uint16_t dir) {
	Args a;
	call::verbArgs(a, verbs).p(name).w(id).w(cursor).w(r.x1).w(r.y1).w(r.x2).w(r.y2).w(enabled).w(walk.x).w(walk.y).w(dir);
	c.callFar(22, 0x0A4F, a);
}

// HeroUseAnim(name; kind; sprites: resource; x, y; depth; hotspot: Boolean;
// give, take: item)   (22:720B): hero animation, then the inventory change
// (give with take: replace; give 0xFF: remove take)
inline void heroUseAnim(Ctx &c, Ptr name, uint16_t kind, uint32_t sprites, call::Point at, uint16_t depth,
                        uint16_t hotspot, uint16_t give, uint16_t take) {
	c.callFar(22, 0x720B, Args().p(name).w(kind).d(sprites).w(at.x).w(at.y).w(depth).w(hotspot).w(give).w(take));
}

// HeroUseAnimWithObject(delay; once; mode; name; kind; sprites, sprites2:
// resource; x, y; depth; hotspot; give, take)   (22:72B4)
inline void heroUseAnimWithObject(Ctx &c, uint16_t delay, uint16_t once, uint16_t mode, Ptr name, uint16_t kind,
                                  uint32_t sprites, uint32_t sprites2, call::Point at, uint16_t depth,
                                  uint16_t hotspot, uint16_t give, uint16_t take) {
	c.callFar(22, 0x72B4, Args().w(delay).w(once).w(mode).p(name).w(kind).d(sprites).d(sprites2).w(at.x).w(at.y)
	                          .w(depth).w(hotspot).w(give).w(take));
}

// SeqSetup1(animAt; anim: resource; frameDelay, frameDivisor, renderAtEnd;
// objAt; depth; sprites: resource; hotspot; give, take: item;
// animateObjects)   (22:0003): prepares RunSequence
inline void seqSetup1(Ctx &c, call::Point animAt, uint32_t anim, uint16_t frameDelay, uint16_t frameDivisor,
                      uint16_t renderAtEnd, call::Point objAt, uint16_t depth, uint32_t sprites, uint16_t hotspot,
                      uint16_t give, uint16_t take, uint16_t animateObjects) {
	c.callFar(22, 0x0003, Args().w(animAt.x).w(animAt.y).d(anim).w(frameDelay).w(frameDivisor).w(renderAtEnd)
	                          .w(objAt.x).w(objAt.y).w(depth).d(sprites).w(hotspot).w(give).w(take).w(animateObjects));
}

// SeqSetup2: SeqSetup1 with a second animation   (22:00BD)
inline void seqSetup2(Ctx &c, call::Point animAt, call::Point anim2At, uint32_t anim, uint32_t anim2,
                      uint16_t frameDelay, uint16_t frameDivisor, uint16_t renderAtEnd, call::Point objAt,
                      uint16_t depth, uint32_t sprites, uint16_t hotspot, uint16_t give, uint16_t take,
                      uint16_t animateObjects) {
	c.callFar(22, 0x00BD, Args().w(animAt.x).w(animAt.y).w(anim2At.x).w(anim2At.y).d(anim).d(anim2).w(frameDelay)
	                          .w(frameDivisor).w(renderAtEnd).w(objAt.x).w(objAt.y).w(depth).d(sprites).w(hotspot)
	                          .w(give).w(take).w(animateObjects));
}

// StartDialog(id; mode; npcNode; opt1..opt4)   (19:76DF)
inline void startDialog(Ctx &c, uint16_t id, uint16_t mode, uint16_t npcNode, uint16_t opt1, uint16_t opt2,
                        uint16_t opt3, uint16_t opt4) {
	c.callFar(19, 0x76DF, Args().w(id).w(mode).w(npcNode).w(opt1).w(opt2).w(opt3).w(opt4));
}

// ObjectInit(var obj; x, y; origin: Longint; frame, depth; period; dirty,
// extra)   (24:3CBB)
inline void objectInit(Ctx &c, Ptr obj, call::Point at, uint32_t origin, uint16_t frame, uint16_t depth,
                       uint16_t period, uint16_t dirty, uint16_t extra) {
	c.callFar(24, 0x3CBB, Args().p(obj).w(at.x).w(at.y).d(origin).w(frame).w(depth).w(period).w(dirty).w(extra));
}

// PlaceAnim(x, y; depth; sprites: resource; hotspot)   (22:7040)
inline void placeAnim(Ctx &c, call::Point at, uint16_t depth, uint32_t sprites, uint16_t hotspot) {
	c.callFar(22, 0x7040, Args().w(at.x).w(at.y).w(depth).d(sprites).w(hotspot));
}

// PlaceBackgroundObject(frame; x, y; depth; sprites: resource; hotspot)
// (22:9482)
inline void placeBackgroundObject(Ctx &c, uint16_t frame, call::Point at, uint16_t depth, uint32_t sprites,
                                  uint16_t hotspot) {
	c.callFar(22, 0x9482, Args().w(frame).w(at.x).w(at.y).w(depth).d(sprites).w(hotspot));
}

// SetSoundCue(idx, slot; frame; loop, stopFrame)   (22:941C): sound cue idx
// of the next sequence (see g_soundCues)
inline void setSoundCue(Ctx &c, uint16_t idx, uint16_t slot, uint16_t frame, uint16_t loop, uint16_t stopFrame) {
	c.callFar(22, 0x941C, Args().w(idx).w(slot).w(frame).w(loop).w(stopFrame));
}

// LoadRoom(room; background, mask, palette: resource)   (2:3818)
inline void loadRoom(Ctx &c, uint16_t room, uint32_t background, uint32_t mask, uint32_t palette) {
	c.callFar(2, 0x3818, Args().w(room).d(background).d(mask).d(palette));
}

// SetObjectStates(obj1..3; stop1..3; frame1..3)   (22:01DA): sets the frame
// of up to 3 object slots (0: unused), stopping their animation if asked
inline void setObjectStates(Ctx &c, call::ObjState a, call::ObjState b, call::ObjState d) {
	c.callFar(22, 0x01DA, Args().w(a.obj).w(b.obj).w(d.obj).w(a.stop).w(b.stop).w(d.stop).w(a.frame).w(b.frame)
	                          .w(d.frame));
}

// SeqAfterStates(obj1..3; frame1..3)   (22:02DC): the frames of up to 3
// object slots after the next sequence
inline void seqAfterStates(Ctx &c, call::ObjFrame a, call::ObjFrame b, call::ObjFrame d) {
	c.callFar(22, 0x02DC, Args().w(a.obj).w(b.obj).w(d.obj).w(a.frame).w(b.frame).w(d.frame));
}

// SeqHeroExit(walk; walkFrame; place; placeFrame; animateWalk)   (22:018C):
// after the next sequence the hero walks to `walk` (0: not) or is placed at
// `place` (0: not)
inline void seqHeroExit(Ctx &c, call::Point walk, uint16_t walkFrame, call::Point place, uint16_t placeFrame,
                        uint16_t animateWalk) {
	c.callFar(22, 0x018C, Args().w(walk.x).w(walk.y).w(walkFrame).w(place.x).w(place.y).w(placeFrame).w(animateWalk));
}

// PlaceAnimObject(frame; x, y; depth; sprites: resource; hotspot)   (22:70E4)
inline void placeAnimObject(Ctx &c, uint16_t frame, call::Point at, uint16_t depth, uint32_t sprites,
                            uint16_t hotspot) {
	c.callFar(22, 0x70E4, Args().w(frame).w(at.x).w(at.y).w(depth).d(sprites).w(hotspot));
}

// MusicLoad(slot; song: resource)   (23:1AE2)
inline void musicLoad(Ctx &c, uint16_t slot, uint32_t song) {
	c.callFar(23, 0x1AE2, Args().w(slot).d(song));
}

// SampleLoad(slot; sample: resource; rate)   (23:2527)
inline void sampleLoad(Ctx &c, uint16_t slot, uint32_t sample, uint16_t rate) {
	c.callFar(23, 0x2527, Args().w(slot).d(sample).w(rate));
}

// SpriteSetLoad(var obj; sprites: resource; first)   (24:401D)
inline void spriteSetLoad(Ctx &c, Ptr obj, uint32_t sprites, uint16_t first) {
	c.callFar(24, 0x401D, Args().p(obj).d(sprites).w(first));
}

} // namespace native
