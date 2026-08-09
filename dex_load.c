#include <stdio.h>
#include <string.h>

#include "asmdex.h"

void dex_load(ASM_DEX_t *dex) {
    const dex_format_t * fmt = dex->dex_image;
    char magic_v[8], dex_magic_fmt[8];

    memcpy(magic_v, fmt->dex_file_magic, 8);
    memcpy(dex_magic_fmt, dex_file_magic_a, 8);
    const uint8_t minor=dex_magic_fmt[6]=magic_v[6];
    const uint8_t major=dex_magic_fmt[5]=magic_v[5];
    if (memcmp(magic_v, dex_magic_fmt, 8)!=0) {
        dex->fail_type=DEX_LOAD_FAIL_MAGIC_INCONSISTENCY;
        goto QUIT;
    }
    asprintf(&dex->dex_ver, "0%c%c", major, minor);
    dex->dex_big_e=fmt->endian_constant;

    QUIT:
}