// The original game in the interpreter (pc/ee), started as far as a level can be loaded: the counterpart of startGame().
#pragma once
#include "../ee/ee.h"
#include <map>
#include <string>
#include <vector>

struct Original {
    EE ee;
    std::string step;                           // the function that ran last, for a message
    uint64_t total = 0;                         // instructions so far

    explicit Original(const char *elf);
    uint32_t need(const char *name) const;      // the address of a function or variable; ends the program when there is none
    // Calls a function; does nothing after an error.
    void call(const char *name, const std::vector<uint64_t> &in, const std::vector<float> &floats = {});
    void lump(const char *name);
    uint32_t text(const char *t, int place = 0);        // puts a text (up to 79 characters) into free memory, one of four places
    void start();
    // Every object of the grid, in the grid's order: where it is
    std::vector<uint32_t> objects();
    std::string line(uint32_t object);          // like objectLine, with the tags behind it

private:
    int semas = 0, threads = 1;
    bool card = false;
    uint32_t iop = 0x10000, library = 0x1E30000;        // the C library's own heap: what it needs to read numbers with a point
    std::map<uint32_t, std::string> types;
};

std::string objectLine(const char *type, const char *name, const float *pos, float radius, float height, int flags, short heading, unsigned seed, int c28, int c29);
