#include "settings.h"

#include "canvas.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <utility>

Settings chosenSettings;

namespace {
struct Choice { int value; const char *name; };
struct Item {
    const char *key, *name;
    int *value;
    int original;                               // what comes closest to the PS2
    const char *about;
    std::vector<Choice> choices;
};
struct Page { const char *name; std::vector<Item> items; };
Settings &s = chosenSettings;
const std::vector<Page> pages = {
    {"Picture", {
        {"screen", "Screen", &s.screen, 1, "A window, or the whole screen. F11 changes it at any time.", {{0, "Window"}, {1, "Whole screen"}}},
        {"lines", "Resolution", &s.lines, 448, "Its own resolution is right for most; a higher one smooths edges, but is more work for the graphics card.",
         {{0, "Same as the window"}, {1, "Double the window"}, {448, "448p (PS2)"}, {720, "720p"}, {1080, "1080p (Full HD)"}, {1440, "1440p"}, {2160, "2160p (4K)"}}},
        {"wide", "Picture shape", &s.wide, 0, "Filling a wide one shows more at both sides; in a few scenes the scenery ends there.", {{0, "4:3 (PS2)"}, {1, "Fill the window"}}},
        {"rate", "Frame rate", &s.rate, 60, "Above 60 movements become smoother; the speed of the game stays the same.", {{60, "60 (PS2)"}, {0, "Same as the display"}}},
        {"smooth", "Interface", &s.smooth, 0, "Whether letters and symbols are smooth, or show their pixels.", {{0, "Pixels (PS2)"}, {1, "Smooth"}}},
        {"shadows", "Shadows", &s.shadows, 0, "Fine shadows have clear outlines; the PS2's were coarse.", {{0, "Coarse (PS2)"}, {1, "Fine"}}},
        {"blur", "Trails", &s.blur, 1, "Some blows and changes of scene leave a trail. Switch it off if that is unpleasant.", {{0, "Off"}, {1, "On (PS2)"}}},
    }},
    {"Game", {
        {"camera", "Camera", &s.camera, 100, "How far the camera stands from you.", {{80, "Nearer"}, {100, "As on the PS2"}, {115, "A little further away"}, {130, "Further away"}, {150, "Far away"}}},
        {"textures", "Own textures", &s.textures, 0, "Pictures in the folder \"textures\" beside your saved games take the place of the game's.", {{0, "Off"}, {1, "On"}}},
        {"start", "This start screen", &s.start, 1, "Without it the program goes straight into the game. F1 opens the settings there, too.", {{1, "Show it"}, {0, "Straight into the game"}}},
    }},
    {"Sound and controller", {
        {"volume", "Volume", &s.volume, 100, "Of everything; music and voices have their own in the game's options.",
         {{0, "Off"}, {10, "10 %"}, {20, "20 %"}, {30, "30 %"}, {40, "40 %"}, {50, "50 %"}, {60, "60 %"}, {70, "70 %"}, {80, "80 %"}, {90, "90 %"}, {100, "100 %"}}},
        {"rumble", "Rumble", &s.rumble, 1, "Whether the controller shakes with the blows.", {{0, "Off"}, {1, "On"}}},
    }},
};
std::string file;
bool changed = true;

// ---------------------------------------------------------------- where the menu is
bool open = false, before = false, settings = false, redraw = true;     // before: before the game; settings: that page, else the first one
int line = 0, first = 0, page = 0;
int drawnWidth = 0, drawnHeight = 0;
Canvas canvas;
struct Spot { float x, y, w, h; int line, side; };     // side: -1 and 1 the arrows of a setting, 2 a page's name (line: which)
std::vector<Spot> spots;

const char *const entries[] = {"Play", "Disc image", "Settings", "Saved games", "Quit"};
const int ENTRIES = 5;

int count() { return settings ? int(pages[size_t(page)].items.size()) + 2 : ENTRIES; }      // below the settings: everything as on the PS2; back
int place(const Item &i)
{
    for (size_t k = 0; k < i.choices.size(); k++)
        if (i.choices[k].value == *i.value)
            return int(k);
    return 0;
}
void change(int by)
{
    const Item &i = pages[size_t(page)].items[size_t(line)];
    const int n = int(i.choices.size());
    *i.value = i.choices[size_t((place(i) + by + n) % n)].value;
    settingsSave();
}
void original()
{
    for (const Page &p : pages)
        for (const Item &i : p.items)
            if (i.value != &s.screen && i.value != &s.start)
                *i.value = i.original;
    settingsSave();
}
void toPage(int p) { page = (p + int(pages.size())) % int(pages.size()), line = 0, redraw = true; }

// What a choice comes to now, where it depends on the window or the display
std::string named(const Item &i, const MenuAbout &about)
{
    const Choice &c = i.choices[size_t(place(i))];
    std::string t = c.name;
    if (i.value == &s.lines && c.value < 2)
        t += " (" + std::to_string(drawnHeight * (c.value + 1)) + "p)";
    if (i.value == &s.rate && !c.value && about.rate)
        t += " (" + std::to_string(about.rate) + ")";
    return t;
}
std::string explained(const Item &i, const MenuAbout &about)
{
    std::string t = i.about;
    if (i.value == &s.lines || i.value == &s.wide)
        t = "Your window is now " + std::to_string(drawnWidth) + " x " + std::to_string(drawnHeight) + " pixels. " + t;
    if (i.value == &s.rate && about.rate)
        t = "Your display shows " + std::to_string(about.rate) + " a second. " + t;
    return t;
}

// ---------------------------------------------------------------- what it looks like
const Color GOLD = {0.93f, 0.76f, 0.42f}, LIGHT = {0.93f, 0.91f, 0.86f}, QUIET = {0.62f, 0.61f, 0.58f}, DARK = {0.08f, 0.07f, 0.05f}, RED = {0.90f, 0.45f, 0.36f}, GREEN = {0.56f, 0.77f, 0.50f};
Color clear(Color c, float a) { c.a = a; return c; }

// The end of something too long is what counts in a file's name
std::string fitting(const std::string &t, float size, float wide)
{
    if (Canvas::length(size, t) <= wide)
        return t;
    for (size_t cut = 1; cut < t.size(); cut++)
        if (Canvas::length(size, "..." + t.substr(cut)) <= wide)
            return "..." + t.substr(cut);
    return "...";
}

void drawFirst(float u, float left, float top, const MenuAbout &about)
{
    const float h = 50 * u, wide = 310 * u;
    for (int k = 0; k < ENTRIES; k++) {
        const float y = top + float(k) * 62 * u;
        const bool here = k == line, can = k != 0 || about.good;
        canvas.box(left, y, wide, h, 9 * u, here ? clear(GOLD, can ? 1 : 0.45f) : clear(LIGHT, 0.06f));
        canvas.text(left + 20 * u, y + 32 * u, 14 * u, entries[k], here ? DARK : can ? LIGHT : clear(LIGHT, 0.35f), here ? 1.35f : 1);
        spots.push_back({left, y, wide, h, k, 0});
    }
    // beside it, what the line is about
    const float x = left + wide + 46 * u, w = float(canvas.width) - x - left, inside = x + 28 * u, room = w - 56 * u;
    canvas.box(x, top, w, 298 * u, 12 * u, clear(LIGHT, 0.045f));
    canvas.frame(x, top, w, 298 * u, 12 * u, std::max(1.0f, u), clear(LIGHT, 0.13f));
    canvas.text(inside, top + 42 * u, 11 * u, "Disc image", GOLD, 1.2f);
    canvas.text(inside, top + 72 * u, 13 * u, about.disc.empty() ? "None chosen yet" : fitting(about.disc, 13 * u, room), LIGHT);
    const float y = canvas.lines(inside, top + 98 * u, 10 * u, room, about.says, about.disc.empty() ? QUIET : about.good ? GREEN : RED);
    (void)y;
    canvas.text(inside, top + 158 * u, 11 * u, "Saved games", GOLD, 1.2f);
    canvas.lines(inside, top + 184 * u, 10 * u, room, about.saves, LIGHT);
    canvas.text(inside, top + 232 * u, 11 * u, "Controllers", GOLD, 1.2f);
    canvas.lines(inside, top + 258 * u, 10 * u, room, about.controllers, LIGHT);
}

void drawSettings(float u, float left, float top, const MenuAbout &now)
{
    float x = left;
    for (size_t k = 0; k < pages.size(); k++) {
        const bool here = int(k) == page;
        const float w = Canvas::length(12 * u, pages[k].name) * (here ? 1.02f : 1) + 36 * u;
        if (here)
            canvas.box(x, top, w, 36 * u, 18 * u, clear(GOLD, 0.20f));
        canvas.text(x + 18 * u, top + 24 * u, 12 * u, pages[k].name, here ? GOLD : QUIET, here ? 1.25f : 1);
        spots.push_back({x, top, w, 36 * u, int(k), 2});
        x += w + 8 * u;
    }
    const std::vector<Item> &items = pages[size_t(page)].items;
    const float wide = float(canvas.width) - 2 * left, step = 39 * u;
    float y = top + 52 * u;
    for (int k = 0; k < count(); k++, y += step) {
        const bool here = k == line;
        if (k == int(items.size()))
            y += 8 * u;
        if (here)
            canvas.box(left, y, wide, 34 * u, 8 * u, clear(GOLD, 0.16f));
        const float base = y + 23.0f * u;
        spots.push_back({left, y, wide, 34 * u, k, 0});
        if (k >= int(items.size())) {
            canvas.text(left + 18 * u, base, 12 * u, k == int(items.size()) ? "Everything as on the PS2" : before ? "Back" : "Back to the game", here ? GOLD : LIGHT, here ? 1.2f : 1);
            continue;
        }
        const Item &i = items[size_t(k)];
        canvas.text(left + 18 * u, base, 12 * u, i.name, here ? GOLD : LIGHT, here ? 1.2f : 1);
        const float from = left + wide - 330 * u, to = left + wide - 18 * u;
        const std::string value = named(i, now);
        canvas.text((from + to) / 2 - Canvas::length(12 * u, value) / 2, base, 12 * u, value, here ? LIGHT : clear(LIGHT, 0.8f));
        canvas.triangle(from + 8 * u, y + 17.0f * u, 11 * u, false, here ? GOLD : clear(QUIET, 0.6f)), canvas.triangle(to - 8 * u, y + 17.0f * u, 11 * u, true, here ? GOLD : clear(QUIET, 0.6f));
        spots.push_back({from - 8 * u, y, 60 * u, 34 * u, k, -1}), spots.push_back({to - 52 * u, y, 60 * u, 34 * u, k, 1});
    }
    const std::string about = line < int(items.size()) ? explained(items[size_t(line)], now) : line == int(items.size()) ? "Sets the picture, the camera and the sound to what comes closest to the original. Window or whole screen stays." : "";
    canvas.lines(left + 18 * u, top + 436 * u, 10.5f * u, wide - 36 * u, about, QUIET);
}
}  // namespace

void settingsSave()
{
    changed = redraw = true;
    std::ofstream out(file);
    for (const Page &p : pages)
        for (const Item &i : p.items)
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
            for (const Page &p : pages)
                for (const Item &i : p.items)
                    if (key == i.key && std::any_of(i.choices.begin(), i.choices.end(), [&](const Choice &c) { return c.value == value; }))
                        *i.value = value;
    }
}
bool settingsChanged() { return std::exchange(changed, false); }

void menuOpen(bool beforeGame, int at) { open = redraw = true, before = beforeGame, settings = !beforeGame, line = first = at; }
void menuClose() { open = false; }
bool menuIsOpen() { return open; }

bool menuLight(float &x, float &y)
{
    for (const Spot &p : spots)
        if (open && p.line == line && p.side == 0)
            return x = p.x, y = p.y + p.h / 2, true;
    return false;
}

MenuWish menuInput(const MenuInput &in, const MenuAbout &about)
{
    if (!open)
        return MenuWish::NOTHING;
    if (in.any())
        redraw = true;
    int side = 0;
    bool choose = in.choose, hit = false;
    if (in.x >= 0 || in.click)
        for (const Spot &p : spots)
            if (in.x >= p.x && in.x < p.x + p.w && in.y >= p.y && in.y < p.y + p.h) {      // the later ones lie over the others
                if (p.side == 2) {
                    if (in.click)
                        return toPage(p.line), MenuWish::NOTHING;
                } else
                    line = p.line, side = p.side, hit = true;
            }
    if (in.click)
        choose = hit;
    if (in.up || in.down)
        line = (line + (in.down ? 1 : count() - 1)) % count();
    if (settings) {
        const int own = count() - 2;
        if (in.previous || in.next)
            return toPage(page + (in.next ? 1 : -1)), MenuWish::NOTHING;
        if (in.back || (choose && line == own + 1)) {
            settings = false;
            if (!before)
                return open = false, MenuWish::CLOSED;
            line = first;
        } else if (choose && line == own)
            original();
        else if (line < own && (in.left || in.right || choose))
            change(in.left || (in.click && side < 0) ? -1 : 1);
        return MenuWish::NOTHING;
    }
    if (!choose)
        return MenuWish::NOTHING;
    first = line;
    switch (line) {
    case 0: return about.good ? MenuWish::PLAY : MenuWish::DISC;
    case 1: return MenuWish::DISC;
    case 2: settings = true, line = 0; break;
    case 3: return MenuWish::FOLDER;
    case 4: return MenuWish::QUIT;
    }
    return MenuWish::NOTHING;
}

const std::vector<uint8_t> &menuPicture(int width, int height, const MenuAbout &about, bool &fresh)
{
    static int rate = 0;
    fresh = redraw || width != drawnWidth || height != drawnHeight || std::exchange(rate, about.rate) != about.rate;
    if (!fresh)
        return canvas.pixels;
    redraw = false, drawnWidth = width, drawnHeight = height;
    spots.clear();
    canvas.begin(width, height);
    if (before)
        canvas.fill({0.045f, 0.055f, 0.075f}, {0.125f, 0.085f, 0.055f});
    else
        canvas.fill({0.03f, 0.035f, 0.05f, 0.74f}, {0.06f, 0.045f, 0.035f, 0.74f});
    const float u = std::min(float(height) / 620, float(width) / 860);          // everything is measured in this
    const float wide = std::min(float(width) - 96 * u, 900 * u), left = (float(width) - wide) / 2, above = (float(height) - 620 * u) / 2;
    canvas.text(left, above + 84 * u, 31 * u, settings ? "Settings" : "Champions of Norrath", GOLD, 1.45f, 0.3f);
    if (settings)
        drawSettings(u, left, above + 112 * u, about);
    else {
        canvas.text(left + 2 * u, above + 116 * u, 11 * u, "Realms of EverQuest, as a native program", QUIET);
        drawFirst(u, left, above + 176 * u, about);
    }
    const char *const hint = settings ? "Arrows: change    L1 / R1 or Q / E: other page    Circle or Esc: back" : "Cross or Enter: choose    F11: whole screen";
    canvas.text(left + 2 * u, above + 596 * u, 9.5f * u, hint, clear(QUIET, 0.85f));
    return canvas.pixels;
}
