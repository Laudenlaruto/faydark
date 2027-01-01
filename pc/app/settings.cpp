#include "settings.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <fstream>
#include <sstream>

Settings chosenSettings;

namespace {
struct Choice { int value; const char *name; };
struct Item {
    const char *key, *name;
    int *value;
    int original;                           // what comes closest to the PS2
    std::vector<Choice> choices;
};
Settings &s = chosenSettings;
const Item items[] = {
    {"screen", "Screen", &s.screen, 1, {{0, "window"}, {1, "whole screen"}}},
    {"lines", "Resolution", &s.lines, 448, {{0, "the window's"}, {1, "twice the window's"}, {448, "448 lines, as on the PS2"}, {720, "720 lines"}, {1080, "1080 lines"}, {1440, "1440 lines"}, {2160, "2160 lines"}}},
    {"wide", "Shape of the picture", &s.wide, 0, {{0, "4:3, as on the PS2"}, {1, "the window's"}}},
    {"rate", "Pictures a second", &s.rate, 60, {{60, "60, as on the PS2"}, {0, "the display's"}}},
    {"smooth", "Interface", &s.smooth, 0, {{0, "as on the PS2"}, {1, "smooth"}}},
    {"shadows", "Shadows", &s.shadows, 0, {{0, "as on the PS2"}, {1, "fine"}}},
    {"textures", "Your own textures", &s.textures, 0, {{0, "off"}, {1, "on"}}},
    {"camera", "Camera", &s.camera, 100, {{80, "nearer"}, {100, "as on the PS2"}, {115, "a little further away"}, {130, "further away"}, {150, "far away"}}},
    {"blur", "Trails", &s.blur, 1, {{0, "off"}, {1, "as on the PS2"}}},
    {"rumble", "Rumble", &s.rumble, 1, {{0, "off"}, {1, "on"}}},
    {"volume", "Volume", &s.volume, 100, {{0, "off"}, {20, "20 %"}, {40, "40 %"}, {60, "60 %"}, {80, "80 %"}, {100, "100 %"}}},
};
const int COUNT = int(std::size(items)), ALL = COUNT, CLOSE = COUNT + 1;      // the two lines below: everything as on the PS2; back to the game
std::string file;
int line = 0;
bool open = false, changed = true, redraw = true;
std::vector<uint8_t> picture;

int place(const Item &i)
{
    for (size_t k = 0; k < i.choices.size(); k++)
        if (i.choices[k].value == *i.value)
            return int(k);
    return 0;
}
}

void settingsSave()
{
    changed = redraw = true;
    std::ofstream out(file);
    for (const Item &i : items)
        out << i.key << " = " << *i.value << "\n";
}

void settingsLoad(const std::string &name)
{
    file = name;
    std::ifstream in(file);
    for (std::string l; std::getline(in, l);) {
        std::istringstream words(l);
        std::string key, equals;
        int value;
        if (words >> key >> equals >> value)
            for (const Item &i : items)
                if (key == i.key && std::any_of(i.choices.begin(), i.choices.end(), [&](const Choice &c) { return c.value == value; }))
                    *i.value = value;
    }
}

bool settingsOpen() { return open; }
bool settingsChanged() { return std::exchange(changed, false); }

bool settingsInput(bool toggle, bool up, bool down, bool left, bool right, bool back)
{
    if (toggle || (open && back)) {
        open = toggle ? !open : false, redraw = true;
        return true;
    }
    if (!open)
        return false;
    if (up || down)
        line = (line + (down ? 1 : COUNT + 1)) % (COUNT + 2), redraw = true;
    if (left || right) {
        if (line == CLOSE)
            open = false;
        else if (line == ALL)
            for (const Item &i : items) {
                if (i.value != &s.screen)
                    *i.value = i.original;
            }
        else {
            const Item &i = items[line];
            const int n = int(i.choices.size());
            *i.value = i.choices[size_t((place(i) + (right ? 1 : n - 1)) % n)].value;
        }
        settingsSave();
    }
    return true;
}

const std::vector<uint8_t> &settingsPicture(int &width, int &height)
{
    width = 480, height = 32 + (COUNT + 3) * 14;
    if (!redraw)
        return picture;
    redraw = false;
    picture.assign(size_t(width * height * 4), 0);
    SDL_Surface *surface = SDL_CreateSurfaceFrom(width, height, SDL_PIXELFORMAT_RGBA32, picture.data(), width * 4);
    SDL_Renderer *r = surface ? SDL_CreateSoftwareRenderer(surface) : nullptr;
    if (r) {
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(r, 12, 14, 18, 225);
        SDL_RenderClear(r);
        auto text = [&](float x, float y, bool here, const std::string &t) {
            if (here) SDL_SetRenderDrawColor(r, 255, 226, 140, 255); else SDL_SetRenderDrawColor(r, 190, 194, 200, 255);
            SDL_RenderDebugText(r, x, y, t.c_str());
        };
        float y = 12;
        text(16, y, true, "Settings of the port"), y += 20;
        for (int k = 0; k < COUNT; k++, y += 14) {
            text(16, y, k == line, items[k].name);
            text(216, y, k == line, std::string(k == line ? "< " : "  ") + items[k].choices[size_t(place(items[k]))].name + (k == line ? " >" : ""));
        }
        y += 4;
        text(16, y, line == ALL, line == ALL ? "Everything as on the PS2  < >" : "Everything as on the PS2"), y += 14;
        text(16, y, line == CLOSE, line == CLOSE ? "Back to the game  < >" : "Back to the game");
        SDL_RenderPresent(r);
        SDL_DestroyRenderer(r);
    }
    SDL_DestroySurface(surface);
    return picture;
}
