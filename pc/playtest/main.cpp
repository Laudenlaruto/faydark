// A new game in a level, played for some frames by the game's code here and by the PS2's own instructions (pc/ee), with the same controller. After every frame all objects, the
// player's record and both generators of random numbers are compared; it stops at the first difference.
//   playtest <image> <level> [frames] [random number]        LIST=1 prints the creatures after the last frame, STILL=1 leaves the controller alone, FIGHT=1 puts the player in front of an enemy every 150 frames, MISTAKE=n spoils frame n
#include "playtest.h"
#include "../data/data.h"
#include "../data/functions.h"
#include "../platform/disc.h"
#include "../platform/platform.h"
#include "../reference/fields.h"
#include "../reference/original.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static std::vector<std::string> here;
static std::vector<const void *> objects;
static std::vector<std::string> kinds;

static std::string creatureLine(const CreatureSeen &c)
{
    char t[400];
    uint32_t w[2];
    memcpy(w, &c.hitPoints, 8);
    int n = snprintf(t, sizeof t, " hp %08x damage %08x state %d timer %d", w[0], w[1], c.state, c.stateTimer);
    for (int i = 0; i < c.slots && i < 8; i++) {
        memcpy(w, &c.position[i], 4), memcpy(w + 1, &c.weight[i], 4);
        n += snprintf(t + n, sizeof t - size_t(n), " [%08x %08x]", w[0], w[1]);
    }
    return t;
}

// What the player does: stands, walks some way, hits, in turns that depend on the random number.
static PadBytes controller(unsigned frame, unsigned random)
{
    PadBytes p = {0, 128, 128, 128, 128, 0, 0};
    if (getenv("STILL") || frame < 30)
        return p;
    if (getenv("FIGHT")) {
        p.buttons = frame % 150 < 5 ? 0 : (frame / 8) % 2 ? 0x40 : 0;           // blow after blow
        if (frame % 300 > 250)
            p.buttons = (frame / 8) % 2 ? 0x10 : 0x80;                          // and what the other buttons do
        return p;
    }
    unsigned turn = frame / 40, r = (turn * 2654435761u) ^ (random * 40503u);
    r ^= r >> 15;
    static const uint8_t way[8][2] = {{128, 0}, {218, 38}, {255, 128}, {218, 218}, {128, 255}, {38, 218}, {0, 128}, {38, 38}};
    if (r & 3)
        p.leftX = way[r >> 4 & 7][0], p.leftY = way[r >> 4 & 7][1];
    if ((r >> 8 & 3) == 0 && frame % 12 < 6)
        p.buttons = 0x40;                       // the cross: a blow
    if ((r >> 8 & 15) == 5 && frame % 40 < 3)
        p.buttons = 0x20;
    return p;
}

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IOLBF, 0);
    if (argc < 3 || !disc::open(argv[1]))
        return printf("%s\n", argc < 3 ? "playtest <image> <level> [frames] [random number]" : disc::problem.c_str()), 1;
    data::function = gameFunction;
    if (!data::load(disc::whole("SLUS_205.65")))
        return printf("%s\n", data::problems[0].c_str()), 1;
    std::string level = argv[2];
    const unsigned frames = argc > 3 ? unsigned(atoi(argv[3])) : 300, random = argc > 4 ? unsigned(atoi(argv[4])) : 1234;
    for (int i = 0; const char *n = levelInTable(i); i++)       // the first entrance, where there are some
        if (level.find('_') == std::string::npos && std::string(n).substr(0, level.size() + 1) == level + "_") {
            level = n;
            break;
        }
    const int race = int(random % 10);

    // the start, on both sides
    {
        PS2Numbers numbers;
        newGame(level.c_str(), race, random);
    }
    Original ps2("build/pc/program.elf");
    EE &ee = ps2.ee;
    auto word = [&](const char *n) -> uint32_t & { return ee.at<uint32_t>(ps2.need(n)); };
    auto failed = [&](const char *when) {
        if (ee.error)
            printf("%-12s the reference stopped %s in %s: %s at %08x\n", argv[2], when, ps2.step.c_str(), ee.error, ee.last);
        return ee.error != nullptr;
    };
    ps2.start();
    word("eRandState") = word("syncRandState") = random;
    word("nmPlayers") = word("gameDifficulty") = 1;
    ps2.call("playerInit__FiiPcScScScScT2", {0, uint64_t(race), ps2.text("Tester"), 0, 0, 0, 0, 0});
    word("gamePlayersPresent") = 1;
    auto task = [&](const char *function, int priority, const char *name, int flags) {
        // the names of the tasks are kept: they lie behind one another
        static uint32_t at = 0x1E21100;
        strcpy(&ee.at<char>(at), name);
        ps2.call("engineAddTask__FPFv_viPci", {ps2.need(function), uint64_t(priority), at, uint64_t(flags)});
        at += 32;
    };
    task("worldRunWaterTask__Fv", 0, "runwater", 2);
    ps2.call("inventoryInit__Fv", {});
    task("gameSetObjectVis__Fv", 0, "gameSetObjectVis", 0);
    task("plotRouteTask__Fv", 1000, "plotroute", 0);
    task("gameMiscTaskSync__Fv", 1, "gameMiscSync", 0);
    task("textMessageProcess__Fv", 123, "textMessageProcess", 0);
    task("commProcess__Fv", 124, "commProcess", 0);
    const uint32_t name = ps2.need("levelName"), PAD = 0x1E21300, LIST = 0x1E40000 + 0x80000;
    ee.at<char>(ps2.need("coreLoadingScreenRunning")) = 1;
    word("gstart") = word("glistp") = LIST;
    ee.at<char>(name + 0x51) = ee.at<char>(name + 0xF2) = 0;
    strcpy(&ee.at<char>(name), level.c_str());
    ee.at<signed char>(name + 0x50) = -1;
    word("frameNm") = 0;
    for (const char *n : {"startNewWorld__Fv", "scriptRun__Fv", "enumerateAlivePlayers__Fv", "P_Clear__Fv"})
        ps2.call(n, {});
    word("coreLoading") = 0;
    ee.at<char>(ps2.need("coreLoadingScreenRunning")) = 0;
    word("frameNm") = 0;
    if (failed("at the start"))
        return 1;

    Fields fields;
    if (!fields.load("build/pc/layout.txt"))
        return printf("build/pc/layout.txt is missing (pc/reference/layout.py)\n"), 1;
    std::map<std::string, int> unknown;
    int creatures = 0;
    std::map<uint32_t, float> health;                           // of the creatures, by where they are on the PS2: what happened, to see that the test tests something
    int hits = 0, deaths = 0, playerHits = 0, made = 0;
    size_t before = 0;
    for (unsigned frame = 0; frame <= frames; frame++) {
        if (frame) {                            // frame 0: what the start has made
            PadBytes pad = controller(frame, random);
            Spot spot;
            bool go = false;
            if (getenv("FIGHT") && frame % 150 == 30) {
                PS2Numbers numbers;
                go = nextFight(&spot, frame / 150 + random % 7);
                if (go)
                    movePlayer(&spot);
            }
            if (go) {
                const uint32_t record = ps2.need("player"), me = ee.at<uint32_t>(record + 0x5570);
                ee.at<float>(me + 0x10) = spot.x, ee.at<float>(me + 0x14) = spot.y, ee.at<float>(me + 0x18) = spot.z;
                ee.at<short>(me + 0x38) = spot.heading;
                ee.at<float>(record + 0xAC) = spot.hp;
                ps2.call("objectUpdateInGrid__FP10GameObject", {me});
            }
            {
                PS2Numbers numbers;
                gameFrame(&pad);
            }
            memcpy(&ee.at<PadBytes>(PAD), &pad, sizeof pad);
            word("gstart") = word("glistp") = LIST;
            ps2.call("padProcessData__FP3padP18padUnprocessedDataP12padStateData", {ps2.need("pad"), PAD, ps2.need("stateData")});
            ps2.call("coreGameStep__Fii", {1, 0});
            ps2.call("animFrame__Fv", {});
            ps2.call("cdProcess__Fv", {});
            word("drawFrameNm")++;
            char when[40];
            snprintf(when, sizeof when, "in frame %u", frame);
            if (failed(when))
                return 1;
        }
        here.clear(), objects.clear(), kinds.clear();
        visitObjects([](const ObjectSeen *o) {
            std::string s = objectLine(o->type, o->name ? o->name : "-", o->pos, o->radius, o->height, o->flags, o->heading, o->seed, o->c28, o->c29);
            CreatureSeen c;
            if (seeCreature(o->object, &c))
                s += creatureLine(c);
            for (char **t = o->tags; t && *t; t++)
                s += std::string(" |") + *t;
            here.push_back(s);
            objects.push_back(o->object);
            kinds.push_back(o->type);
        });
        std::vector<std::string> there;
        const std::vector<uint32_t> places = ps2.objects();
        creatures = 0;
        for (uint32_t o : places) {
            std::string s = ps2.line(o);
            if (ee.at<int>(o + 0xC) & 0x20) {
                CreatureSeen c;
                c.hitPoints = ee.at<float>(o + 0x230), c.damageTaken = ee.at<float>(o + 0xC0), c.state = ee.at<short>(o + 0x23C), c.stateTimer = ee.at<short>(o + 0x31A), c.slots = ee.at<char>(o + 0x124);
                for (int i = 0; i < c.slots && i < 8; i++)
                    c.position[i] = ee.at<float>(o + 0x128 + 0x20 * uint32_t(i) + 0x18), c.weight[i] = ee.at<float>(o + 0x128 + 0x20 * uint32_t(i) + 8);
                s.insert(std::min(s.find(" |"), s.size()), creatureLine(c));
                creatures++;
                auto old = health.find(o);
                if (old != health.end() && c.hitPoints < old->second) {
                    (ee.at<int>(o + 0xC) & 0x40 ? playerHits : hits)++;
                    deaths += c.hitPoints <= 0 && old->second > 0;
                }
                health[o] = c.hitPoints;
            }
            there.push_back(s);
        }
        if (getenv("MISTAKE") && unsigned(atoi(getenv("MISTAKE"))) == frame && !here.empty())
            here[here.size() / 2].back() ^= 1;
        made += frame && there.size() > before ? int(there.size() - before) : 0;
        before = there.size();
        int different = 0;
        auto differ = [&](const std::string &what) {
            if (different++ < (getenv("ALL") ? 1000 : 3))
                printf("  %s frame %u: %s\n", argv[2], frame, what.c_str());
        };
        for (size_t k = 0; k < std::max(here.size(), there.size()); k++) {
            std::string x = k < here.size() ? here[k] : "nothing", y = k < there.size() ? there[k] : "nothing";
            if (x != y)
                differ("object " + std::to_string(k) + "\n    here    " + x.substr(0, 420) + "\n    the PS2 " + y.substr(0, 420));
            else if (k < places.size())             // the same at first sight: then everything in it
                if (!fields.compare(kinds[k], objects[k], ee, places[k], [&](const std::string &m) { differ("object " + std::to_string(k) + ", " + here[k].substr(0, here[k].find(" at ")) + ", " + m); }))
                    unknown[kinds[k]]++;
        }
        int size = 0;
        const unsigned char *record = playerRecord(&size);
        for (int k = 0; k + 4 <= size; k += 4) {
            uint32_t x, y = ee.at<uint32_t>(ps2.need("player") + uint32_t(k));
            memcpy(&x, record + k, 4);
            // Items (3 pages of 64, 0x48 bytes each): of a free attribute only the type -1 is set, and of the others nothing says how many of the three values are in use; the rest is
            // what happened to lie on the stack.
            if (const int in = (k - 0x148) % 0x1208 % 0x48; k >= 0x148 && k < 0x148 + 3 * 0x1208 && (k - 0x148) % 0x1208 < 0x1200 && (in == 4 || in == 0x20) && (x & 0xFFFF) == (y & 0xFFFF))
                continue;                       // the gaps behind the quantity and behind prefix and suffix
            if (const int page = (k - 0x148) / 0x1208, in = (k - 0x148) % 0x1208 % 0x48; k >= 0x148 && page < 3 && (k - 0x148) % 0x1208 < 0x1200 && in >= 0x24) {
                if ((in - 0x24) % 8 == 4 || in == 0x44)                 // 0x44: nobody uses it
                    continue;
                if ((x & 0xFFFF) == 0xFFFF && (y & 0xFFFF) == 0xFFFF)
                    continue;
            }
            if (x == y || (x && y >= 0x100000 && y < 0x2000000 && !(y & 3) && x >= 0x100000))       // two addresses
                continue;
            char t[80];
            snprintf(t, sizeof t, "player+%#x: %08x, the PS2 %08x", k, x, y);
            differ(t);
        }
        unsigned a, b;
        randomStates(&a, &b);
        if (a != word("eRandState") || b != word("syncRandState")) {
            char t[120];
            snprintf(t, sizeof t, "random numbers %08x %08x, the PS2 %08x %08x", a, b, word("eRandState"), word("syncRandState"));
            differ(t);
        }
        if (different) {
            printf("%-12s different in frame %u: %d places of %zu objects\n", argv[2], frame, different, there.size());
            return 1;
        }
    }
    if (getenv("LIST"))
        for (const std::string &s : here)
            if (s.find(" hp ") != std::string::npos)
                printf("  %s\n", s.c_str());
    for (auto &[kind, n] : unknown)
        printf("  %s is not in the list of members\n", kind.c_str());
    printf("%-12s %4u frames, %4zu objects, %3d creatures, %3d hits, %2d deaths, %2d on the player, %3d new objects, %5.1f million members: the same\n", argv[2], frames, here.size(), creatures, hits, deaths, playerHits, made, double(fields.compared()) / 1e6);
    return 0;
}
