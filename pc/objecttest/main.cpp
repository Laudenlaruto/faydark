// A level with its objects and scripts, loaded by the game's code here and by the PS2's own instructions (pc/ee), and the objects compared.
//   objecttest <image> <level> [random number]        "levels" lists them, LIST=1 prints the objects, MISTAKE=1 changes one, to see that the test notices
#include "objecttest.h"
#include "../data/data.h"
#include "../data/functions.h"
#include "../ee/ee.h"
#include "../platform/disc.h"
#include "../platform/platform.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <unistd.h>

static const uint32_t HEAP = 0x900000, HEAP_SIZE = 0x1500000;       // free memory of the PS2

// The numbers as bits: in decimal they would depend on how this machine rounds at the moment.
static std::string line(const char *type, const char *name, const float *pos, float radius, float height, int flags, short heading, unsigned seed, int c28, int c29)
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

static std::vector<std::string> here;
static std::vector<void *> objects;

static const std::vector<unsigned char> &file(const std::string &name)
{
    static std::map<std::string, std::vector<unsigned char>> files;
    auto i = files.find(name);
    if (i == files.end())
        i = files.emplace(name, disc::whole(("\\BG\\DATA\\" + name).c_str())).first;
    return i->second;
}

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IOLBF, 0);
    if (argc < 3 || !disc::open(argv[1]))
        return printf("%s\n", argc < 3 ? "objecttest <image> <level> [random number]" : disc::problem.c_str()), 1;
    data::function = gameFunction;
    if (!data::load(disc::whole("SLUS_205.65")))
        return printf("%s\n", data::problems[0].c_str()), 1;
    const std::string level = argv[2];
    if (level == "levels") {                                    // their names, for run.sh
        std::set<std::string> names;
        for (int layer = 0; layer < 2; layer++)
            for (std::string n : disc::list("\\BG\\DATA", layer))
                if (n.size() > 4 && n.substr(n.size() - 4) == ".GOB") {
                    n.resize(n.size() - 4);
                    for (char &c : n)
                        c = char(tolower(c));
                    names.insert(n);
                }
        for (const std::string &n : names)
            printf("%s\n", n.c_str());
        fflush(stdout);
        _exit(0);
    }
    const unsigned random = argc > 3 ? unsigned(atoi(argv[3])) : 1234;
    std::string entrance;
    for (int i = 0; const char *n = levelInTable(i); i++)
        if (entrance.empty() && std::string(n).substr(0, level.size() + 1) == level + "_")
            entrance = n + level.size() + 1;

    // here
    unsigned a, b;
    {
        PS2Numbers numbers;
        loadLevel(level.c_str(), entrance.c_str(), random);
        randomStates(&a, &b);
        visitObjects([](const ObjectSeen *o) {
            std::string s = line(o->type, o->name ? o->name : "-", o->pos, o->radius, o->height, o->flags, o->heading, o->seed, o->c28, o->c29);
            for (char **t = o->tags; t && *t; t++)
                s += std::string(" |") + *t;
            here.push_back(s);
            objects.push_back(o->object);
        });
    }

    // the PS2
    EE ee(getenv("ELF") ? getenv("ELF") : "build/pc/program.elf");
    ee.limit = 6000000000;
    auto need = [&](const char *name) {
        uint32_t at = ee.find(name);
        if (!at)
            printf("%s is not in the executable\n", name), exit(1);
        return at;
    };
    for (const char *n : {"sceSdRemote", "sceSdRemoteInit", "sceSifCallRpc", "sceSifCheckStatRpc", "sceSifInitRpc", "sceDmaReset", "sceDmaSend", "sceDmaSendN", "sceDmaSync", "sceGsResetPath", "sceGsSyncPath",
                          "sceGsSyncV", "scePadGetState", "scePadRead", "scePadSetActDirect", "scePadSetActAlign", "scePadSetMainMode", "scePadInfoAct", "scePadInfoMode", "scePadInfoPressMode",
                          "scePadEnterPressMode", "sceMcInit", "StartThread", "WakeupThread", "TerminateThread", "SignalSema", "WaitSema", "AddIntcHandler", "AddDmacHandler", "EnableIntc", "EnableDmac",
                          "FlushCache", "__malloc_lock", "__malloc_unlock", "cdInit__Fv", "_engineCheckStack__FPCci"})
        ee.instead(n, [](EE &e) { e.r[2].lo = 0; });
    for (const char *n : {"sceSdTransToIOP", "sceSifLoadModule", "sceSifSetDma", "scePadGetReqState", "scePadGetSlotMax", "DIntr", "EIntr"})
        ee.instead(n, [](EE &e) { e.r[2].lo = 1; });
    ee.instead("sceSifDmaStat", [](EE &e) { e.r[2].lo = uint64_t(-1); });
    ee.instead("sceSifBindRpc", [](EE &e) { e.at<int>(uint32_t(e.r[4].lo) + 0x24) = 1, e.r[2].lo = 0; });
    ee.instead("sceDmaGetChan", [](EE &e) { e.r[2].lo = 0x1E10000 + 0x100 * (e.r[4].lo & 15); });
    int numbers = 0, threads = 1;
    ee.instead("CreateSema", [&](EE &e) { e.r[2].lo = uint64_t(++numbers); });
    ee.instead("CreateThread", [&](EE &e) { e.r[2].lo = uint64_t(++threads); });
    bool card = false;
    ee.instead("sceMcGetInfo", [&](EE &e) {
        for (int k = 6; k < 9; k++)
            if (uint32_t p = uint32_t(e.r[k].lo))
                e.at<int>(p) = 0;
        card = true, e.r[2].lo = 0;
    });
    ee.instead("sceMcGetDir", [&](EE &e) { card = true, e.r[2].lo = 0; });
    ee.instead("sceMcSync", [&](EE &e) {
        if (card && uint32_t(e.r[6].lo))
            e.at<int>(uint32_t(e.r[6].lo)) = -10;
        e.r[2].lo = card ? 1 : uint64_t(-1);
        card = false;
    });
    uint32_t iop = 0x10000;
    ee.instead("sceSifAllocIopHeap", [&](EE &e) { e.r[2].lo = iop, iop += (uint32_t(e.r[4].lo) + 0xFF) & ~0xFFu; });
    ee.instead("sceSifFreeIopHeap", [](EE &e) { e.r[2].lo = 0; });
    ee.instead("sceSifQueryMaxFreeMemSize", [](EE &e) { e.r[2].lo = 0x100000; });
    ee.instead("sceSifQueryTotalFreeMemSize", [](EE &e) { e.r[2].lo = 0x100000; });
    uint32_t library = 0x1E30000;                               // the C library's own heap: what it needs to read numbers with a point
    auto take = [&](EE &e, uint32_t size) {
        uint32_t p = library;
        library += (size + 15) & ~15u;
        if (library > 0x1EC0000)
            e.error = "the C library took too much memory";
        else
            memset(&e.at<char>(p), 0, size);
        e.r[2].lo = p;
    };
    ee.instead("_malloc_r", [&](EE &e) { take(e, uint32_t(e.r[5].lo)); });
    ee.instead("_calloc_r", [&](EE &e) { take(e, uint32_t(e.r[5].lo) * uint32_t(e.r[6].lo)); });
    ee.instead("_free_r", [](EE &) {});
    ee.instead("scePrintf", [](EE &e) {
        if (getenv("SAY"))
            fprintf(stderr, "[%s]", e.text(uint32_t(e.r[4].lo)).c_str());
    });
    ee.instead("cdDirectoryLookup__FPcPiT1i", [](EE &e) {
        std::string n = e.text(uint32_t(e.r[4].lo));
        size_t size = file(n).size();
        if (uint32_t(e.r[5].lo))
            e.at<int>(uint32_t(e.r[5].lo)) = 1;
        if (uint32_t(e.r[6].lo))
            e.at<int>(uint32_t(e.r[6].lo)) = int(size);
        e.r[2].lo = size != 0;
    });
    ee.instead("cdLoad__FPcPvii", [](EE &e) {
        const std::vector<unsigned char> &d = file(e.text(uint32_t(e.r[4].lo)));
        size_t size = e.r[6].lo ? size_t(uint32_t(e.r[6].lo)) : d.size(), from = uint32_t(e.r[7].lo);
        size = std::min(size, d.size() > from ? d.size() - from : 0);
        memcpy(&e.at<char>(uint32_t(e.r[5].lo)), d.data() + from, size);
    });
    std::string step;
    auto call = [&](const char *name, std::vector<uint64_t> in, float x = 0) {
        if (ee.error)
            return;
        step = name;
        ee.call(need(name), in.data(), int(in.size()), &x, 1);
    };
    const uint32_t TEXT = 0x1E20000;
    auto lump = [&](const char *name) {
        strcpy(&ee.at<char>(TEXT), name);
        call("lumpLoad__FPc", {TEXT});
        step += std::string(" ") + name;
    };
    call("__main", {});                                     // the constructors of the variables
    call("memInit__FPvi", {HEAP, HEAP_SIZE});
    call("emathInit__Fv", {});
    call("textureAllocateCacheBuffer__Fv", {});
    call("textureInit__Fii", {0x200000, 0x200000});
    for (const char *n : {"blockAllocInit__Fv", "listInit__Fv"})
        call(n, {});
    call("soundInit__Ff", {}, 1.0f);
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
    uint32_t name = need("levelName");
    strcpy(&ee.at<char>(name + 0x51), level.c_str());
    strcpy(&ee.at<char>(name + 0xA1), entrance.c_str());
    ee.at<signed char>(name + 0xF1) = -1;
    strcpy(&ee.at<char>(need("engineCurrentLevelName")), level.c_str());
    ee.at<int>(need("nmPlayers")) = 1;
    ee.at<char>(need("coreLoadingScreenRunning")) = 1;
    ee.at<uint32_t>(need("eRandState")) = ee.at<uint32_t>(need("syncRandState")) = random;
    ee.at<uint32_t>(need("gstart")) = ee.at<uint32_t>(need("glistp")) = 0x1EC0000;
    call("gameLoadWorld__FPc", {name + 0x51});
    if (ee.error)
        return printf("%-9s the reference stopped in %s: %s at %08x, after %llu instructions; here %zu objects\n", level.c_str(), step.c_str(), ee.error, ee.last, (unsigned long long)ee.steps, here.size()), 1;

    std::map<uint32_t, std::string> types;
    std::ifstream symbols("config/symbol_addrs.txt");
    for (std::string s; std::getline(symbols, s);)
        if (s.rfind("_vt$", 0) == 0)
            types[uint32_t(strtoul(s.c_str() + s.find("0x"), nullptr, 16))] = s.substr(4, s.find(' ') - 4);
    std::vector<std::string> there;
    std::vector<uint32_t> places;
    auto visit = [&](uint32_t head) {
        for (uint32_t n = ee.at<uint32_t>(head); n; n = ee.at<uint32_t>(n)) {
            uint32_t o = ee.at<uint32_t>(n + 0xC), text = ee.at<uint32_t>(o + 0x34), tags = ee.at<uint32_t>(o + 0x2C);
            if (!o)
                continue;
            std::string s = line(types.count(ee.at<uint32_t>(o + 0x48)) ? types[ee.at<uint32_t>(o + 0x48)].c_str() : "?", text ? ee.text(text).c_str() : "-", &ee.at<float>(o + 0x10), ee.at<float>(o + 0x1C),
                                 ee.at<float>(o + 0x20), ee.at<int>(o + 0xC), ee.at<short>(o + 0x38), ee.at<uint32_t>(o + 0x44), ee.at<char>(o + 0x28), ee.at<char>(o + 0x29));
            for (; tags && ee.at<uint32_t>(tags); tags += 4)
                s += " |" + ee.text(ee.at<uint32_t>(tags));
            there.push_back(s);
            places.push_back(o);
        }
    };
    for (uint32_t k = 0; k < 120 * 120; k++) {
        visit(need("objectGrid") + 4 * k);
        visit(need("ghostObjectGrid") + 4 * k);
    }
    visit(0x486890);                                            // offTheGrid_00486890

    if (getenv("MISTAKE") && !here.empty())
        here[here.size() / 2].back() ^= 1;
    if (getenv("LIST"))
        for (const std::string &s : here)
            printf("  %s\n", s.c_str());
    int different = 0;
    for (size_t k = 0; k < std::max(here.size(), there.size()); k++) {
        std::string x = k < here.size() ? here[k] : "nothing", y = k < there.size() ? there[k] : "nothing";
        if (x != y && different++ < (getenv("ALL") ? 1000 : 2))
            printf("  %s object %zu\n    here    %s\n    the PS2 %s\n", level.c_str(), k, x.substr(0, 330).c_str(), y.substr(0, 330).c_str());
    }
    // the creatures in a few poses
    int poses = 0, bones = 0, wrong = 0, kept = 0;
    for (size_t k = 0; k < objects.size() && !different; k++) {
        const uint32_t animation = places[k] + 0x120;
        if (!(ee.at<int>(places[k] + 0xC) & 0x20) || !ee.at<char>(animation + 4))
            continue;
        // the game keeps only so many animations unpacked, and looks for a free place forever when more must stay (0x4800)
        if ((ee.at<short>(animation + 8 + 0x1C) & 0x4800) && ++kept > 20)
            continue;
        for (float seconds : {0.0f, 0.13f, 0.4f}) {
            const short *rows = nullptr;
            int n;
            {
                PS2Numbers numbers;
                n = pose(objects[k], seconds, &rows);
            }
            uint64_t in[2] = {animation, 0};
            const uint64_t advance[4] = {animation, TEXT + 0x100, TEXT + 0x110, TEXT + 0x120};
            ee.call(need("animAdvanceAnimationTime__FP14AnimationStatefP6Point3P6Point2Ps"), advance, 4, &seconds, 1);
            if (!ee.error)
                ee.call(need("evaluateAnimation__FP14AnimationStateb"), in, 2, nullptr, 0);
            if (ee.error)
                return printf("%-9s the reference stopped in the pose of %s: %s at %08x\n", level.c_str(), here[k].substr(0, 40).c_str(), ee.error, ee.last), 1;
            const uint32_t at = ee.at<uint32_t>(animation);
            const int m = at ? ee.at<short>(at + 8) : 0;
            poses += n > 0, bones += n;
            if (n != m || (n && memcmp(rows, &ee.at<short>(at + 0x10), size_t(n) * 24))) {
                if (getenv("ALL") && n == m) {
                    int numbers = 0, most = 0, first = -1;
                    for (int i = 0; i < n * 12; i++)
                        if (int d = std::abs(rows[i] - ee.at<short>(at + 0x10 + 2 * uint32_t(i))))
                            numbers++, most = std::max(most, d), first = first < 0 ? i : first;
                    printf("    %d numbers, by up to %d, the first in bone %d, number %d: %d, the PS2 %d; slots %d\n", numbers, most, first / 12, first % 12, rows[first], ee.at<short>(at + 0x10 + 2 * uint32_t(first)),
                           ee.at<char>(animation + 4));
                }
                if (wrong++ < (getenv("ALL") ? 1000 : 2))
                    printf("  %s: another pose after %g seconds, %s; %d bones, the PS2 %d\n", level.c_str(), seconds, here[k].substr(0, 40).c_str(), n, m);
            }
        }
    }
    unsigned c = ee.at<uint32_t>(need("eRandState")), d = ee.at<uint32_t>(need("syncRandState"));
    bool same = !different && !wrong && a == c && b == d;
    printf("%-9s %4zu objects, %4d poses, %5d bones: %s", level.c_str(), there.size(), poses, bones, same ? "the same\n" : "");
    if (!same)
        printf("%d objects and %d poses differ, random numbers %08x %08x, the PS2 %08x %08x\n", different, wrong, a, b, c, d);
    return !same;
}
