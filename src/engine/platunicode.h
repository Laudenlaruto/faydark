// Unicode block tables.
#pragma once

namespace Plat_Unicode {
namespace Blocks {

// A run of code points; only the size and alignment are established.
struct Range {
    unsigned short first;       // 0x00
    unsigned short last;        // 0x02
};

}
}
