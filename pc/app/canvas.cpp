#include "canvas.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace {
// Every letter as strokes on a grid: a capital is 7 high, a small letter 5, y goes up. m: begin at; l: line to; a: arc (middle, radii, from and to in degrees), joined to what is open;
// A: an arc that begins anew. In front the width.
struct Glyph { char letter; float wide; const char *strokes; };
const Glyph glyphs[] = {
    {'A', 5.2f, "m0,0l2.6,7l5.2,0m.9,2.3l4.3,2.3"}, {'B', 4.5f, "m2.6,3.6l0,3.6m0,0l0,7l2.5,7a2.5,5.3,1.7,1.7,90,-90a2.6,1.8,1.9,1.8,90,-90l0,0"}, {'C', 5.2f, "A3.1,3.5,3.1,3.5,48,312"},
    {'D', 5, "m0,0l0,7l1.9,7a1.9,3.5,3.1,3.5,90,-90l0,0"}, {'E', 3.9f, "m3.9,7l0,7l0,0l3.9,0m0,3.6l3.4,3.6"}, {'F', 3.9f, "m3.9,7l0,7l0,0m0,3.5l3.3,3.5"},
    {'G', 5.9f, "A3.1,3.5,3.1,3.5,48,318m3.5,3.2l5.6,3.2l5.6,1.2"}, {'H', 4.9f, "m0,0l0,7m4.9,0l4.9,7m0,3.6l4.9,3.6"}, {'I', 0, "m0,0l0,7"}, {'J', 3.1f, "m3.1,7l3.1,1.8a1.55,1.8,1.55,1.8,0,-170"},
    {'K', 4.7f, "m0,0l0,7m4.5,7l0,2.6m1.6,4.1l4.7,0"}, {'L', 3.7f, "m0,7l0,0l3.7,0"}, {'M', 6, "m0,0l0,7l3,2.2l6,7l6,0"}, {'N', 5, "m0,0l0,7l5,0l5,7"}, {'O', 6.2f, "A3.1,3.5,3.1,3.5,0,360"},
    {'P', 4.4f, "m0,0l0,7l2.5,7a2.5,5.1,1.9,1.9,90,-90l0,3.2"}, {'Q', 6.2f, "A3.1,3.5,3.1,3.5,0,360m3.9,1.7l6.1,-.6"}, {'R', 4.7f, "m0,0l0,7l2.5,7a2.5,5.15,1.85,1.85,90,-90l0,3.3m2.3,3.3l4.7,0"},
    {'S', 4.4f, "A2.2,5.25,1.9,1.75,38,270a2.2,1.75,2.2,1.75,90,-145"}, {'T', 4.8f, "m0,7l4.8,7m2.4,7l2.4,0"}, {'U', 4.9f, "m0,7l0,2.45a2.45,2.45,2.45,2.45,180,360l4.9,7"}, {'V', 5.2f, "m0,7l2.6,0l5.2,7"},
    {'W', 7.6f, "m0,7l1.9,0l3.8,6l5.7,0l7.6,7"}, {'X', 4.8f, "m0,7l4.8,0m4.8,7l0,0"}, {'Y', 4.9f, "m0,7l2.45,3.3l4.9,7m2.45,3.3l2.45,0"}, {'Z', 4.5f, "m0,7l4.5,7l0,0l4.5,0"},
    {'a', 4, "A2,2.5,2,2.5,0,360m4,5l4,0"}, {'b', 4, "m0,7l0,0A2,2.5,2,2.5,0,360"}, {'c', 3.5f, "A2.1,2.5,2.1,2.5,48,312"}, {'d', 4, "A2,2.5,2,2.5,0,360m4,7l4,0"}, {'e', 4.1f, "m.05,2.6l4.1,2.6a2.05,2.5,2.05,2.5,2,318"},
    {'f', 2.5f, "A2.6,5.4,1.6,1.6,85,180l1,0m0,4.8l2.4,4.8"}, {'g', 4, "A2,2.5,2,2.5,0,360m4,5l4,-.2a2.1,-.2,1.9,1.9,0,-145"}, {'h', 3.7f, "m0,7l0,0m0,3.1a1.85,3.15,1.85,1.85,180,0l3.7,0"},
    {'i', 0, "m0,5l0,0m0,6.9l0,6.95"}, {'j', .9f, "m.9,5l.9,-.7a-.4,-.7,1.3,1.4,0,-80m.9,6.9l.9,6.95"}, {'k', 3.6f, "m0,7l0,0m3.4,5l0,1.9m1.3,3.1l3.6,0"}, {'l', 0, "m0,7l0,0"},
    {'m', 6.2f, "m0,5l0,0m0,3.4a1.55,3.45,1.55,1.55,180,0l3.1,0m3.1,3.4a4.65,3.45,1.55,1.55,180,0l6.2,0"}, {'n', 3.7f, "m0,5l0,0m0,3.1a1.85,3.15,1.85,1.85,180,0l3.7,0"}, {'o', 4.2f, "A2.1,2.5,2.1,2.5,0,360"},
    {'p', 4, "m0,5l0,-2.1A2,2.5,2,2.5,0,360"}, {'q', 4, "A2,2.5,2,2.5,0,360m4,5l4,-2.1"}, {'r', 2.3f, "m0,5l0,0m0,2.9a1.9,2.9,1.9,2.1,180,75"}, {'s', 3.3f, "A1.65,3.75,1.45,1.25,35,270a1.65,1.25,1.65,1.25,90,-148"},
    {'t', 2.6f, "m1,6.7l1,1.4a2.3,1.4,1.3,1.4,180,282m0,4.9l2.5,4.9"}, {'u', 3.7f, "m0,5l0,1.85a1.85,1.85,1.85,1.85,180,360m3.7,5l3.7,0"}, {'v', 3.9f, "m0,5l1.95,0l3.9,5"}, {'w', 5.9f, "m0,5l1.45,0l2.95,4.3l4.45,0l5.9,5"},
    {'x', 3.6f, "m0,5l3.6,0m3.6,5l0,0"}, {'y', 3.9f, "m0,5l1.95,0m3.9,5l1.15,-2.1"}, {'z', 3.4f, "m0,5l3.4,5l0,0l3.4,0"},
    {'0', 4.4f, "A2.2,3.5,2.2,3.5,0,360"}, {'1', 2.2f, "m.2,5.5l1.9,7l1.9,0"}, {'2', 4.2f, "A2.1,5,2,2,165,-36l0,0l4.2,0"}, {'3', 4.2f, "A2,5.3,1.8,1.7,150,-90a2,1.8,2.2,1.8,90,-150"}, {'4', 4.6f, "m3.4,0l3.4,7l0,2l4.6,2"},
    {'5', 4.3f, "m3.9,7l.7,7l.4,3.7a2,2.3,2.25,2.3,136,-150"}, {'6', 4.4f, "A2.2,2.2,2.2,2.2,0,360A3.7,2.5,3.7,4.5,180,103"}, {'7', 4.2f, "m0,7l4.2,7l1.4,0"}, {'8', 4.4f, "A2.2,5.3,1.8,1.7,0,360A2.2,1.8,2.2,1.8,0,360"},
    {'9', 4.4f, "A2.2,4.8,2.2,2.2,0,360A.7,4.5,3.7,4.5,0,-77"},
    {'.', 0, "m0,0l0,.05"}, {',', .4f, "m.4,.1l0,-1.3"}, {':', 0, "m0,0l0,.05m0,4l0,4.05"}, {';', .4f, "m.4,.1l0,-1.3m.4,4l.4,4.05"}, {'!', 0, "m0,7l0,2.2m0,0l0,.05"}, {'?', 3.7f, "A1.85,5.15,1.85,1.85,165,-60l1.9,2.1m1.9,0l1.9,.05"},
    {'\'', 0, "m0,7l0,5.2"}, {'"', 1.3f, "m0,7l0,5.2m1.3,7l1.3,5.2"}, {'-', 2.4f, "m0,2.8l2.4,2.8"}, {'_', 4, "m0,-1l4,-1"}, {'+', 3.8f, "m0,2.9l3.8,2.9m1.9,4.8l1.9,1"}, {'=', 3.6f, "m0,3.8l3.6,3.8m0,2l3.6,2"},
    {'(', 1.6f, "A3.2,2.7,3.2,5.2,122,238"}, {')', 1.6f, "A-1.6,2.7,3.2,5.2,-58,58"}, {'[', 1.3f, "m1.3,7.4l0,7.4l0,-1.6l1.3,-1.6"}, {']', 1.3f, "m0,7.4l1.3,7.4l1.3,-1.6l0,-1.6"}, {'/', 3, "m3,7.4l0,-1.2"}, {'\\', 3, "m0,7.4l3,-1.2"},
    {'%', 6, "A1.2,5.6,1.2,1.4,0,360A4.8,1.4,1.2,1.4,0,360m5,7l1,0"}, {'&', 5.2f, "m5.2,0l1.1,4.7A2.2,5.6,1.4,1.4,215,-50l.9,3.4A2,1.9,2,1.9,125,330l4.9,3"}, {'<', 3, "m3,4.9l0,2.7l3,.5"}, {'>', 3, "m0,4.9l3,2.7l0,.5"},
    {'#', 4.8f, "m1.6,6.6l.9,.4m3.9,6.6l3.2,.4m.2,4.7l4.8,4.7m0,2.3l4.6,2.3"}, {'*', 2.6f, "m1.3,7l1.3,4.2m0,6.3l2.6,4.9m2.6,6.3l0,4.9"}, {'@', 6.4f, "A3.2,2.9,1.3,1.5,0,360m4.5,4.4l4.5,2.2a5.45,2.2,.95,.9,180,360l6.4,3a3.2,3,3.2,3.6,0,300"},
};
struct Point { float x, y; };
typedef std::vector<std::vector<Point>> Strokes;

Strokes read(const char *s)
{
    Strokes all;
    auto number = [&] { char *e; const float v = std::strtof(s, &e); s = *e == ',' ? e + 1 : e; return v; };
    while (*s) {
        const char what = *s++;
        if (what == 'a' || what == 'A') {
            const float x = number(), y = number(), rx = number(), ry = number(), from = number(), to = number();
            if (what == 'A' || all.empty())
                all.push_back({});
            const int parts = std::max(4, int(std::fabs(to - from) / 9));
            for (int i = 0; i <= parts; i++) {
                const float w = (from + (to - from) * float(i) / float(parts)) * 0.01745329f;
                all.back().push_back({x + rx * std::cos(w), y + ry * std::sin(w)});
            }
        } else {
            const float x = number(), y = number();
            if (what == 'm')
                all.push_back({});
            all.back().push_back({x, y});
        }
    }
    return all;
}
struct Letter { float wide; Strokes strokes; float x0 = 0, y0 = 0, x1 = 0, y1 = 0; };
const Letter *letter(char c)
{
    static Letter all[128];
    static bool ready = false;
    if (!ready) {
        for (const Glyph &g : glyphs)
        {
            Letter &l = all[int(g.letter)];
            l = {g.wide, read(g.strokes), 99, 99, -99, -99};
            for (const auto &s : l.strokes)
                for (const Point &p : s)
                    l.x0 = std::min(l.x0, p.x), l.x1 = std::max(l.x1, p.x), l.y0 = std::min(l.y0, p.y), l.y1 = std::max(l.y1, p.y);
        }
        ready = true;
    }
    const Letter &l = all[(unsigned char)c < 128 ? int(c) : int(0x3F)];
    return l.strokes.empty() ? &all[int('?')] : &l;
}
const float SPACE = 3.1f, GAP = 1.75f;          // the width of a space, and what stands between two letters

// What is written in several bytes (an accent, say) is one unknown letter
bool rest(char c) { return ((unsigned char)c & 0xC0) == 0x80; }

float toSegment(float x, float y, Point a, Point b)
{
    const float dx = b.x - a.x, dy = b.y - a.y, n = dx * dx + dy * dy;
    const float t = n > 0 ? std::clamp(((x - a.x) * dx + (y - a.y) * dy) / n, 0.0f, 1.0f) : 0;
    return std::hypot(x - a.x - t * dx, y - a.y - t * dy);
}
float toBox(float x, float y, float w, float h, float round)        // from the middle of a box with round corners; inside below 0
{
    const float dx = std::fabs(x) - w / 2 + round, dy = std::fabs(y) - h / 2 + round;
    return std::hypot(std::max(dx, 0.0f), std::max(dy, 0.0f)) + std::min(std::max(dx, dy), 0.0f) - round;
}
}  // namespace

void Canvas::begin(int w, int h)
{
    width = std::max(w, 1), height = std::max(h, 1);
    pixels.assign(size_t(width) * size_t(height) * 4, 0);
}

void Canvas::put(int x, int y, Color c, float cover)
{
    uint8_t *p = &pixels[(size_t(y) * size_t(width) + size_t(x)) * 4];
    if (p[3] == 255) {
        const int n = int(std::clamp(c.a * cover, 0.0f, 1.0f) * 256);
        p[0] = uint8_t((int(c.r * 255) * n + p[0] * (256 - n)) >> 8), p[1] = uint8_t((int(c.g * 255) * n + p[1] * (256 - n)) >> 8), p[2] = uint8_t((int(c.b * 255) * n + p[2] * (256 - n)) >> 8);
        return;
    }
    const float a = std::clamp(c.a * cover, 0.0f, 1.0f), there = float(p[3]) / 255 * (1 - a), all = a + there;
    if (all <= 0)
        return;
    const float mine[3] = {c.r, c.g, c.b};
    for (int i = 0; i < 3; i++)
        p[i] = uint8_t(std::lround((mine[i] * 255 * a + float(p[i]) * there) / all));
    p[3] = uint8_t(std::lround(all * 255));
}

template <class F> void Canvas::shape(float x0, float y0, float x1, float y1, Color c, F distance)
{
    for (int y = std::max(0, int(y0) - 1); y < std::min(height, int(y1) + 2); y++)
        for (int x = std::max(0, int(x0) - 1); x < std::min(width, int(x1) + 2); x++)
            if (const float d = distance(float(x) + 0.5f, float(y) + 0.5f); d < 0.5f)
                put(x, y, c, std::min(1.0f, 0.5f - d));
}

void Canvas::fill(Color top, Color bottom)
{
    // it is drawn once for every size
    static struct { int w, h; Color top, bottom; std::vector<uint8_t> pixels; } kept;
    if (kept.w == width && kept.h == height && !std::memcmp(&kept.top, &top, sizeof top) && !std::memcmp(&kept.bottom, &bottom, sizeof bottom)) {
        pixels = kept.pixels;
        return;
    }
    for (int y = 0; y < height; y++) {
        const float t = float(y) / float(height);
        const Color c = {top.r + (bottom.r - top.r) * t, top.g + (bottom.g - top.g) * t, top.b + (bottom.b - top.b) * t, top.a + (bottom.a - top.a) * t};
        for (int x = 0; x < width; x++) {
            uint8_t *p = &pixels[(size_t(y) * size_t(width) + size_t(x)) * 4];
            // a little uneven, so that the change has no steps
            const float n = float((x * 73 ^ y * 151) & 15) / 16;
            p[0] = uint8_t(c.r * 255 + n), p[1] = uint8_t(c.g * 255 + n), p[2] = uint8_t(c.b * 255 + n), p[3] = uint8_t(std::lround(c.a * 255));
        }
    }
    kept = {width, height, top, bottom, pixels};
}

void Canvas::box(float x, float y, float w, float h, float round, Color c)
{
    // the inner part is even: all of its rows at once, the edge exactly
    const int x0 = std::max(0, int(std::ceil(x + round + 1))), x1 = std::min(width, int(x + w - round - 1)), y0 = std::max(0, int(std::ceil(y + 1))), y1 = std::min(height, int(y + h - 1));
    auto edge = [&](float ax, float ay, float bx, float by) { shape(ax, ay, bx, by, c, [&](float px, float py) { return px < ax || px >= bx || py < ay || py >= by ? 1.0f : toBox(px - x - w / 2, py - y - h / 2, w, h, round); }); };
    if (x1 <= x0 || y1 <= y0)
        return edge(x - 1, y - 1, x + w + 1, y + h + 1);
    edge(x - 1, y - 1, x + w + 1, float(y0)), edge(x - 1, float(y1), x + w + 1, y + h + 1), edge(x - 1, float(y0), float(x0), float(y1)), edge(float(x1), float(y0), x + w + 1, float(y1));
    for (int py = y0; py < y1; py++)
        for (int px = x0; px < x1; px++)
            put(px, py, c, 1);
}
void Canvas::frame(float x, float y, float w, float h, float round, float thick, Color c)
{
    // only along its sides
    const float in = round + thick + 1;
    auto side = [&](float ax, float ay, float bx, float by) { shape(ax, ay, bx, by, c, [&](float px, float py) { return px < ax || px >= bx || py < ay || py >= by ? 1.0f : std::fabs(toBox(px - x - w / 2, py - y - h / 2, w - thick, h - thick, round)) - thick / 2; }); };
    side(x - 1, y - 1, x + w + 1, y + in), side(x - 1, y + h - in, x + w + 1, y + h + 1), side(x - 1, y + in, x + in, y + h - in), side(x + w - in, y + in, x + w + 1, y + h - in);
}
void Canvas::triangle(float x, float y, float size, bool right, Color c)
{
    const float s = right ? 1.0f : -1.0f;
    const Point a = {x - s * size * 0.3f, y - size / 2}, b = {x + s * size * 0.35f, y}, d = {x - s * size * 0.3f, y + size / 2};
    shape(x - size, y - size, x + size, y + size, c, [&](float px, float py) { return std::min(toSegment(px, py, a, b), toSegment(px, py, b, d)) - size * 0.1f; });
}

float Canvas::text(float x, float y, float size, const std::string &t, Color c, float weight, float apart)
{
    const float unit = size / 7, thick = std::max(0.9f * weight * unit, 1.1f) / 2;
    for (char ch : t) {
        if (rest(ch))
            continue;
        if (ch == ' ') {
            x += (SPACE + apart) * unit;
            continue;
        }
        const Letter *l = letter(ch);
        const float left = x;
        shape(left + l->x0 * unit - thick, y - l->y1 * unit - thick, left + l->x1 * unit + thick, y - l->y0 * unit + thick, c, [&](float px, float py) {
            const float gx = (px - left) / unit, gy = (y - py) / unit;
            float d = 1e9f;
            for (const auto &s : l->strokes)
                for (size_t i = 0; i + 1 < s.size(); i++)
                    d = std::min(d, toSegment(gx, gy, s[i], s[i + 1]));
            return d * unit - thick;
        });
        x += (l->wide + GAP + apart) * unit;
    }
    return x;
}
float Canvas::length(float size, const std::string &t, float apart)
{
    float n = 0;
    for (char ch : t)
        if (!rest(ch))
            n += ch == ' ' ? SPACE + apart : letter(ch)->wide + GAP + apart;
    return std::max(0.0f, n - GAP - apart) * size / 7;
}
float Canvas::lines(float x, float y, float size, float wide, const std::string &t, Color c)
{
    std::string line;
    for (size_t i = 0; i < t.size();) {
        size_t e = t.find(' ', i);
        e = e == std::string::npos ? t.size() : e;
        const std::string word = t.substr(i, e - i), longer = line.empty() ? word : line + " " + word;
        if (!line.empty() && length(size, longer) > wide)
            text(x, y, size, line, c), y += size * 1.75f, line = word;
        else
            line = longer;
        i = e + 1;
    }
    text(x, y, size, line, c);
    return y;
}
