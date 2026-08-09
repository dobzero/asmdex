#include "leb128.h"

#include <assert.h>
#include <stddef.h>
#include <string.h>



// layout of sleb128 last byte = [bit next][bit signal][... bits of value]
// layout of uleb128 last byte = [bit next][... bits of value]
// layout of uleb128p1 byte [0][all bits 0 when 0xFFFFFFF or all bits 1 when 0 == 0x7F]
typedef enum : uint8_t {
    leb128_u,
    leb128_s=1,
    leb128_u_p1,
} leb128_type_e;

static int leb128_to_int(const uint8_t *leb, const leb128_type_e type) {
    int32_t r=0;
    const uint8_t *leb_e = leb+5;
    for (size_t i=0; i<32 && leb<leb_e; leb++) {
        for (size_t j=0; j<7; j++) {
            r|=((*leb>>j)&1)<<i++;
        }
        const uint8_t more=*leb>>7;
        if (!more) {
            if (type==leb128_s)
                if ((*leb&0x40)==0x40)
                    for (size_t j=i; j<32; j++)
                        r|=1<<j;
            break;
        }
    }
    return r;
}

static void leb128_from_int(uint8_t *leb, int val, const leb128_type_e type) {
    const uint8_t n=val<0;
    for (size_t i=0; i<5 && val!=0; i++) {
        uint8_t byte = val&0x7F; // doesn't extract the msb
        val>>=7;
        if (val) {
            if (!(byte&1<<6))
                byte|=0x80; // more bytes after
        } else {
            if (type==leb128_s&&n)
                byte&=0x7F;
        }
        leb[i]=byte;
        if (!(byte>>7&1))
            break;
    }

}

typedef void (leb128_from_t)(uint8_t *leb, int val);
typedef int (leb128_to_t)(const uint8_t *leb);

int uleb128_to_int(const uint8_t *leb) {
    return leb128_to_int(leb, leb128_u);
}
void uleb128_from_int(uint8_t *leb, const int val) {
    leb128_from_int(leb, val, leb128_u);
}

int sleb128_to_int(const uint8_t *leb) {
    return leb128_to_int(leb, leb128_s);
}
void sleb128_from_int(uint8_t *leb, const int val) {
    leb128_from_int(leb, val, leb128_s);
}

int uleb128p1_to_int(const uint8_t *leb) {
    return leb128_to_int(leb, leb128_u_p1)-1;
}

void uleb128p1_from_int(uint8_t *leb, const int val) {
    leb128_from_int(leb, val+1, leb128_u_p1); // from 0xffffffff to (byte -1) [0]1111111 // 0 means, leb128 of one byte
}

static constexpr uint8_t leb_encoded[4][5]={
    {0}, {1}, {0x7f}, {0x80, 0x7f}
};
// for each leb type sleb128, uleb128 and uleb128p1
static constexpr int leb_decoded[4][3]={
    {0, 0, -1}, {1, 1, 0}, {-1, 127, 126}, {-128, 16256, 16255}
};

static void test_leb_type(leb128_from_t *cbf, leb128_to_t *cbt, uint8_t *values, const size_t i, const size_t l_type, int *_value) {
    memset(values, 0, 5);
    cbf(values, leb_decoded[i][l_type]);
    assert(memcmp(values, &leb_encoded[i], 5)==0);
    *_value=leb_decoded[i][l_type];
    assert(cbt(values)==*_value);
}

void leb128_self_test() {

    uint8_t values[5];
    int _value=0;
    for(size_t i=0; i<4; i++) {
        for (size_t l_type=0; l_type<3; l_type++) {
            switch (l_type) {
                case 0:
                    test_leb_type(sleb128_from_int, sleb128_to_int, values, i, l_type, &_value);

                    break;
                case 1:
                    test_leb_type(uleb128_from_int, uleb128_to_int, values, i, l_type, &_value);
                    break;
                case 2:

                    test_leb_type(uleb128p1_from_int, uleb128p1_to_int, values, i, l_type, &_value);
                    break;
                default:
                    __builtin_unreachable();
            }
            assert(leb_decoded[i][l_type]==_value);
        }
    }
}
