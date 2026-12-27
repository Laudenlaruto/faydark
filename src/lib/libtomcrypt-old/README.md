# LibTomCrypt before 0.75: aes.c (rijndael)

The game's `rijndael_*` functions come from a LibTomCrypt older than 0.75, the oldest version still published. This is 0.75's `aes.c`
(tag `0.75` of https://github.com/libtom/libtomcrypt), put back to what the retail code shows of the older one:

- Errors are a text in `crypt_error` and the result `CRYPT_ERROR` (1); 0.75 has a number for each. The texts are retail's.
- No argument checks (`_ARGCHK`).
- The last line of `imix_col` combines its three rotations in the opposite order.
- `unsigned long` variables are 32 bits wide (`unsigned int` here), the constants of `star_x` still 64 (`UL`).
- Bytes are loaded and stored one by one: no `ENDIAN_LITTLE` in mycrypt_cfg.h. `BLOWFISH` is on: it decides the size of `symmetric_key`.

**Licence:** aes.c was written by Brian Gladman; LibTomCrypt's manual (crypt.tex, "License") says it was "granted unrestricted usage in any
project (commercial or otherwise)". The headers are under LibTomCrypt's TDCAL license ("unlimited distribution and usage").
The C library headers are those of `../libtomcrypt-0.75/sys`.
