#include "../asmdex.h"
#include "../leb128.h"
int main() {
    leb128_self_test();

    ASM_DEX_t *classes=dex_open("classes.dex");
    dex_load(classes);
    dex_close(classes);
}