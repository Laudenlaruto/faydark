// patchSortedListWithLocalTime (unit main/convertPointersToIndicies): not drafted yet.
// Retail loops over sortedDir (0x40 bytes per entry) and calls sceScfGetLocalTimefromRTC twice per entry, once for the stamp
// at +0x0A and once for the one at +0x02; each argument is a BCD re-encoding (v/10 << 4 | v%10) of a byte, and the 8-byte
// results are copied back with an unaligned ldl/ldr/sdl/sdr pair. A first sketch with one Clock struct argument scored
// 31/120 and the call's real signature (11 argument words in the m2c draft) is still unknown.
