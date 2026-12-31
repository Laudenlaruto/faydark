// Pictures of the original: it plays into a level in the interpreter (pc/ee), and everything it sends to its drawing hardware is carried out by the reference renderer (pc/graphics).
//   picture <image> <level> <frames> <file.png>       LIST=1 prints the records of the last frame, ONLY=a-b draws only some of them, WALK=1 lets the player walk
#include "../data/data.h"
#include "../data/functions.h"
#include "../graphics/ps2draw.h"
#include "../platform/disc.h"
#include "../reference/original.h"
#include "../reference/start.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IOLBF, 0);
    if (argc < 5 || !disc::open(argv[1]))
        return printf("%s\n", argc < 5 ? "picture <image> <level> <frames> <file.png>" : disc::problem.c_str()), 1;
    data::function = gameFunction;
    data::load(disc::whole("SLUS_205.65"));                     // for the names of the levels
    std::string level = argv[2];
    for (int i = 0; const char *n = levelInTable(i); i++)
        if (level.find('_') == std::string::npos && std::string(n).substr(0, level.size() + 1) == level + "_") {
            level = n;
            break;
        }
    const int frames = atoi(argv[3]);
    const char *only = getenv("ONLY");
    const int from = only ? atoi(only) : 0, to = only && strchr(only, '-') ? atoi(strchr(only, '-') + 1) : only ? from : 1 << 30;

    Original ps2("build/pc/program.elf");
    EE &ee = ps2.ee;
    ps2::Gs gs;
    ps2::Vu1 vu;
    ps2::Chain chain(gs, vu);
    chain.memory = [&](uint32_t a) { return &ee.at<uint8_t>(a); };
    vu.kick = [&](uint32_t address) {
        std::vector<uint8_t> twice(vu.data, vu.data + sizeof vu.data);      // the packet may run over the end of the VU's memory
        twice.insert(twice.end(), vu.data, vu.data + sizeof vu.data);
        gs.gif(&twice[address % 1024 * 16], 1024);
    };
    bool show = false;                                          // only the last frame is really drawn; what stays in the chip is always done
    int number = 0;
    ps2.draws = true;
    ps2.send = [&](int channel, uint32_t address, int quadwords) {
        if (quadwords)
            chain.gifData(&ee.at<uint8_t>(address), size_t(quadwords));
        else if (channel == 1)
            chain.vif1(address);
        else if (channel == 2)
            chain.gifChain(address);
    };
    // What the interrupt handler reloadDMA() does: the records of the eight lists in their order, each with its texture. The memory for textures is used from its start for every one.
    ps2.list = [&] {
        if (!show)
            return;
        // the game writes some of the VU1's memory itself, not through a list: the camera's height, constants, the light that all colours start from
        for (uint32_t q : {0x3F6u, 0x3FCu, 0x3FDu})
            memcpy(vu.data + q * 16, &ee.at<uint8_t>(0x1100C000 + q * 16), 16);
        memcpy(vu.data + 0x3FAC, &ee.at<uint8_t>(0x1100FFAC), 4);
        memcpy(vu.data + 0x3FB4, &ee.at<uint8_t>(0x1100FFB4), 8);
        const uint32_t heads = ps2.need("drawHead") + (ps2.word("writeBuffer") ^ 1) * 32;
        const uint16_t place = uint16_t(ps2.word("textureBufferStartAddress"));
        uint32_t loaded = 0;
        for (uint32_t bucket = 0; bucket < 8; bucket++)
            for (uint32_t r = ee.at<uint32_t>(ee.at<uint32_t>(heads + 4 * bucket) + 12); r; r = ee.at<uint32_t>(r + 12), number++) {
                const uint32_t tag = ee.at<uint32_t>(r), flags = ee.at<uint32_t>(r + 4), t = ee.at<uint32_t>(r + 8);
                if (number < from || number > to)
                    continue;
                const long before = gs.triangles + gs.sprites + gs.lines;
                if (t) {
                    const uint32_t kind = ee.at<uint16_t>(t + 8), table = ee.at<uint32_t>(t + 16), data = ee.at<uint32_t>(t + 20);
                    if (loaded != t) {
                        if (data) {                             // unpacked: a chain
                            ee.at<uint16_t>(data + 0x24) = place;
                            ee.at<uint16_t>(data + 0x484) = uint16_t(place + 4);
                            chain.gifChain(data);
                        } else {
                            ee.at<uint16_t>(table + 0x14) = place;
                            if (kind & 4)
                                ee.at<uint16_t>(table + 0x474) = uint16_t(place + 4);
                            else if (kind & 0x2000)
                                ee.at<uint16_t>(table + 0xB4) = uint16_t(place + 4);
                            chain.gifData(&ee.at<uint8_t>(table), ee.at<uint16_t>(t + 6));
                        }
                        loaded = t;
                    }
                    const uint64_t width = ee.at<uint32_t>(t + 12);
                    uint64_t tex0;
                    if (flags & 4) {
                        ee.at<uint64_t>(tag + 64) |= uint64_t(place) << 32;
                        tex0 = place | width << 14;
                    } else if (flags & 0x10) {
                        const uint32_t page = ((place + 31u) & ~31u) >> 5;
                        ee.at<uint16_t>(tag + 0x40) = uint16_t(page);
                        tex0 = uint64_t(page) << 5 | width << 14;
                    } else
                        tex0 = uint64_t(place + 4) | width << 14 | uint64_t(place) << 37 | 1ull << 62;
                    ee.at<uint64_t>(tag + 48) = tex0;
                }
                chain.vif1(tag);
                if (getenv("LIST"))
                    printf("%4d list %u packet %07x flags %2x texture %07x %4dx%-4d %ld drawn\n", number, bucket, tag, flags, t, t ? ee.at<uint16_t>(t) : 0, t ? ee.at<uint16_t>(t + 2) : 0,
                           gs.triangles + gs.sprites + gs.lines - before);
            }
    };
    ps2.start();
    ps2.newGame(level, 4, 1234);
    for (int frame = 0; frame <= frames && !ee.error; frame++) {
        show = frame == frames;                                 // the list of a frame is drawn when the next one begins
        ps2.call("engineFrameStart__FUib", {ps2.word("coreClearColor"), 0});
        if (show)
            break;
        uint8_t pad[8] = {0, 0, 128, 128, 128, 128, 0, 0};
        if (getenv("WALK") && frame > 30)
            pad[3] = 0;
        ps2.play(pad);
        ps2.call("animFrame__Fv", {});
        ps2.draw();
        ps2.word("drawFrameNm")++;
        if (frame % 20 == 0 || frame == frames - 1)
            printf("frame %d: %u bytes in the list, textures %s\n", frame, ps2.word("glistp") - ps2.word("gstart"), ps2.word("texturesAreLoading") ? "loading" : "ready");
    }
    if (ee.error)
        return printf("the original stopped in %s: %s at %08x\n", ps2.step.c_str(), ee.error, ee.last), 1;
    printf("%s: %d records, %ld programs run, %ld triangles, %ld sprites, %ld lines, %ld uploads\n", level.c_str(), number, chain.runs, gs.triangles, gs.sprites, gs.lines, gs.uploads);
    for (const std::string &s : chain.unknown)
        printf("chain: %s\n", s.c_str());
    for (const std::string &s : gs.unknown)
        printf("chip: %s\n", s.c_str());
    // the frame buffer: 1280 x 448 in 16 bits, twice as wide as what is shown
    std::vector<uint8_t> wide = gs.picture(0, 20, 2, 1280, 448), shown(640 * 448 * 4);
    for (size_t y = 0; y < 448; y++)
        for (size_t x = 0; x < 640; x++)
            for (size_t c = 0; c < 4; c++)
                shown[(y * 640 + x) * 4 + c] = c == 3 ? 255 : uint8_t((wide[(y * 1280 + 2 * x) * 4 + c] + wide[(y * 1280 + 2 * x + 1) * 4 + c]) / 2);
    return !ps2::png(argv[4], shown, 640, 448);
}
