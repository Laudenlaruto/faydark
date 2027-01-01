// The program's menu without a window: clang++ -std=c++20 -O2 -I. pc/app/test/menu.cpp pc/app/settings.cpp pc/app/canvas.cpp -o build/pc/test_menu && build/pc/test_menu
#include "../settings.h"
#include <chrono>
#include <cstdio>

int wrong = 0;
void check(bool right, int line, const char *what)
{
    if (!right)
        printf("line %d: %s\n", line, what), wrong++;
}
#define CHECK(what) check(what, __LINE__, #what)

const int W = 1720, H = 1240;                   // here the menu measures everything in 2 pixels
MenuAbout about = {"some.iso", "Ready", true, "None yet", "None"};
MenuWish press(bool MenuInput::*which) { MenuInput in; in.*which = true; bool f; const MenuWish w = menuInput(in, about); menuPicture(W, H, about, f); return w; }
MenuWish click(float x, float y) { MenuInput in; in.x = x * 2, in.y = y * 2, in.click = true; bool f; const MenuWish w = menuInput(in, about); menuPicture(W, H, about, f); return w; }

int main()
{
    bool fresh;
    settingsLoad("build/pc/test_settings.txt");
    menuOpen(true), menuPicture(W, H, about, fresh);
    CHECK(fresh), menuPicture(W, H, about, fresh), CHECK(!fresh);
    CHECK(press(&MenuInput::choose) == MenuWish::PLAY);
    about.good = false, CHECK(press(&MenuInput::choose) == MenuWish::DISC), about.good = true;
    CHECK(press(&MenuInput::up) == MenuWish::NOTHING), CHECK(press(&MenuInput::choose) == MenuWish::QUIT);
    // with the mouse: the lines are 62 apart, the first at 176
    CHECK(click(100, 200) == MenuWish::PLAY), CHECK(click(100, 262) == MenuWish::DISC), CHECK(click(100, 386) == MenuWish::FOLDER), CHECK(click(600, 300) == MenuWish::NOTHING);
    CHECK(click(20, 20) == MenuWish::NOTHING);
    CHECK(click(100, 324) == MenuWish::NOTHING);                // the settings, page by page
    const int lines = chosenSettings.lines;
    press(&MenuInput::down), press(&MenuInput::right), CHECK(chosenSettings.lines != lines), press(&MenuInput::left), CHECK(chosenSettings.lines == lines);
    press(&MenuInput::left), CHECK(chosenSettings.lines == 2160), press(&MenuInput::right), CHECK(chosenSettings.lines == lines);      // round the end
    click(790, 216), CHECK(chosenSettings.lines == 1), click(490, 216), CHECK(chosenSettings.lines == lines);      // its arrows
    click(160, 130), press(&MenuInput::right), CHECK(chosenSettings.camera == 115);        // the second page, by its name
    Settings now = chosenSettings;
    settingsSave(), chosenSettings = Settings(), settingsLoad("build/pc/test_settings.txt");
    CHECK(chosenSettings.camera == now.camera && chosenSettings.lines == now.lines);
    press(&MenuInput::up), press(&MenuInput::up), press(&MenuInput::choose);    // everything as on the PS2
    CHECK(chosenSettings.camera == 100 && chosenSettings.lines == 448 && !chosenSettings.wide && chosenSettings.rate == 60 && !chosenSettings.smooth && chosenSettings.start == 1);
    CHECK(press(&MenuInput::back) == MenuWish::NOTHING), CHECK(menuIsOpen());
    menuOpen(false), menuPicture(W, H, about, fresh), CHECK(press(&MenuInput::back) == MenuWish::CLOSED), CHECK(!menuIsOpen());
    about.disc = std::string(300, 'x') + "\xC3\xA9.iso";            // long names, accents, tiny and odd windows
    for (auto [w, h] : {std::pair{1, 1}, {60, 900}, {900, 60}, {3024, 1964}}) {
        const auto before = std::chrono::steady_clock::now();
        menuOpen(true), menuPicture(w, h, about, fresh), menuOpen(false), menuPicture(w, h, about, fresh);
        const auto second = std::chrono::steady_clock::now();
        press(&MenuInput::down), menuOpen(false), menuPicture(w, h, about, fresh);
        if (w > 3000)
            printf("drawn at %d x %d: %.0f ms for two, %.0f ms again\n", w, h, std::chrono::duration<double, std::milli>(second - before).count(), std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - second).count());
    }
    remove("build/pc/test_settings.txt");
    printf(wrong ? "%d WRONG\n" : "all right\n", wrong);
    return wrong != 0;
}
