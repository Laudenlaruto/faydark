// The port as a program: a window, controllers and keyboard, and the game's own main() from its first logo on.
//   champions [image of the disc]        without one it takes the last one, or asks
//   --height N       lines of the picture that is drawn (default: the window's)
//   --window WxH     size of the window; --full: the whole screen
//   --saves FOLDER   where the memory card is (default: in the user's own folder for programs)
//   --level NAME     goes into a level at once, without the menus
//   For tests: --frames N ends after N pictures, --shot FILE.png saves the last one, --also 100,200 others (FILE-100.png), --press "60 cross, 90 start, 120 up 30" presses buttons (picture, button, for how many pictures), --fast does not wait, --hidden shows no window,
//   --sound FILE writes the sound (16 bits, two channels, 48 kHz, no header)
#include "../data/data.h"
#include "../data/functions.h"
#include "../graphics/frame.h"
#include "../platform/disc.h"
#include "../platform/drawing.h"
#include "../platform/host.h"
#include "../platform/platform.h"
#include "../platform/sound.h"
#include "../playtest/playtest.h"
#include "../render/gpu.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <string>
#include <vector>

extern char *gameMemory;
extern char coreLoadingScreenRunning;
int gameMain(int argc, char **argv);

namespace {
SDL_Window *window;
std::unique_ptr<render::Gpu> gpu;
std::vector<SDL_Gamepad *> gamepads;
int lines = 0;                              // --height
long pictures = 0, lastPicture = -1;
std::string shot;
std::vector<long> also;
bool fast = false;
FILE *recording = nullptr;
struct Press { long from, to; unsigned buttons; };
std::vector<Press> presses;

// Everything the game calls runs with the PS2's arithmetic; what belongs to this machine should not.
struct Own {
    uint64_t before;
    Own()
    {
#if defined(__aarch64__)
        __asm__ volatile("mrs %0, fpcr" : "=r"(before));
        __asm__ volatile("msr fpcr, %0" : : "r"(uint64_t(0)));
#endif
    }
    ~Own()
    {
#if defined(__aarch64__)
        __asm__ volatile("msr fpcr, %0" : : "r"(before));
#endif
    }
};

enum : unsigned { L2 = 1, R2 = 2, L1 = 4, R1 = 8, TRIANGLE = 0x10, CIRCLE = 0x20, CROSS = 0x40, SQUARE = 0x80, SELECT = 0x100, L3 = 0x200, R3 = 0x400, START = 0x800, UP = 0x1000, RIGHT = 0x2000, DOWN = 0x4000, LEFT = 0x8000 };
const std::map<std::string, unsigned> names = {{"l2", L2}, {"r2", R2}, {"l1", L1}, {"r1", R1}, {"triangle", TRIANGLE}, {"circle", CIRCLE}, {"cross", CROSS}, {"square", SQUARE}, {"select", SELECT},
                                               {"l3", L3}, {"r3", R3}, {"start", START}, {"up", UP}, {"right", RIGHT}, {"down", DOWN}, {"left", LEFT},
                                               {"walkup", 1u << 16}, {"walkdown", 1u << 17}, {"walkleft", 1u << 18}, {"walkright", 1u << 19}};

void save(const std::string &shot)
{
    const std::vector<uint8_t> p = gpu->picture();
    if (!ps2::png(shot.c_str(), p, gpu->width(), gpu->height()))
        fprintf(stderr, "%s cannot be written\n", shot.c_str());
}

[[noreturn]] void leave(int code)
{
    gpu.reset();
    SDL_Quit();
    fflush(nullptr);
    _Exit(code);                            // the game never ends by itself, and its threads sleep for ever
}

void events()
{
    SDL_Event e;
    while (SDL_PollEvent(&e))
        switch (e.type) {
        case SDL_EVENT_QUIT:
            leave(0);
        case SDL_EVENT_KEY_DOWN:
            if ((e.key.key == SDLK_F11 || (e.key.key == SDLK_RETURN && e.key.mod & SDL_KMOD_ALT)) && !e.key.repeat)
                SDL_SetWindowFullscreen(window, !(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN));
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            if (SDL_Gamepad *g = SDL_OpenGamepad(e.gdevice.which))
                gamepads.push_back(g);
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            for (size_t i = 0; i < gamepads.size(); i++)
                if (SDL_GetGamepadID(gamepads[i]) == e.gdevice.which) {
                    SDL_CloseGamepad(gamepads[i]);
                    gamepads.erase(gamepads.begin() + long(i));
                    break;
                }
            break;
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            if (!lines && e.window.data2 > 0)
                gpu->resize(std::max(1, e.window.data2 * 4 / 3), e.window.data2);
            break;
        }
}

double seconds() { return double(SDL_GetTicksNS()) * 1e-9; }

void blank()
{
    Own own;
    events();
    static double next = 0;
    const double now = seconds();
    if (now > next + 0.1)
        next = now;                         // it was busy for longer: no hurry afterwards
    next += 1001.0 / 60000;
    if (recording) {
        int16_t samples[2 * 801];
        soundRender(samples, 801);
        fwrite(samples, 4, 801, recording);
    }
    if (!fast && next > now)
        SDL_DelayPrecise(Uint64((next - now) * 1e9));
}

bool pad(int player, uint8_t *data)
{
    Own own;
    if (player && size_t(player) >= gamepads.size())
        return false;
    unsigned b = 0;
    float axes[4] = {};                     // right x, y, left x, y
    float l1 = 0, r1 = 0;
    if (size_t(player) < gamepads.size()) {
        SDL_Gamepad *g = gamepads[size_t(player)];
        static const struct { SDL_GamepadButton from; unsigned to; } buttons[] = {
            {SDL_GAMEPAD_BUTTON_SOUTH, CROSS}, {SDL_GAMEPAD_BUTTON_EAST, CIRCLE}, {SDL_GAMEPAD_BUTTON_WEST, SQUARE}, {SDL_GAMEPAD_BUTTON_NORTH, TRIANGLE}, {SDL_GAMEPAD_BUTTON_BACK, SELECT},
            {SDL_GAMEPAD_BUTTON_START, START}, {SDL_GAMEPAD_BUTTON_LEFT_STICK, L3}, {SDL_GAMEPAD_BUTTON_RIGHT_STICK, R3}, {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, L1},
            {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, R1}, {SDL_GAMEPAD_BUTTON_DPAD_UP, UP}, {SDL_GAMEPAD_BUTTON_DPAD_DOWN, DOWN}, {SDL_GAMEPAD_BUTTON_DPAD_LEFT, LEFT}, {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, RIGHT}};
        for (auto &k : buttons)
            if (SDL_GetGamepadButton(g, k.from))
                b |= k.to;
        const SDL_GamepadAxis from[4] = {SDL_GAMEPAD_AXIS_RIGHTX, SDL_GAMEPAD_AXIS_RIGHTY, SDL_GAMEPAD_AXIS_LEFTX, SDL_GAMEPAD_AXIS_LEFTY};
        for (int i = 0; i < 4; i++)
            axes[i] = float(SDL_GetGamepadAxis(g, from[i])) / 32767;
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 8000)
            b |= L2;
        if (SDL_GetGamepadAxis(g, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 8000)
            b |= R2;
    }
    if (player == 0) {                      // the keyboard plays with the first player
        const bool *k = SDL_GetKeyboardState(nullptr);
        static const struct { SDL_Scancode from; unsigned to; } keys[] = {
            {SDL_SCANCODE_SPACE, CROSS}, {SDL_SCANCODE_J, CROSS}, {SDL_SCANCODE_L, CIRCLE}, {SDL_SCANCODE_ESCAPE, CIRCLE}, {SDL_SCANCODE_K, SQUARE}, {SDL_SCANCODE_I, TRIANGLE}, {SDL_SCANCODE_TAB, SELECT},
            {SDL_SCANCODE_RETURN, START}, {SDL_SCANCODE_Q, L1}, {SDL_SCANCODE_E, R1}, {SDL_SCANCODE_1, L2}, {SDL_SCANCODE_3, R2}, {SDL_SCANCODE_Z, L3}, {SDL_SCANCODE_C, R3},
            {SDL_SCANCODE_UP, UP}, {SDL_SCANCODE_DOWN, DOWN}, {SDL_SCANCODE_LEFT, LEFT}, {SDL_SCANCODE_RIGHT, RIGHT}};
        for (auto &key : keys)
            if (k[key.from] && !(key.from == SDL_SCANCODE_RETURN && SDL_GetModState() & SDL_KMOD_ALT))
                b |= key.to;
        for (const Press &p : presses)
            if (pictures >= p.from && pictures < p.to)
                b |= p.buttons;
        const float x = float(k[SDL_SCANCODE_D] || b >> 19 & 1) - float(k[SDL_SCANCODE_A] || b >> 18 & 1), y = float(k[SDL_SCANCODE_S] || b >> 17 & 1) - float(k[SDL_SCANCODE_W] || b >> 16 & 1);
        const float both = x != 0 && y != 0 ? 0.7071f : 1;
        if (x != 0 || y != 0)
            axes[2] = x * both, axes[3] = y * both;
        const float cx = float(k[SDL_SCANCODE_H]) - float(k[SDL_SCANCODE_F]), cy = float(k[SDL_SCANCODE_G]) - float(k[SDL_SCANCODE_T]);
        if (cx != 0 || cy != 0)
            axes[0] = cx, axes[1] = cy;
    }
    l1 = b & L1 ? 1 : 0, r1 = b & R1 ? 1 : 0;
    memset(data, 0, 32);
    data[1] = 0x79;
    data[2] = uint8_t(~(b >> 8)), data[3] = uint8_t(~b);
    for (int i = 0; i < 4; i++)
        data[4 + i] = uint8_t(std::clamp(axes[i] * 127.5f + 127.5f, 0.0f, 255.0f) + 0.5f);
    data[16] = uint8_t(l1 * 255), data[17] = uint8_t(r1 * 255);
    return true;
}

void rumble(int player, int small, int big)
{
    Own own;
    if (size_t(player) < gamepads.size())
        SDL_RumbleGamepad(gamepads[size_t(player)], Uint16(big * 257), small ? 0x8000 : 0, 500);
}

void show(int fresh, int red, int green, int blue, bool black)
{
    Own own;
    gpu->finish();
    render::Look look;
    look.red = black ? 0 : float(red) / 128, look.green = black ? 0 : float(green) / 128, look.blue = black ? 0 : float(blue) / 128;
    look.fresh = float(fresh) / 128;
    gpu->present(look);
    if (getenv("CLOCK") && pictures % 60 == 0) {
        static double last = 0;
        const double t = seconds();
        printf("picture %ld: %.1f a second, %ld triangles, %ld draws\n", pictures, last ? 60 / (t - last) : 0, gpu->counts.triangles, gpu->counts.draws);
        last = t;
    }
    pictures++;
    if (std::find(also.begin(), also.end(), pictures) != also.end())
        save(shot.substr(0, shot.rfind('.')) + "-" + std::to_string(pictures) + ".png");
    if (pictures == lastPicture) {
        if (!shot.empty())
            save(shot);
        leave(0);
    }
}

// SDL asks for sound from a thread of its own
void SDLCALL sound(void *, SDL_AudioStream *to, int more, int)
{
    int16_t samples[2 * 512];
    for (int frames = more / 4; frames > 0; frames -= 512) {
        const int n = std::min(frames, 512);
        soundRender(samples, n);
        SDL_PutAudioStreamData(to, samples, n * 4);
    }
}

std::string settings() { char *p = SDL_GetPrefPath("", "Champions of Norrath"); std::string s = p ? p : "./"; SDL_free(p); return s; }

std::string chosen;
bool asked = false;
void picked(void *, const char *const *files, int)
{
    if (files && files[0])
        chosen = files[0];
    asked = true;
}

void parsePresses(const char *text)
{
    for (const char *p = text; *p;) {
        long from = 0, length = 4;
        char name[32] = "";
        int used = 0;
        if (sscanf(p, " %ld %31[a-z0-9]%n", &from, name, &used) < 2)
            break;
        p += used;
        if (sscanf(p, " %ld%n", &length, &used) == 1)
            p += used;
        auto n = names.find(name);
        if (n == names.end())
            fprintf(stderr, "no button \"%s\"\n", name);
        else
            presses.push_back({from, from + length, n->second});
        while (*p == ',' || *p == ' ')
            p++;
    }
}
}  // namespace

int main(int argc, char **argv)
{
    setvbuf(stdout, nullptr, _IOLBF, 0);
    std::string image, level, saves, record;
    int w = 1440, h = 1080;
    bool full = false, hidden = false;
    std::vector<char *> rest = {argv[0]};
    for (int i = 1; i < argc; i++) {
        const std::string a = argv[i];
        const char *next = i + 1 < argc ? argv[i + 1] : "";
        if (a == "--height") lines = atoi(next), i++;
        else if (a == "--window") sscanf(next, "%dx%d", &w, &h), i++;
        else if (a == "--full") full = true;
        else if (a == "--level") level = next, i++;
        else if (a == "--frames") lastPicture = atol(next), i++;
        else if (a == "--shot") shot = next, i++;
        else if (a == "--also") {
            for (const char *p = next; *p; p += *p == ',') {
                char *end;
                also.push_back(strtol(p, &end, 10));
                if (end == p)
                    break;
                p = end;
            }
            i++;
        }
        else if (a == "--press") parsePresses(next), i++;
        else if (a == "--fast") fast = true;
        else if (a == "--hidden") hidden = true;
        else if (a == "--saves") saves = next, i++;
        else if (a == "--sound") record = next, i++;
        else if (a[0] == '-') rest.push_back(argv[i]);      // the game knows some of its own
        else image = a;
    }
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO))
        return fprintf(stderr, "SDL: %s\n", SDL_GetError()), 1;
    window = SDL_CreateWindow("Champions of Norrath", w, h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | (full ? SDL_WINDOW_FULLSCREEN : 0) | (hidden ? SDL_WINDOW_HIDDEN : 0));
    if (!window)
        return fprintf(stderr, "no window: %s\n", SDL_GetError()), 1;

    const std::string folder = settings(), remembered = folder + "disc.txt";
    if (image.empty()) {
        std::ifstream in(remembered);
        std::getline(in, image);
    }
    while (image.empty() || !disc::open(image.c_str())) {
        if (!image.empty())
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Champions of Norrath", disc::problem.c_str(), window);
        static const SDL_DialogFileFilter kinds[] = {{"Image of the disc", "iso;bin;img"}, {"All files", "*"}};
        asked = false, chosen.clear();
        SDL_ShowOpenFileDialog(picked, nullptr, window, kinds, 2, nullptr, false);
        while (!asked) {
            SDL_Event e;
            while (SDL_PollEvent(&e))
                if (e.type == SDL_EVENT_QUIT)
                    return 0;
            SDL_Delay(10);
        }
        if (chosen.empty())
            return 0;
        image = chosen;
    }
    data::function = gameFunction;
    if (!data::load(disc::whole("SLUS_205.65"))) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Champions of Norrath", ("This is not the American disc of the game (SLUS-20565): " + data::problems[0]).c_str(), window);
        return 1;
    }
    std::ofstream(remembered) << image << "\n";

    int pw = 0, ph = 0;
    SDL_GetWindowSizeInPixels(window, &pw, &ph);
    const int height = lines ? lines : std::max(ph, 1);
    std::string problem;
    gpu = render::Gpu::open(window, height * 4 / 3, height, &problem);
    if (!gpu)
        return fprintf(stderr, "%s\n", problem.c_str()), 1;
    gpu->memory = [](uint32_t a) { return a ? (uint8_t *)gameMemory + a : nullptr; };

    static const std::string cards = saves.empty() ? folder + "memory card" : saves;
    SDL_CreateDirectory(cards.c_str());
    host.on = true;
    host.blank = blank, host.pad = pad, host.rumble = rumble, host.show = show, host.seconds = seconds, host.saves = cards.c_str();
    drawingSent = [](int channel, const void *data, int quadwords) { gpu->sent(channel, uint32_t((const char *)data - gameMemory), quadwords); };
    drawingLists = [] {
        Own own;
        static std::vector<ps2::Record> records;
        records.clear();
        RecordSeen r;
        for (int i = 0; seeRecord(i, &r); i++)
            records.push_back({r.tag, r.flags, r.texture, r.list});
        DrawState s;
        seeDrawing(&s);
        gpu->resident = coreLoadingScreenRunning;
        gpu->draw(records, (const uint8_t *)devicePlace(0x1100C000), s.texturePlace);
    };
    drawingShown = show;
    (void)level;
    if (!record.empty())
        recording = fopen(record.c_str(), "wb");        // pictures and sound in step, for tests
    else if (!hidden) {
        const SDL_AudioSpec spec = {SDL_AUDIO_S16, 2, 48000};
        SDL_AudioStream *s = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, sound, nullptr);
        if (s)
            SDL_ResumeAudioStreamDevice(s);
        else
            fprintf(stderr, "no sound: %s\n", SDL_GetError());
    }
    PS2Numbers numbers;
    gameMain(int(rest.size()), rest.data());
    leave(0);
}
