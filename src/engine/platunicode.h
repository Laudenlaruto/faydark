// Unicode block tables.
#pragma once

namespace Plat_Unicode {
namespace Blocks {

// A run of code points.
struct Range {
    unsigned short getFirst() const { return first; }
    unsigned short getLast() const { return last; }

    unsigned short last;        // 0x00
    unsigned short first;       // 0x02
};

}
}
