#include "asmdex.h"

#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

const ubyte dex_file_magic_a[8]={
    0x64, 0x65, 0x78, 0x0a, 0x30, '?', '?', 0x0
};

ASM_DEX_t * dex_open(const char *filename) {
    const int dex_fd=open(filename, O_RDONLY);
    if (dex_fd==-1)
        return nullptr;
    ASM_DEX_t * dex=calloc(1,sizeof(ASM_DEX_t));

    struct stat s;
    fstat(dex_fd, &s);
    dex->dex_image=mmap(nullptr, s.st_size, PROT_READ, MAP_PRIVATE, dex_fd, 0);
    dex->dex_i_size=s.st_size;

    char dex_image_name[255];
    if (strrchr(filename, '/'))
        strcpy(dex_image_name, strrchr(filename, '/') + 1);
    else strcpy(dex_image_name, filename);

    // prctl(PR_SET_VMA, dex->dex_image, dex->dex_i_size, dex_image_name);

    close(dex_fd);

    return dex;
}

void dex_close(ASM_DEX_t *dex) {
    if(dex->dex_image)
            munmap(dex->dex_image, dex->dex_i_size);
    if (dex->dex_ver) free(dex->dex_ver);
    free(dex);
}



