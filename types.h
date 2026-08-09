#pragma once
#include <stdint.h>

typedef uint8_t ubyte;

typedef enum dex_load_fail_type {
    DEX_LOAD_FAIL_NONE,
    DEX_LOAD_FAIL_MAGIC_INCONSISTENCY
} dex_load_fail_type_e;
