#include "resource.h"

#include <cstdio>

#include "../fileutil.h"
#include "../vfs.h"
#include "native.h"

namespace native {

namespace {
constexpr uint16_t G_CD_PATH = 0xFAEA; // string[69]: drive and directory of the CD
}

std::string resourceFileName(Ctx &c, uint32_t fileNo) {
	char num[16];
	snprintf(num, sizeof(num), "%03u", fileNo % 1000);
	// HW.012 belongs to the minimal installation in the game directory
	if (std::string(num) == "012")
		return std::string("HW.") + num;
	return c.pstr(c.ds(G_CD_PATH)) + "HW." + num;
}

bool readResource(Ctx &c, uint32_t ref, std::vector<uint8_t> &out) {
	std::string hostPath;
	FILE *f = c.m.vfs.openHost(resourceFileName(c, ref / 10000000), false, false, hostPath);
	if (!f)
		return false;
	uint8_t hdr[4];
	bool ok = fsu::seek(f, ref % 10000000, SEEK_SET) == 0 && fread(hdr, 1, 4, f) == 4;
	if (ok) {
		uint32_t size = hdr[0] | (hdr[1] << 8) | (hdr[2] << 16) | ((uint32_t)hdr[3] << 24);
		out.resize(size);
		ok = size < (64u << 20) && fread(out.data(), 1, size, f) == size;
	}
	fclose(f);
	return ok;
}

} // namespace native
