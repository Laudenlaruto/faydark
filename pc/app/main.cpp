// The port as a program: a window, controllers and keyboard, and the game's own main() from its first logo on.
//   champions [image of the disc]        without one it takes the last one, or asks
//   --height N       lines of the picture that is drawn (default: the window's)
//   --rate 120       pictures a second (default: the display's; 60 is the original's). The game runs at 60 all the same, the others are drawn in between
//   --shape 16:9     shape of the picture (default: the window's, from 4:3 to 21:9; 4:3 is the original's)
//   --window WxH     size of the window; --full: the whole screen
//   --saves FOLDER   where the memory card is (default: in the user's own folder for programs)
//   --level NAME     goes into a level at once, without the menus
//   --players N, --race N    with --level: how many play, and as what (0 to 9)
//   For tests: --random N has somebody press everything (N: another one each time);
//   --time 0.5 shows what stands halfway between two pictures of the game;
//   --tour N goes through all levels of the story with the same players, N pictures each, from fight to fight, and nobody dies;
//   --beside "60 Savepoint" puts the player beside the first object of that kind at picture 60; --frames N ends after N pictures, --shot FILE.png saves the last one, --also 100,200 others (FILE-100.png), --press "60 cross, 90 start, 120 up 30" presses buttons (picture, button, for how many pictures), --fast does not wait, --hidden shows no window,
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
#include "../reference/start.h"
#include "../render/gpu.h"
#include "settings.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <sys/stat.h>
#include <unistd.h>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

extern char *gameMemory;
extern char coreLoadingScreenRunning;
int gameMain(int argc, char **argv);
struct ActLevel { char *name; int size; };
extern ActLevel *allActs[];
extern int actLevelCount[], actCount, cheatInvulnerability;
extern char levelName[], packetBuffer[];
void newLevel(char *name);
void memDumpHeap();
void scriptSetGameState(char *name, int value);
extern char hudNoDraw;
extern char interfaceOn, texturesAreLoading, texturesAreDecompressing;
extern volatile int decodeQHead, decodeQTail;
extern int frameNm, gameDifficulty;
extern float worldDifficulty;
extern int gamePause;
extern unsigned short *playerSelectExitMessage;
int memBiggestFreeBlock(), memTotalAllocations();

namespace {
SDL_Window *window;
std::unique_ptr<render::Gpu> gpu;
std::vector<SDL_Gamepad *> gamepads;
int lines = 0;                              // --height
int rate = 0;                               // --rate: pictures a second, 0: as many as the display shows
float timeOf = 1;                           // --time
float shape = 0;                            // --shape: width by height; 0: the window's
long pictures = 0, lastPicture = -1;
std::string shot;
std::vector<long> also;
bool fast = false;
FILE *recording = nullptr;
struct Press { long from, to; unsigned buttons; };
long tour = 0;                              // --tour
long besidePicture = -1;                    // --beside
char beside[64];
unsigned short textNone[1];
bool randomPaused = false;
unsigned randomSeed = 0;                    // --random: somebody who tries everything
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

// The pictures in between are shown by a thread of their own, each at its time, while the game is at the next one already.
struct Later {
    std::mutex mutex;                       // whoever draws or shows
    std::condition_variable woken;
    int each = 0, next = 1;                 // the next of so many; behind the last one: nothing to do
    double from = 0;
    render::Look look;
} later;
std::unique_lock<std::mutex> drawing()     // nobody else draws, and the last picture's others are through
{
    std::unique_lock<std::mutex> turn(later.mutex);
    later.woken.wait(turn, [] { return later.next > later.each; });
    return turn;
}

void save(const std::string &shot)
{
    const auto turn = drawing();
    const std::vector<uint8_t> p = gpu->screen(gpu->width(), gpu->height());
    if (!ps2::png(shot.c_str(), p, gpu->width(), gpu->height()))
        fprintf(stderr, "%s cannot be written\n", shot.c_str());
}

[[noreturn]] void leave(int code)
{
    drawing().release();                    // for good
    gpu.reset();
    SDL_Quit();
    fflush(nullptr);
    _Exit(code);                            // the game never ends by itself, and its threads sleep for ever
}

int pictureLines(int h) { const int n = lines ? lines : chosenSettings.lines; return std::max(1, n > 1 ? n : n ? 2 * h : h); }
// As wide as the window, but not narrower than the original, and not wider than the game can draw
int pictureWidth(int w, int h, int height)
{
    const float s = shape > 0 ? shape : !chosenSettings.wide ? 4.0f / 3 : std::clamp(float(w) / float(std::max(h, 1)), 4.0f / 3, 2.4f);
    host_wide = s * 3 / 4;
    return std::max(1, int(std::lround(s * float(height))));
}
void pictureSize(int w, int h)
{
    const int height = pictureLines(h), width = pictureWidth(w, h, height);
    const auto turn = drawing();
    if (width != gpu->width() || height != gpu->height())
        gpu->resize(width, height);
}

// What may help when something does not work: log.txt beside the settings
FILE *noted = nullptr;
template <class... T> void note(const char *format, T... what)
{
    if (!noted)
        return;
    fprintf(noted, "%8.2f  ", double(SDL_GetTicksNS()) * 1e-9);
    fprintf(noted, format, what...);
    fputc('\n', noted), fflush(noted);
}

std::string chosen;
bool asked = false;
void picked(void *, const char *const *files, int)
{
    if (files && files[0])
        chosen = files[0];
    asked = true;
}

MenuInput mouse;                            // since the last turn
bool menuKey = false;                       // F1 was pressed

void events()
{
    SDL_Event e;
    while (SDL_PollEvent(&e))
        switch (e.type) {
        case SDL_EVENT_QUIT:
            leave(0);
        case SDL_EVENT_KEY_DOWN:
            if (!e.key.repeat) {
                const bool command = e.key.mod & SDL_KMOD_GUI;          // the Mac's own ways, beside those of other machines
                if (e.key.key == SDLK_F1 || (command && e.key.key == SDLK_COMMA))
                    menuKey = true;
                if (e.key.key == SDLK_F11 || (e.key.key == SDLK_RETURN && e.key.mod & (SDL_KMOD_ALT | SDL_KMOD_GUI)) || (command && e.key.key == SDLK_F))
                    chosenSettings.screen = !(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN), settingsSave();
            }
            break;
        case SDL_EVENT_MOUSE_MOTION: {
            const float d = SDL_GetWindowPixelDensity(window);
            mouse.x = e.motion.x * d, mouse.y = e.motion.y * d;
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            const float d = SDL_GetWindowPixelDensity(window);
            if (e.button.button == SDL_BUTTON_LEFT)
                mouse.x = e.button.x * d, mouse.y = e.button.y * d, mouse.click = true;
            break;
        }
        case SDL_EVENT_DROP_FILE:               // an image of the disc, drawn onto the window
            if (e.drop.data)
                chosen = e.drop.data, asked = true;
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            if (SDL_Gamepad *g = SDL_OpenGamepad(e.gdevice.which))
                gamepads.push_back(g), note("controller %zu: %s", gamepads.size(), SDL_GetGamepadName(g));
            else
                note("a controller that cannot be opened: %s", SDL_GetError());
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            if (static int first = 3; first > 0)
                first--, note("controller button %s", SDL_GetGamepadStringForButton(SDL_GamepadButton(e.gbutton.button)));
            break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED: note("%s", "the window is in front"); break;
        case SDL_EVENT_WINDOW_FOCUS_LOST: note("%s", "the window is behind"); break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            for (size_t i = 0; i < gamepads.size(); i++)
                if (SDL_GetGamepadID(gamepads[i]) == e.gdevice.which) {
                    note("controller %zu is gone", i + 1);
                    SDL_CloseGamepad(gamepads[i]);
                    gamepads.erase(gamepads.begin() + long(i));
                    break;
                }
            break;
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            if (e.window.data1 > 0 && e.window.data2 > 0)
                pictureSize(e.window.data1, e.window.data2);
            break;
        }
}

double seconds() { return double(SDL_GetTicksNS()) * 1e-9; }
const double PERIOD = 1001.0 / 60000;       // of the game's pictures
double tick = 0;                            // when the last one was due

void showLater()
{
    for (;;) {
        double at;
        {
            std::unique_lock<std::mutex> turn(later.mutex);
            later.woken.wait(turn, [] { return later.next <= later.each; });
            at = later.from + (later.next - 1) * PERIOD / later.each;
        }
        if (const double now = seconds(); at > now)
            SDL_DelayPrecise(Uint64((at - now) * 1e9));
        std::lock_guard<std::mutex> turn(later.mutex);
        gpu->again(float(later.next) / float(later.each));
        gpu->present(later.look);
        if (++later.next > later.each)
            later.woken.notify_all();
    }
}

// How many pictures are shown for each of the game's
int picturesEach()
{
    float most = float(rate ? rate : chosenSettings.rate);
    if (most < 1 && window) {
        const SDL_DisplayMode *m = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window));
        most = m ? m->refresh_rate : 60;
    }
    return std::clamp(int(most / 59), 1, 4);
}

SDL_AudioStream *speaker = nullptr;
std::string ownFolder;                      // of the program: the player's own textures in "textures"

// ---------------------------------------------------------------- the program's own menu
bool hidden = false;                        // --hidden
unsigned blocked[4];                        // held since the menu was closed
unsigned buttonsOf(int player, float *axes);
MenuAbout about;
std::string cards;                          // the folder that stands for the memory card

void screenSize(int &w, int &h)
{
    w = gpu->width(), h = gpu->height();
    if (!hidden)
        SDL_GetWindowSizeInPixels(window, &w, &h);
}

// Once a picture: what the menu is told, and what it shows
MenuWish menuTurn()
{
    static unsigned held = 0;
    static double again = 0;                // when a direction that is held counts once more
    static bool was = false;
    unsigned b = 0;
    for (int p = 0; p < 4; p++) {
        float axes[4] = {};
        if (p && size_t(p) >= gamepads.size())
            break;
        b |= buttonsOf(p, axes);
        b |= (axes[3] < -0.6f ? UP : 0) | (axes[3] > 0.6f ? DOWN : 0) | (axes[2] < -0.6f ? LEFT : 0) | (axes[2] > 0.6f ? RIGHT : 0);
    }
    const unsigned arrows = UP | DOWN | LEFT | RIGHT;
    unsigned fresh = b & ~held;
    if (fresh & arrows)
        again = seconds() + 0.4;
    else if (b & arrows && seconds() > again)
        fresh |= b & arrows, again = seconds() + 0.1;
    const bool both = (b & (L3 | R3)) == (L3 | R3) && b != held && fresh & (L3 | R3);
    held = b;
    const bool toggle = std::exchange(menuKey, false) || both;
    MenuInput in = std::exchange(mouse, MenuInput());
    MenuWish wish = MenuWish::NOTHING;
    if (toggle && host.on) {
        if (menuIsOpen())
            menuClose(), wish = MenuWish::CLOSED;
        else
            menuOpen(false);
    } else if (menuIsOpen()) {
        in.up = fresh & UP, in.down = fresh & DOWN, in.left = fresh & LEFT, in.right = fresh & RIGHT, in.choose = fresh & (CROSS | START), in.back = fresh & CIRCLE, in.previous = fresh & L1, in.next = fresh & R1;
        wish = menuInput(in, about);
    }
    if (menuIsOpen()) {
        int w = 0, h = 0;
        bool another = false;
        screenSize(w, h);
        const SDL_DisplayMode *m = hidden ? nullptr : SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window));
        about.rate = m ? int(std::lround(m->refresh_rate)) : 0;
        const std::vector<uint8_t> &p = menuPicture(w, h, about, another);
        if (another || !was) {
            const auto turn = drawing();
            gpu->overlay(p, w, h);
        }
    } else if (was) {
        for (unsigned &x : blocked)
            x = ~0u;
        const auto turn = drawing();
        gpu->overlay({}, 0, 0);
    }
    if (was != menuIsOpen() && !hidden)
        menuIsOpen() ? SDL_ShowCursor() : SDL_HideCursor();
    was = menuIsOpen();
    return wish;
}

// Looks at an image of a disc and says what it is
void lookAt(const std::string &image)
{
    about.disc = image.substr(image.find_last_of("/\\") + 1), about.good = false;
    if (image.empty())
        about.says = "Choose the image of your own disc (.iso), or draw the file onto this window. The American version is needed.";
    else if (!disc::open(image.c_str()))
        about.says = disc::problem.rfind("cannot open", 0) == 0 ? "This file cannot be opened. Has it been moved?" : "This is not an image of the game's disc.";
    else if (disc::whole("SLUS_205.65").empty())
        about.says = "This is another version of the game. Only the American one (SLUS-20565) can be played.";
    else
        about.says = "The American version. Ready to play.", about.good = true;
}
void lookAround()                           // the saved games and the controllers
{
    int games = 0;
    time_t last = 0;
    std::error_code bad;
    for (const auto &f : std::filesystem::recursive_directory_iterator(cards, bad))
        if (f.path().filename().string().find("_slot") != std::string::npos) {
            struct stat s = {};
            games++;
            if (!stat(f.path().string().c_str(), &s))
                last = std::max(last, s.st_mtime);
        }
    char when[80] = "";
    if (last)
        strftime(when, sizeof when, games == 1 ? ", from %d.%m.%Y, %H:%M" : ", the last from %d.%m.%Y, %H:%M", localtime(&last));
    about.saves = games ? std::to_string(games) + (games == 1 ? " saved game" : " saved games") + when : "None yet";
    about.controllers.clear();
    for (SDL_Gamepad *g : gamepads)
        about.controllers += (about.controllers.empty() ? "" : ", ") + std::string(SDL_GetGamepadName(g) ? SDL_GetGamepadName(g) : "Controller");
    if (gamepads.empty())
        about.controllers = "None. Keyboard: WASD to walk, Space, K, I and L for the buttons";
}

void nextPicture()                          // of the screen before the game, for tests
{
    pictures++;
    if (std::find(also.begin(), also.end(), pictures) != also.end())
        save(shot.substr(0, shot.rfind('.')) + "-" + std::to_string(pictures) + ".png");
    if (pictures == lastPicture) {
        if (!shot.empty())
            save(shot);
        leave(0);
    }
}

void applySettings();
// The screen before the game; returns when it is to begin, with the image to play
void startScreen(std::string &image)
{
    menuOpen(true, about.good ? 0 : 1);
    double looked = -10;
    for (;;) {
        events();
        applySettings();
        if (seconds() > looked + 1)
            lookAround(), looked = seconds();
        const MenuWish wish = menuTurn();
        gpu->finish();
        gpu->present({});
        nextPicture();
        SDL_Delay(hidden ? 1 : 5);
        if (asked) {
            asked = false;
            if (!chosen.empty())
                lookAt(image = chosen), menuOpen(true, about.good ? 0 : 1);
        }
        switch (wish) {
        case MenuWish::PLAY: menuClose(), menuTurn(); return;
        case MenuWish::DISC: {
            static const SDL_DialogFileFilter kinds[] = {{"Image of the disc", "iso;bin;img"}, {"All files", "*"}};
            chosen.clear();
            SDL_ShowOpenFileDialog(picked, nullptr, window, kinds, 2, nullptr, false);
            break;
        }
        case MenuWish::FOLDER: {
            std::string url = "file://";
            for (char c : cards)
                url += c == ' ' ? std::string("%20") : std::string(1, c);
            SDL_OpenURL(url.c_str());
            break;
        }
        case MenuWish::QUIT: leave(0);
        default: break;
        }
    }
}

void applySettings()
{
    if (!settingsChanged())
        return;
    const Settings &s = chosenSettings;
    host_camera = float(s.camera) / 100;
    if (speaker)
        SDL_SetAudioStreamGain(speaker, float(s.volume) / 100);
    const bool full = SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN;
    if (full != (s.screen == 1))
        SDL_SetWindowFullscreen(window, s.screen == 1);
    {
        const auto turn = drawing();
        render::Gpu::Choice c = {s.smooth != 0, s.shadows != 0, s.textures ? ownFolder + "textures" : "", getenv("WRITE_TEXTURES") ? getenv("WRITE_TEXTURES") : ""};
        const bool again = c.fineShadows != gpu->choice.fineShadows, others = c.textures != gpu->choice.textures;
        gpu->choice = c;
        if (again)
            gpu->refresh();
        if (others)
            gpu->forget();
    }
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(window, &w, &h);
    if (w > 0 && h > 0)
        pictureSize(w, h);
}
void blank()
{
    Own own;
    events();
    applySettings();
    menuTurn();
    static double next = 0;
    const double now = seconds();
    if (now > next + 0.1)
        next = now;                         // it was busy for longer: no hurry afterwards
    next += PERIOD;
    tick = std::max(next, now);
    hostPicture(), host.due = tick + PERIOD;
    if (recording) {
        int16_t samples[2 * 801];
        soundRender(samples, 801);
        fwrite(samples, 4, 801, recording);
    }
    if (!fast && next > now)
        SDL_DelayPrecise(Uint64((next - now) * 1e9));
}

// The first entrance of a level, where there are some: "khathuun_katone"
std::string entrance(const std::string &level)
{
    for (int i = 0; const char *n = levelInTable(i); i++)
        if (level.find('_') == std::string::npos && std::string(n).substr(0, level.size() + 1) == level + "_")
            return n;
    return level;
}

// Walks about, hits, casts, opens and leaves every menu
void anything(int player, unsigned &b, float *axes)
{
    auto number = [&](long turn, unsigned kind) {
        uint32_t x = uint32_t(turn) * 2654435761u ^ randomSeed * 40503u ^ uint32_t(player + 1) * 977u ^ kind * 69069u;
        x ^= x >> 16, x *= 0x45D9F3Bu, x ^= x >> 15;
        return x * 0x45D9F3Bu >> 8;
    };
    if (randomPaused) {                             // out of every menu
        b |= pictures % 14 < 7 ? CIRCLE : 0;
        return;
    }
    const long walk = pictures / 50, press = pictures / 14;
    const unsigned w = number(walk, 1), p = number(press, 2);
    if (w % 4) {
        const float way = float(number(walk, 3) % 628) / 100;
        axes[2] = SDL_cosf(way), axes[3] = SDL_sinf(way);
    }
    if (number(pictures / 200, 4) % 8 == 0)
        axes[1] = number(pictures / 200, 5) % 2 ? 1.0f : -1.0f;
    static const unsigned usual[] = {CROSS, CROSS, CROSS, CROSS, SQUARE, SQUARE, TRIANGLE, TRIANGLE, CIRCLE, CIRCLE, L1, R1, L2, R2}, seldom[] = {START, SELECT, UP, DOWN, LEFT, RIGHT, UP, DOWN, LEFT, RIGHT, L3, R3, CIRCLE, CROSS};
    if (pictures % 14 < 7)
        b |= p % 5 == 0 ? seldom[p / 5 % std::size(seldom)] : p % 5 < 4 ? usual[p / 5 % std::size(usual)] : 0;
    if (number(pictures / 90, 6) % 3 == 0)
        b |= number(pictures / 90, 7) % 2 ? L1 : R1;        // held down: another set of buttons
}


// What is held down by controller, keyboard and tests; axes: right x, y, left x, y
unsigned buttonsOf(int player, float *axes)
{
    unsigned b = 0;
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
            if (k[key.from] && !(SDL_GetModState() & SDL_KMOD_GUI) && !(key.from == SDL_SCANCODE_RETURN && SDL_GetModState() & SDL_KMOD_ALT))         // shortcuts are not for the game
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
    static const long randomFrom = getenv("RANDOM_FROM") ? atol(getenv("RANDOM_FROM")) : 0;       // first the buttons of --press, to load a game
    if (randomSeed && pictures >= randomFrom)
        anything(player, b, axes);
    return b;
}

bool pad(int player, uint8_t *data)
{
    Own own;
    if (player && size_t(player) >= gamepads.size() && !(randomSeed && player < host_players))
        return false;
    float axes[4] = {}, l1 = 0, r1 = 0;
    unsigned b = buttonsOf(player, axes);
    blocked[player & 3] &= b;               // what was still held when the menu closed was not meant for the game
    b &= ~blocked[player & 3];
    if (menuIsOpen())
        b = 0, axes[0] = axes[1] = axes[2] = axes[3] = 0;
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
    if (chosenSettings.rumble && size_t(player) < gamepads.size())
        SDL_RumbleGamepad(gamepads[size_t(player)], Uint16(big * 257), small ? 0x8000 : 0, 500);
}

void show(int fresh, int red, int green, int blue, bool black)
{
    Own own;
    render::Look look;
    look.red = black ? 0 : float(red) / 128, look.green = black ? 0 : float(green) / 128, look.blue = black ? 0 : float(blue) / 128;
    look.fresh = float(fresh) / 128;
    // The game makes 60 pictures a second and counts on it; a faster display gets others in between, drawn from the last two.
    const int each = fast || recording ? 1 : picturesEach();
    gpu->between = each > 1 || timeOf < 1;
    if (!chosenSettings.blur)
        look.fresh = 1;
    look.fresh = 1 - std::pow(1 - std::clamp(look.fresh, 0.0f, 1.0f), 1.0f / float(each));
    auto turn = drawing();
    gpu->finish(each > 1 ? 1.0f / float(each) : timeOf);
    gpu->present(look);
    if (each > 1) {
        later.each = each, later.next = 2, later.look = look, later.from = tick;
        later.woken.notify_all();
    }
    turn.unlock();
    if (getenv("ABSENT")) {
        static long since = 0, most = 0, why[4];
        if (gpu->counts.absent || texturesAreLoading || texturesAreDecompressing || decodeQHead != decodeQTail)     // the game leaves out what has no texture yet
            since = since ? since : pictures, most = std::max(most, gpu->counts.absent), why[0] += gpu->counts.absent > 0, why[1] += texturesAreLoading, why[2] += texturesAreDecompressing, why[3] += decodeQHead != decodeQTail;
        else if (since)
            printf("absent: from picture %ld for %ld: %ld left out, %ld loading, %ld unpacking, %ld waiting\n", since, pictures - since, why[0], why[1], why[2], why[3]), since = most = 0, memset(why, 0, sizeof why);
    }
    if (getenv("CLOCK") && pictures % 60 == 0) {
        static double last = 0;
        const double t = seconds();
        static int stepsBefore = 0;
        printf("steps of the game: %.1f a second, difficulty %.2f / %d; ", last ? (frameNm - stepsBefore) / (t - last) : 0, double(worldDifficulty), gameDifficulty), stepsBefore = frameNm;
        printf("picture %ld: %.1f a second, %ld triangles, %ld draws, %.0f %% followed\n", pictures, last ? 60 / (t - last) : 0, gpu->counts.triangles, gpu->counts.draws, gpu->counts.followed * 100);
        last = t;
    }
    pictures++;
    if (std::find(also.begin(), also.end(), pictures) != also.end())
        save(shot.substr(0, shot.rfind('.')) + "-" + std::to_string(pictures) + ".png");
    if (const char *o = getenv("OBJECTS"); o && pictures == atol(o)) {          // what there is now, by kind
        static std::map<std::string, int> kinds;
        kinds.clear();
        visitObjects([](const ObjectSeen *o) { kinds[o->type]++; });
        for (auto &k : kinds)
            printf("%d %s, ", k.second, k.first.c_str());
        printf("\n");
    }
    if (tour && pictures > 200 && !levelName[0] && !coreLoadingScreenRunning) {
        static long since = 200;
        static int act = 0, number = -1;
        static unsigned fight = 0;
        cheatInvulnerability = 1;
        if ((pictures - since) % 90 == 60) {
            Spot s;
            if (nextFight(&s, fight++))
                movePlayer(&s);
        }
        randomPaused = pictures - since >= tour;              // the doors of the game open only without menus
        if (pictures - since >= tour + 60 && !interfaceOn && !gamePause) {
            since = pictures;
            randomPaused = false;
            static const char *from = getenv("TOUR_FROM");          // starts there
            do {
                if (++number >= actLevelCount[act])
                    number = 0, act++;
            } while (act < actCount && (from ? strcmp(allActs[act][number].name, from) != 0 : !strcmp(allActs[act][number].name, "gameComplete")));
            from = nullptr;
            printf("tour: %ld pictures, %d bytes used, largest free piece %d\n", pictures, memTotalAllocations(), memBiggestFreeBlock());
            if (getenv("HEAP"))
                memDumpHeap();
            if (act >= actCount)
                lastPicture = pictures;
            else
                printf("tour: act %d, %s\n", act + 1, allActs[act][number].name), newLevel(entrance(allActs[act][number].name).data());
            fflush(stdout);
        }
    }
    if (const char *e = getenv("ENDING"); e && pictures == atol(e)) {             // as when the last enemy has fallen (main/innoruukrun.cpp)
        scriptSetGameState((char *)"whichAct", -2);
        newLevel((char *)"actintro");
    }
    if (pictures == besidePicture) {
        static Spot spot;
        static bool found;
        found = false;
        visitObjects([](const ObjectSeen *o) {
            if (!found && strstr(o->type, beside))
                spot = {o->pos[0] + 40, o->pos[1], o->pos[2], 100, short(0x8000)}, found = true;
        });
        printf(found ? "beside %s at %.0f %.0f\n" : "no %s here\n", beside, double(spot.x), double(spot.y));
        if (found)
            movePlayer(&spot);
    }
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
    bool full = false, startFirst = false;
    std::vector<char *> rest = {argv[0]};
    for (int i = 1; i < argc; i++) {
        const std::string a = argv[i];
        const char *next = i + 1 < argc ? argv[i + 1] : "";
        if (a == "--height") lines = atoi(next), i++;
        else if (a == "--rate") rate = atoi(next), i++;
        else if (a == "--time") timeOf = float(atof(next)), i++;
        else if (a == "--shape") {
            float w = 4, h = 3;
            sscanf(next, "%f:%f", &w, &h);
            shape = std::clamp(w / std::max(h, 1.0f), 4.0f / 3, 2.4f), i++;
        }
        else if (a == "--window") sscanf(next, "%dx%d", &w, &h), i++;
        else if (a == "--full") full = true;
        else if (a == "--start") startFirst = true;
        else if (a == "--level") level = next, i++;
        else if (a == "--players") host_players = std::clamp(atoi(next), 1, 4), i++;
        else if (a == "--race") host_race = atoi(next), i++;
        else if (a == "--beside") sscanf(next, "%ld %63s", &besidePicture, beside), i++;
        else if (a == "--tour") tour = atol(next), i++;
        else if (a == "--random") randomSeed = unsigned(atoi(next)), i++;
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
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");          // whether the window is in front is not always known rightly
    if (!SDL_Init(SDL_INIT_VIDEO | (hidden ? 0 : SDL_INIT_GAMEPAD) | SDL_INIT_AUDIO))
        return fprintf(stderr, "SDL: %s\n", SDL_GetError()), 1;
    window = SDL_CreateWindow("Champions of Norrath", w, h, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | (full ? SDL_WINDOW_FULLSCREEN : 0) | (hidden ? SDL_WINDOW_HIDDEN : 0));
    if (!window)
        return fprintf(stderr, "no window: %s\n", SDL_GetError()), 1;

    const std::string folder = settings(), remembered = folder + "disc.txt";
    ownFolder = !saves.empty() ? saves + "/" : folder;       // who names a folder gets choices of its own, too
    settingsLoad(ownFolder + "settings.txt");
    noted = fopen((ownFolder + "log.txt").c_str(), "w");
    if (noted && !hidden && !isatty(2))         // started without a terminal: where a crash happened goes there, too
        dup2(fileno(noted), 2);
    if (full)
        chosenSettings.screen = 1;
    else
        SDL_SetWindowFullscreen(window, chosenSettings.screen == 1);
    cards = saves.empty() ? folder + "memory card" : saves;
    SDL_CreateDirectory(cards.c_str());
    int pw = 0, ph = 0;
    SDL_GetWindowSizeInPixels(window, &pw, &ph);
    const int height = pictureLines(ph);
    std::string problem;
    gpu = render::Gpu::open(window, pictureWidth(pw, ph, height), height, &problem);
    if (!gpu)
        return fprintf(stderr, "%s\n", problem.c_str()), 1;
    const bool named = !image.empty();          // on the command line: straight into the game
    if (!named) {
        std::ifstream in(remembered);
        std::getline(in, image);
    }
    lookAt(image);
    if (startFirst || !about.good || (!named && (chosenSettings.start || SDL_GetModState() & SDL_KMOD_SHIFT)))
        startScreen(image);
    data::function = gameFunction;
    if (!data::load(disc::whole("SLUS_205.65"))) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Champions of Norrath", ("This is not the American disc of the game (SLUS-20565): " + data::problems[0]).c_str(), window);
        return 1;
    }
    soundLibrary(disc::whole("BG/0MOD/LIBSD.IRX"));
    std::ofstream(remembered) << image << "\n";

    gpu->memory = [](uint32_t a) { return a ? (uint8_t *)gameMemory + a : nullptr; };

    host.on = true;
    host.blank = blank, host.pad = pad, host.rumble = rumble, host.show = show, host.seconds = seconds, host.saves = cards.c_str();
    drawingSent = [](int channel, const void *data, int quadwords) { gpu->sent(channel, uint32_t((const char *)data - gameMemory), quadwords); };
    gpu->changingFrom = uint32_t(packetBuffer - gameMemory), gpu->changingTo = gpu->changingFrom + 2 * 0x445C0;
    drawingLists = [] {
        Own own;
        static std::vector<ps2::Record> records;
        records.clear();
        RecordSeen r;
        for (int i = 0; seeRecord(i, &r); i++)
            records.push_back({r.tag, r.flags, r.texture, r.list});
        DrawState s;
        seeDrawing(&s);
        static bool before = false;                 // the list was made in the turn before: what the loading screen used may be gone by now
        gpu->resident = coreLoadingScreenRunning || before;
        before = coreLoadingScreenRunning;
        gpu->draw(records, (const uint8_t *)devicePlace(0x1100C000), s.texturePlace);
    };
    drawingShown = show;
    if (getenv("VIEWS")) {                      // views for tests: lines "eye x y z, target x y z", 60 pictures each from picture 300 on
        static std::vector<std::array<float, 6>> views;
        std::ifstream in(getenv("VIEWS"));
        for (std::array<float, 6> v; in >> v[0] >> v[1] >> v[2] >> v[3] >> v[4] >> v[5];)
            views.push_back(v);
        host_view = [](float *eye, float *toward) {
            const long n = pictures < 300 ? 0 : (pictures - 300) / 60;
            if (pictures < 260 || n >= long(views.size()))
                return false;
            const auto &v = views[size_t(n)];
            const float dx = v[3] - v[0], dy = v[4] - v[1], dz = v[5] - v[2], l = std::sqrt(dx * dx + dy * dy + dz * dz);
            eye[0] = v[0], eye[1] = v[1], eye[2] = v[2], toward[0] = dx / l, toward[1] = dy / l, toward[2] = dz / l;
            hudNoDraw = 1;
            return true;
        };
    }
    std::thread(showLater).detach();
    if (!level.empty()) {
        level = entrance(level);
        host_level = level.c_str();
        playerSelectExitMessage = textNone;                 // the main menu sets it, which is left out here
    }
    if (!record.empty())
        recording = fopen(record.c_str(), "wb");        // pictures and sound in step, for tests
    else if (!hidden) {
        const SDL_AudioSpec spec = {SDL_AUDIO_S16, 2, 48000};
        SDL_AudioStream *s = speaker = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, sound, nullptr);
        if (s)
            SDL_ResumeAudioStreamDevice(s);
        else
            fprintf(stderr, "no sound: %s\n", SDL_GetError());
    }
    PS2Numbers numbers;
    gameMain(int(rest.size()), rest.data());
    leave(0);
}
