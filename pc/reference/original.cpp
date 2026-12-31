#include "original.h"
#include "../platform/disc.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>

static const uint32_t HEAP = 0x900000, HEAP_SIZE = 0x1500000, TEXT = 0x1E20000;       // free memory of the PS2

// The numbers as bits: in decimal they would depend on how this machine rounds at the moment.
std::string objectLine(const char *type, const char *name, const float *pos, float radius, float height, int flags, short heading, unsigned seed, int c28, int c29)
{
    uint32_t w[5];
    memcpy(w, pos, 12);
    memcpy(w + 3, &radius, 4);
    memcpy(w + 4, &height, 4);
    char t[600];
    snprintf(t, sizeof t, "%s %s at %08x %08x %08x heading %d radius %08x height %08x flags %08x seed %08x %d %d", type, name, w[0], w[1], w[2], heading, w[3], w[4],
             flags, seed, c28, c29);
    return t;
}

extern "C" {                    // platform/disc.cpp
int sceCdReadDvdDualInfo(int *dual, unsigned *second);
int sceCdLayerSearchFile(void *file, const char *name, int layer);
int sceCdRead(unsigned sector, unsigned count, void *to, void *);
int sceCdGetError();
int sceCdStStart(unsigned sector, void *);
int sceCdStRead(unsigned count, unsigned *to, unsigned, unsigned *error);
}

uint32_t Original::need(const char *name) const
{
    uint32_t at = ee.find(name);
    if (!at)
        printf("%s is not in the executable\n", name), exit(1);
    return at;
}

void Original::call(const char *name, const std::vector<uint64_t> &in, const std::vector<float> &floats)
{
    if (ee.error)
        return;
    step = name;
    ee.call(need(name), in.data(), int(in.size()), floats.data(), int(floats.size()));
    total += ee.steps;
}

uint32_t Original::text(const char *t, int place)
{
    const uint32_t at = TEXT + 80 * uint32_t(place);
    snprintf(&ee.at<char>(at), 80, "%s", t);
    return at;
}

void Original::lump(const char *name)
{
    call("lumpLoad__FPc", {text(name)});
    if (ee.error)
        step += std::string(" ") + name;
}

Original::Original(const char *elf) : ee(elf)
{
    ee.limit = 6000000000;
    for (const char *n : {"sceSdRemote", "sceSdRemoteInit", "sceSifCallRpc", "sceSifCheckStatRpc", "sceSifInitRpc", "sceDmaReset", "sceDmaSend", "sceDmaSendN", "sceDmaSync", "sceGsResetPath", "sceGsSyncPath",
                          "sceGsSyncV", "scePadGetState", "scePadRead", "scePadSetActDirect", "scePadSetActAlign", "scePadSetMainMode", "scePadInfoAct", "scePadInfoMode", "scePadInfoPressMode",
                          "scePadEnterPressMode", "sceMcInit", "StartThread", "WakeupThread", "TerminateThread", "SignalSema", "AddIntcHandler", "AddDmacHandler", "EnableIntc", "EnableDmac",
                          "FlushCache", "__malloc_lock", "__malloc_unlock", "PollSema", "_engineCheckStack__FPCci"})
        ee.instead(n, [](EE &e) { e.r[2].lo = 0; });
    for (const char *n : {"sceSdTransToIOP", "sceSifLoadModule", "sceSifSetDma", "scePadGetReqState", "scePadGetSlotMax", "DIntr", "EIntr"})
        ee.instead(n, [](EE &e) { e.r[2].lo = 1; });
    ee.instead("sceSifDmaStat", [](EE &e) { e.r[2].lo = uint64_t(-1); });
    ee.instead("sceSifBindRpc", [](EE &e) { e.at<int>(uint32_t(e.r[4].lo) + 0x24) = 1, e.r[2].lo = 0; });
    ee.instead("sceDmaGetChan", [](EE &e) { e.r[2].lo = 0x1E10000 + 0x100 * (e.r[4].lo & 15); });
        ee.instead("CreateSema", [this](EE &e) { e.r[2].lo = uint64_t(++semas); });
    ee.instead("CreateThread", [this](EE &e) { e.r[2].lo = uint64_t(++threads); });
    ee.instead("sceMcGetInfo", [this](EE &e) {
        for (int k = 6; k < 9; k++)
            if (uint32_t p = uint32_t(e.r[k].lo))
                e.at<int>(p) = 0;
        card = true, e.r[2].lo = 0;
    });
    ee.instead("sceMcGetDir", [this](EE &e) { card = true, e.r[2].lo = 0; });
    ee.instead("sceMcSync", [this](EE &e) {
        if (card && uint32_t(e.r[6].lo))
            e.at<int>(uint32_t(e.r[6].lo)) = -10;
        e.r[2].lo = card ? 1 : uint64_t(-1);
        card = false;
    });
    ee.instead("sceSifAllocIopHeap", [this](EE &e) { e.r[2].lo = iop, iop += (uint32_t(e.r[4].lo) + 0xFF) & ~0xFFu; });
    ee.instead("sceSifFreeIopHeap", [](EE &e) { e.r[2].lo = 0; });
    ee.instead("sceSifQueryMaxFreeMemSize", [](EE &e) { e.r[2].lo = 0x100000; });
    ee.instead("sceSifQueryTotalFreeMemSize", [](EE &e) { e.r[2].lo = 0x100000; });
    auto take = [this](EE &e, uint32_t size) {
        uint32_t p = library;
        library += (size + 15) & ~15u;
        if (library > 0x1EC0000)
            e.error = "the C library took too much memory";
        else
            memset(&e.at<char>(p), 0, size);
        e.r[2].lo = p;
    };
    ee.instead("_malloc_r", [take](EE &e) { take(e, uint32_t(e.r[5].lo)); });
    ee.instead("_calloc_r", [take](EE &e) { take(e, uint32_t(e.r[5].lo) * uint32_t(e.r[6].lo)); });
    ee.instead("_free_r", [](EE &) {});
    ee.instead("scePrintf", [](EE &e) {
        if (getenv("SAY"))
            fprintf(stderr, "[%s]", e.text(uint32_t(e.r[4].lo)).c_str());
    });
    // the drive is the one of the port (platform/disc.cpp); the game's own file functions run as they are
    ee.instead("WaitSema", [this](EE &e) { e.at<int>(need("vblankCount"))++; });          // as in platform/system.cpp: whoever waits for the next picture gets it at once
    ee.instead("sceCdReadDvdDualInfo", [](EE &e) { e.r[2].lo = uint64_t(sceCdReadDvdDualInfo(&e.at<int>(uint32_t(e.r[4].lo)), &e.at<unsigned>(uint32_t(e.r[5].lo)))); });
    ee.instead("sceCdSearchFile", [](EE &e) { e.r[2].lo = uint64_t(sceCdLayerSearchFile(&e.at<char>(uint32_t(e.r[4].lo)), &e.at<char>(uint32_t(e.r[5].lo)), 0)); });
    ee.instead("sceCdLayerSearchFile", [](EE &e) { e.r[2].lo = uint64_t(sceCdLayerSearchFile(&e.at<char>(uint32_t(e.r[4].lo)), &e.at<char>(uint32_t(e.r[5].lo)), int(e.r[6].lo))); });
    ee.instead("sceCdRead", [](EE &e) { e.r[2].lo = uint64_t(sceCdRead(unsigned(e.r[4].lo), unsigned(e.r[5].lo), &e.at<char>(uint32_t(e.r[6].lo)), nullptr)); });
    ee.instead("sceCdSync", [](EE &e) { e.r[2].lo = 0; });
    ee.instead("sceCdGetError", [](EE &e) { e.r[2].lo = uint64_t(sceCdGetError()); });
    ee.instead("sceCdStInit", [](EE &e) { e.r[2].lo = 1; });
    ee.instead("sceCdStStart", [](EE &e) { e.r[2].lo = uint64_t(sceCdStStart(unsigned(e.r[4].lo), nullptr)); });
    ee.instead("sceCdStRead", [](EE &e) { e.r[2].lo = uint64_t(sceCdStRead(unsigned(e.r[4].lo), &e.at<unsigned>(uint32_t(e.r[5].lo)), 0, &e.at<unsigned>(uint32_t(e.r[7].lo)))); });
    for (const char *n : {"sceCdStPause", "sceCdStResume", "sceCdStStop"})
        ee.instead(n, [](EE &e) { e.r[2].lo = 1; });
    std::ifstream symbols("config/symbol_addrs.txt");
    for (std::string s; std::getline(symbols, s);)
        if (s.rfind("_vt$", 0) == 0)
            types[uint32_t(strtoul(s.c_str() + s.find("0x"), nullptr, 16))] = s.substr(4, s.find(' ') - 4);
}

void Original::start()
{
    call("__main", {});                                     // the constructors of the variables
    call("memInit__FPvi", {HEAP, HEAP_SIZE});
    call("cdInit__Fv", {});
    call("emathInit__Fv", {});
    call("textureAllocateCacheBuffer__Fv", {});
    call("textureInit__Fii", {0x200000, 0x200000});
    for (const char *n : {"blockAllocInit__Fv", "listInit__Fv"})
        call(n, {});
    call("soundInit__Ff", {}, {1.0f});
    for (const char *n : {"scriptInit__Fv", "animInit__Fv", "objectInit__Fv", "worldInit__Fv", "floorInit__Fv"})
        call(n, {});
    lump("engine.lmp");
    lump("font.lmp");
    call("lumpLock__Fi", {100000});
    for (const char *n : {"P_Init__Fv", "lightInit__Fv", "cutInitNet__Fv", "commInitNet__Fv", "DLG_InitNet__Fv", "hudInitNet__Fv", "inventoryInitNet__Fv", "textInitNet__Fv", "shopInitNet__Fv", "picInit__4itemv"})
        call(n, {});
    call("MC_Init__Fi", {0});
    for (const char *n : {"DLG_Init__Fv", "gameobjInit__Fv", "gameBoot__Fv", "gameInit__Fv"})
        call(n, {});
    lump("mouth.lmp");
    lump("gtext.lmp");
    lump("interfac.lmp");
    call("lumpLock__Fi", {100});
    lump("fx.lmp");
    call("lumpLock__Fi", {50});
    call("gameInitGlobalSounds__Fv", {});
    const char *found[][3] = {{"defaultFont", "font.lmp", "gamefonta.fnt"}, {"mediumFont", "font.lmp", "gamefontmed.fnt"}, {"smallFont", "font.lmp", "gamefontsmall.fnt"}, {"haloTexture1", "engine.lmp", "halo1.tex"}, {"haloTexture2", "fx.lmp", "halo2.tex"}, {"haloTexture3", "fx.lmp", "halo3.tex"}, {"haloTexture4", "fx.lmp", "halo4.tex"}, {"haloTexture5", "fx.lmp", "wisphalo.tex"}, {"haloTexture6", "fx.lmp", "halo5.tex"}, {"haloTexture7", "fx.lmp", "halo7.tex"}, {"haloTexture8", "fx.lmp", "halo8.tex"}};
    for (auto &f : found) {
        call("lumpFindResource__FPcT0", {text(f[1]), text(f[2], 1)});
        ee.at<uint32_t>(need(f[0])) = uint32_t(ee.r[2].lo);
    }
}

std::vector<uint32_t> Original::objects()
{
    std::vector<uint32_t> found;
    auto visit = [&](uint32_t head) {
        for (uint32_t n = ee.at<uint32_t>(head); n; n = ee.at<uint32_t>(n))
            if (uint32_t o = ee.at<uint32_t>(n + 0xC))
                found.push_back(o);
    };
    const uint32_t grid = need("objectGrid"), ghosts = need("ghostObjectGrid");
    for (uint32_t k = 0; k < 120 * 120; k++) {
        visit(grid + 4 * k);
        visit(ghosts + 4 * k);
    }
    visit(0x486890);                                            // offTheGrid_00486890
    return found;
}

std::string Original::line(uint32_t o)
{
    const uint32_t name = ee.at<uint32_t>(o + 0x34);
    auto type = types.find(ee.at<uint32_t>(o + 0x48));
    std::string s = objectLine(type != types.end() ? type->second.c_str() : "?", name ? ee.text(name).c_str() : "-", &ee.at<float>(o + 0x10), ee.at<float>(o + 0x1C), ee.at<float>(o + 0x20), ee.at<int>(o + 0xC),
                               ee.at<short>(o + 0x38), ee.at<uint32_t>(o + 0x44), ee.at<char>(o + 0x28), ee.at<char>(o + 0x29));
    for (uint32_t tags = ee.at<uint32_t>(o + 0x2C); tags && ee.at<uint32_t>(tags); tags += 4)
        s += " |" + ee.text(ee.at<uint32_t>(tags));
    return s;
}
