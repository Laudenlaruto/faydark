// The PS2's sound: the chip's 48 voices, and the game's own driver for it, which played music and speech in streams from the disc (HELLO.IRX on the second processor).
#pragma once
#include <cstdint>

// The next `frames` pairs of samples (left, right) at 48,000 a second. May be called from another thread.
void soundRender(int16_t *to, int frames);
