#pragma once
#include <stdint.h>

#include "types.h"

int uleb128_to_int(const uint8_t *leb);
void uleb128_from_int(uint8_t *leb, int val);

int sleb128_to_int(const uint8_t *leb);
void sleb128_from_int(uint8_t *leb, int val);

typedef ubyte uleb128p1;
int uleb128p1_to_int(const uint8_t *leb);
void uleb128p1_from_int(uint8_t *leb, int val);
void leb128_self_test();