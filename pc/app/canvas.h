// Letters, lines and boxes for the program's own menus, drawn into a picture with transparency, sharp at any size. The typeface is made of strokes (canvas.cpp), so nothing has to be installed.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

struct Color { float r, g, b, a = 1; };
struct Canvas {
    int width = 0, height = 0;
    std::vector<uint8_t> pixels;                // RGBA, not multiplied by the transparency

    void begin(int w, int h);                   // all clear
    void fill(Color top, Color bottom);
    void box(float x, float y, float w, float h, float round, Color c);
    void frame(float x, float y, float w, float h, float round, float thick, Color c);
    // y is the line the letters stand on, size the height of a capital; weight: how thick the strokes are (1 usual). Returns where the text ends
    float text(float x, float y, float size, const std::string &t, Color c, float weight = 1, float apart = 0);
    static float length(float size, const std::string &t, float apart = 0);
    // Words from line to line, no wider than `wide`; returns the last line's y
    float lines(float x, float y, float size, float wide, const std::string &t, Color c);
    void triangle(float x, float y, float size, bool right, Color c);

private:
    void put(int x, int y, Color c, float cover);
    template <class F> void shape(float x0, float y0, float x1, float y1, Color c, F distance);
};
