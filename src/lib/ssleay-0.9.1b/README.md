# SSLeay 0.9.1b (vendored)

The game's `.srs` code region holds RSA's SSL-C 1.1.0 ("Big Number part of RCOM 1.1.0 06-Mar-2001"), a closed product.
It grew out of Eric Young's public SSLeay, and many of its functions are still SSLeay 0.9.1b's, word for word. Those are
taken from the original source here; they are not decompiled code. What RSA added or rewrote is decompiled, on the same base. `config/decompiled.txt` lists the ones that match.

- **Source:** tag `SSLeay_0_9_1b` of https://github.com/openssl/openssl (the tar.gz GitHub makes of it: 1,454,034 bytes, sha256
  `814dfddbf48b71582761926d06f75d557a8b6f81317025961b26258550fead98`). Only the `.c` files with a matching function and the
  headers they need are here, in SSLeay's own folders. Licence: `COPYRIGHT` (free use and redistribution with the notice).
- **Changed** from the original files (compare with the tag; no code was rewritten):
  - `crypto/bn/bn.h`: 64-bit numbers (`SIXTY_FOUR_BIT_LONG`), what SSLeay's Configure sets for a 64-bit `long`.
  - `crypto/crypto.h`: `Malloc`, `Free`... are RSA's `R_malloc`, `R_free`...
  - RSA's structures have an extra `int` in places (`references_`, `extra_`: X509, X509_NAME, X509_NAME_ENTRY, BN_CTX, BN_MONT_CTX, SSL).
    SSL, SSL_CTX and SSL_SESSION have more of RSA's fields, marked in ssl.h: the cipher and digest of each direction (SSL_CRYPT_STATE), session id
    context, alert callbacks... There is no compression (`NO_COMP`).
  - RSA's numbers for errors and functions (`*_F_*`, `*_R_*`; `ERR_R_*_LIB` is the library + 2048), `NUM_NID`, and `MIN_NODES` in stack.c.
  - The big number part has no error reports (`BNerr` is empty) and `bn_fix_top` is a function, not a macro. `EVP_MAX_IV_LENGTH` is 32.
  - Single functions changed as RSA's instructions show: BUF_MEM_free, EVP_PKEY_save_parameters, EVP_PKEY_cmp_parameters, X509_new,
    X509_NAME_new, X509_NAME_ENTRY_new, X509_NAME_hash, BN_set_word.
  - **Whole files written from retail's code** (each says so at its top): `crypto/os`, `crypto/pk`, `crypto/sslc`, `crypto/sslcert`, `crypto/rsa/rsa_pk.c`,
    `crypto/rsa/rsa_cb.c`, `crypto/dh/dh_meth.c`, `ssl/ssl_feat.c`, `ssl/ssl_glob.c`, `ssl/ssl_pkey.c`; `crypto/asn1/ber.c` and `op.c` (RSA's BER reader and the small interpreter
    that runs its key formats; the `OP_rsa_*` tables are programs for it, kept as numbers), `crypto/bn/bn_me.c`, `bn_bnme.c`, `bn_def.c`, `bn_mword.c`, `bn_estr.c`,
    `bn_mfw.c`, `crypto/r_global.c`, `crypto/bio/sio*.c`, `crypto/evp/m_md5d.c`, `m_sha1d.c`, `crypto/pem/pem_pw.c`, and the headers `pk.h`, `ber.h`, `op.h`, `bn_me.h`, `r_*.h`,
    `sslcert.h`. File names, field names and constants are chosen here unless the game's texts name them. Folder names follow the paths in the game's error texts where
    those give one.
  - **Written from retail's code in SSLeay's files:** `crypto/evp/md_ctx.c` (RSA's functions on EVP_MD_CTX), the three functions of `crypto/evp/digest.c`,
    and in `ssl/ssl_sess.c` the SSL_SESSION_get_/set_time and the functions behind them, marked there.
  - `rsa_sign.c`, `rsa_saos.c`, `dsa_sign.c` and `dsa_vrf.c` hold only RSA's `*_cb` functions; the public ones are in `rsa_pk.c`, `rsa_cb.c` and `dsa_lib.c`.
  - `crypto/rc4/rc4_skey.c`: `RC4_options` returns "rc4(i f)".
  - `#line` directives: RSA's files had other headers and a few lines more or less, and the line number is part of the code.
- **`sys/`:** stand-ins for the C library headers, as for libxml2.
- **Flags** (`config/cflags.txt`): Sony's egcs-based compiler, `ee-gcc2.9-991111 -O2 -G0` (assembled with 2.96's assembler, which fills the delay slot of a plain jump as RSA's did;
  `bn_lib.c` with that of `ee-gcc2.9-991111-01`, which pads short loops: RSA's did both, no package here does; `rc2_cbc.c` is compiled with `-O0`, as every variable read from the stack in retail shows), with `-fno-strict-aliasing` (25 instead of 22
  of the big-number functions match with it), `-DNO_ERR` (error calls without file and line), and `--source-path=` with the paths found in the game's error texts (`./bn/../bn/bn_lib.c`).
- **Names:** the retail symbol table has no file-static names for this library. `config/extra.ld` gives those the matching functions
  use; every address was read from retail's own instructions, and all uses of a name agree.
- A function that is not listed differs from 0.9.1b: RSA changed it. SSLeay's version is then the model to start from.
