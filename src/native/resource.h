// Game resources: every resource is addressed by a longint
// ref = file number * 10 000 000 + offset  ->  HW.<nnn>, Seek(offset).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace native {

class Ctx;

// the interface colours 0..63 the game sets itself, in percent (r, g, b)
extern const uint8_t INTERFACE_COLOURS[0xC0];
// the font glyph (1-based frame of the font sprite set) of a CP437 character
uint8_t fontGlyphOfChar(uint8_t ch);

// DOS file name the original builds for a resource file number
std::string resourceFileName(Ctx &c, uint32_t fileNo);
// read the length-prefixed resource at ref (u32 size + data)
bool readResource(Ctx &c, uint32_t ref, std::vector<uint8_t> &out);

} // namespace native
