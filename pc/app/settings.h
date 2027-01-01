// What a player can choose, kept in settings.txt in the program's folder, and the menu for it that lies over the game (F1, or both sticks pressed).
#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct Settings {
    int screen = 0;             // 0 a window, 1 the whole screen
    int lines = 0;              // of the picture: 0 as many as the window has, 1 twice as many (smoother edges), else the number
    int wide = 1;               // 0 always 4:3, 1 the window's shape
    int rate = 0;               // pictures a second: 0 as many as the display shows, 60 only the game's own
    int smooth = 1;             // the textures of the interface: 0 as on the PS2, 1 smooth
    int shadows = 1;            // 0 as on the PS2 (128 x 128), 1 fine
    int textures = 1;           // the player's own textures, when there are some
    int camera = 100;           // its distance in percent
    int blur = 1;               // the trails that some blows and changes of scene leave
    int rumble = 1;
    int volume = 100;
};
extern Settings chosenSettings;

void settingsLoad(const std::string &file);             // and keeps the name for saving
// The menu. Buttons as on the controller; true: it is open, and the game gets none of them
bool settingsInput(bool toggle, bool up, bool down, bool left, bool right, bool back);
bool settingsOpen();
void settingsSave();            // after a change from elsewhere
bool settingsChanged();         // since it was asked last
// The open menu as a picture with transparency
const std::vector<uint8_t> &settingsPicture(int &width, int &height);
