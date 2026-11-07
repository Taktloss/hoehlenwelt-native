// Game resources: every resource is addressed by a longint
// ref = file number * 10 000 000 + offset  ->  HW.<nnn>, Seek(offset).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace native {

class Ctx;

// DOS file name the original builds for a resource file number
std::string resourceFileName(Ctx &c, uint32_t fileNo);
// read the length-prefixed resource at ref (u32 size + data)
bool readResource(Ctx &c, uint32_t ref, std::vector<uint8_t> &out);

} // namespace native
