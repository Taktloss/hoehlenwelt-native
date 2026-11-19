// Records of the game in guest memory: objects, hotspots, items, inventory.
//
// The data stays where the original keeps it (the data segment, see
// globals.h); these are the field offsets and accessors, so that native code
// reads "c.rb(o, obj::FRAME)" instead of "c.rb(o, 0x340)".
#pragma once

#include <functional>
#include <string>
#include "globals.h"
#include "native.h"

namespace native {

// ---- object record (0x377 bytes): g_objects[n], n from 1 (2 = the hero),
// and the user interface objects g_uiObjects[k]
namespace obj {
constexpr uint16_t SIZE = 0x377;
constexpr uint16_t ACTIVE = 0x000;     // byte: in use
constexpr uint16_t CHANGED = 0x001;    // byte: to be redrawn (EndFrame clears it)
constexpr uint16_t LAYER = 0x002;      // byte: 0xFF = hidden (under the inventory bar)
constexpr uint16_t MODE = 0x003;       // byte: animation mode (AnimateObjects)
constexpr uint16_t POS = 0x008;        // longint: y * 640 + x
constexpr uint16_t FRAMES = 0x00C;     // ptr[136]: frame sprites, 1-based
constexpr uint16_t HOTSPOT_ID = 0x230; // word
constexpr uint16_t FRAME = 0x340;      // byte: current frame
constexpr uint16_t NUM_FRAMES = 0x341; // byte
constexpr uint16_t DEPTH = 0x342;      // byte
constexpr uint16_t WIDTH = 0x343;      // word
constexpr uint16_t HEIGHT = 0x345;     // byte
constexpr uint16_t X = 0x346;          // word
constexpr uint16_t Y = 0x348;          // word
constexpr uint16_t ORIGIN = 0x34A;     // longint: subtracted from the position
constexpr uint16_t PERIOD = 0x34E;     // word: animation step every PERIOD frames
constexpr uint16_t CHANCE = 0x350;     // word: start chance per 10000 (random modes); with
                                       // MASKED == INSET the inset on each side
constexpr uint16_t RUNNING = 0x352;    // byte: animation running
constexpr uint16_t EXTRA = 0x353;      // byte: ObjectInit's last argument
constexpr uint16_t SOUNDS = 0x354;     // byte[4]: sample slots played ..
constexpr uint16_t SOUND_FRAMES = 0x358; // byte[4]: .. at these frames (looping modes)
constexpr uint16_t MASKED = 0x35C;     // byte: 0 = opaque copy, INSET: inset by CHANCE
constexpr uint16_t CLIP_LEFT = 0x35D;  // int16: overhang left of the screen ..
constexpr uint16_t CLIP_RIGHT = 0x35F; // int16: .. and right; both 0: not clipped
constexpr uint16_t HSTEP = 0x361;      // word: scaled drawing: horizontal step per 100
constexpr uint16_t VSTEP = 0x363;      // word: vertical step per 100 (0: not scaled)
constexpr uint16_t HDROP = 0x365;      // byte: pixels dropped per line
constexpr uint16_t VDROP = 0x366;      // byte: lines dropped
constexpr uint16_t SEQ_POS = 0x367;    // byte: position in the frame sequence
constexpr uint16_t SEQ_TABLE = 0x376;  // byte: g_randomSeqs index
constexpr uint8_t INSET = 0x7B;        // MASKED value
} // namespace obj

// a text sprite from the font glyphs (text.cpp)
uint16_t buildTextSprite(Ctx &c, const std::string &s, uint8_t colour, Ptr dst, bool spaced = true);

// GameMenu: the current room's objects placed again (room.cpp)
void menuRoomSetup(Ctx &c, Regs &r, uint8_t room, uint8_t arg);
// MapScreen: the current room's objects placed again (room.cpp)
void mapRoomSetup(Ctx &c, Regs &r, uint8_t room);

// the cursor shown in the back buffer while present() runs (draw.cpp)
void cursorOverBackBuffer(Ctx &c, Ptr buf, const std::function<void()> &present);

// the next frame awaited (g_frameDone set until the timer's g_frameFlag)
inline void frameWait(Ctx &c) {
	c.s8(g_frameDone, 1);
	while (!c.g8(g_frameFlag))
		c.poll();
	c.s8(g_frameDone, 0);
	c.s8(g_frameFlag, 0);
}

inline Ptr gameObject(const Ctx &c, int n) { return c.ds((uint16_t)(g_objects + n * obj::SIZE)); }

// user interface objects: the scroll arrows and the inventory slots
constexpr int UI_ARROW_LEFT = 0, UI_ARROW_RIGHT = 1;
inline Ptr uiObject(const Ctx &c, int k) { return c.ds((uint16_t)(g_uiObjects + k * obj::SIZE)); }
inline uint16_t uiObjectOff(int k) { return (uint16_t)(g_uiObjects + k * obj::SIZE); }

// ---- hotspot info (0x2F bytes): g_hotspotInfo[id]
namespace hsinfo {
constexpr uint16_t SIZE = 0x2F;
constexpr uint16_t VERBS = 0x00;     // byte[5]
constexpr uint16_t VERB_ARGS = 0x05; // byte[5]
constexpr uint16_t ICONS = 0x0A;     // byte[5]: icon class of each verb
constexpr uint16_t NAME = 0x10;      // string[30]
constexpr int NAME_LEN = 30;
} // namespace hsinfo

inline Ptr hotspotInfo(const Ctx &c, int id) { return c.ds((uint16_t)(g_hotspotInfo + id * hsinfo::SIZE)); }

// ---- item record (0x29 bytes): g_items[id], id 1 = no item
namespace item {
constexpr uint16_t SIZE = 0x29;
constexpr uint16_t NAME = 0x00;      // string[20]
constexpr uint16_t VERBS = 0x16;     // byte[5]
constexpr uint16_t VERB_ARGS = 0x1B; // byte[5]
constexpr int NAME_LEN = 20;
constexpr uint8_t NONE = 1;
} // namespace item

constexpr uint16_t itemOff(uint8_t id) { return (uint16_t)(g_items + id * item::SIZE); }
inline Ptr itemRec(const Ctx &c, uint8_t id) { return c.ds(itemOff(id)); }

// ---- inventory: the item list g_invItems, 12 visible slots from the
// scroll position g_inventoryScroll on; slot s (1..12) is hotspot s + 1
namespace inv {
constexpr int VISIBLE = 12;
constexpr uint8_t HOTSPOT_BAR = 1;    // the strip at the top that opens the bar
constexpr uint8_t HOTSPOT_SLOT1 = 2;  // .. 13
constexpr uint8_t HOTSPOT_MENU = 0x0E;
constexpr uint8_t HOTSPOT_MAP = 0x0F;
constexpr uint8_t HOTSPOT_LEFT = 0x10;
constexpr uint8_t HOTSPOT_RIGHT = 0x11;
constexpr int SLOT_X = 0x6E, SLOT_DX = 0x23; // first slot, distance
} // namespace inv

// the item in visible slot s (1..12; 13 = the first one right of the bar)
inline uint8_t slotItem(const Ctx &c, int s) {
	return c.g8((uint16_t)(g_invItems + c.g8(g_inventoryScroll) + s - 1));
}
inline Ptr slotObject(const Ctx &c, int s) { return uiObject(c, 1 + s); }

// the open inventory bar (engine.cpp): opened, its scroll arrows
// (hotspot LEFT/RIGHT under the pointer), a pressed arrow released
void inventoryBarOpen(Ctx &c, int lastObject);
void inventoryBarScroll(Ctx &c, uint8_t hotspot);
void inventoryBarReleaseArrows(Ctx &c);

} // namespace native
