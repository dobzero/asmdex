#pragma once

#include <stddef.h>

#include "types.h"
// https://source.android.com/docs/core/runtime/dex-format?hl=pt-br
extern const ubyte dex_file_magic_a[8];

#pragma pack(push, 1)
typedef enum dex_endian_constant : uint8_t {
    DEX_ENDIANNESS_LITTLE, // ENDIAN_CONSTANT
    DEX_ENDIANNESS_BIG, // REVERSE_ENDIAN_CONSTANT
} dex_endian_constant_e;

typedef struct dex_format {
    ubyte dex_file_magic[8];
    dex_endian_constant_e endian_constant;
} dex_format_t;
#pragma pack(pop)

typedef struct asm_dex {
    void *dex_image;
    size_t dex_i_size; // dex_image size

    char *dex_ver;
    bool dex_big_e; // dex is in big endian format

    dex_load_fail_type_e fail_type;
} ASM_DEX_t;

ASM_DEX_t * dex_open(const char * filename);

void dex_load(ASM_DEX_t *);

void dex_close(ASM_DEX_t * dex);

