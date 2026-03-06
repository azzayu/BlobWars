#include "masks.hxx"
#include <iostream>
#include "display_cst.h"

const unsigned long ONE = 1;

const unsigned long spreadMasks[64] = {
    0x302,
    0x705,
    0xe0a,
    0x1c14,
    0x3828,
    0x7050,
    0xe0a0,
    0xc040,
    0x30203,
    0x70507,
    0xe0a0e,
    0x1c141c,
    0x382838,
    0x705070,
    0xe0a0e0,
    0xc040c0,
    0x3020300,
    0x7050700,
    0xe0a0e00,
    0x1c141c00,
    0x38283800,
    0x70507000,
    0xe0a0e000,
    0xc040c000,
    0x302030000,
    0x705070000,
    0xe0a0e0000,
    0x1c141c0000,
    0x3828380000,
    0x7050700000,
    0xe0a0e00000,
    0xc040c00000,
    0x30203000000,
    0x70507000000,
    0xe0a0e000000,
    0x1c141c000000,
    0x382838000000,
    0x705070000000,
    0xe0a0e0000000,
    0xc040c0000000,
    0x3020300000000,
    0x7050700000000,
    0xe0a0e00000000,
    0x1c141c00000000,
    0x38283800000000,
    0x70507000000000,
    0xe0a0e000000000,
    0xc040c000000000,
    0x302030000000000,
    0x705070000000000,
    0xe0a0e0000000000,
    0x1c141c0000000000,
    0x3828380000000000,
    0x7050700000000000,
    0xe0a0e00000000000,
    0xc040c00000000000,
    0x203000000000000,
    0x507000000000000,
    0xa0e000000000000,
    0x141c000000000000,
    0x2838000000000000,
    0x5070000000000000,
    0xa0e0000000000000,
    0x40c0000000000000
};

const unsigned long jumpMasks[64] = {
    0x70404,
    0xf0808,
    0x1f1111,
    0x3e2222,
    0x7c4444,
    0xf88888,
    0xf01010,
    0xe02020,
    0x7040404,
    0xf080808,
    0x1f111111,
    0x3e222222,
    0x7c444444,
    0xf8888888,
    0xf0101010,
    0xe0202020,
    0x704040407,
    0xf0808080f,
    0x1f1111111f,
    0x3e2222223e,
    0x7c4444447c,
    0xf8888888f8,
    0xf0101010f0,
    0xe0202020e0,
    0x70404040700,
    0xf0808080f00,
    0x1f1111111f00,
    0x3e2222223e00,
    0x7c4444447c00,
    0xf8888888f800,
    0xf0101010f000,
    0xe0202020e000,
    0x7040404070000,
    0xf0808080f0000,
    0x1f1111111f0000,
    0x3e2222223e0000,
    0x7c4444447c0000,
    0xf8888888f80000,
    0xf0101010f00000,
    0xe0202020e00000,
    0x704040407000000,
    0xf0808080f000000,
    0x1f1111111f000000,
    0x3e2222223e000000,
    0x7c4444447c000000,
    0xf8888888f8000000,
    0xf0101010f0000000,
    0xe0202020e0000000,
    0x404040700000000,
    0x808080f00000000,
    0x1111111f00000000,
    0x2222223e00000000,
    0x4444447c00000000,
    0x888888f800000000,
    0x101010f000000000,
    0x202020e000000000,
    0x404070000000000,
    0x8080f0000000000,
    0x11111f0000000000,
    0x22223e0000000000,
    0x44447c0000000000,
    0x8888f80000000000,
    0x1010f00000000000,
    0x2020e00000000000
};

int getPositionBit(unsigned long n) {
    int pos = -1;
    if (n & 0xffffffff00000000ULL) {
        pos += 32;
        n >>= 32;
    }
    if (n & 0x00000000ffff0000ULL) {
        pos += 16;
        n >>= 16;
    }
    if (n & 0x000000000000ff00ULL) {
        pos += 8;
        n >>= 8;
    }
    if (n & 0x00000000000000f0ULL) {
        pos += 4;
        n >>= 4;
    }
    if (n & 0xffffffff0000000cULL) {
        pos += 2;
        n >>= 2;
    }
    pos += n;
    return pos;
}

unsigned long getSpreadMask(unsigned long center) {
    return spreadMasks[getPositionBit(center)];
}

unsigned long getJumpMask(unsigned long center) {
    return jumpMasks[getPositionBit(center)];
}

void printMasks() {
    for (int i = 0; i < 64; i++) {
        for (int y = 0; y < 8; y++) {
            for (int x = 0; x < 8; x++) {
                unsigned long mask = ONE << (x + y * 8);
                unsigned long current_mask = spreadMasks[i] & mask;
                if (current_mask) {
                    std::cout << FULL_BLOCK;
                } else {
                    std::cout << HALF_BLOCK;
                }
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }
    for (int i = 0; i < 64; i++) {
        for (int y = 0; y < 8; y++) {
            for (int x = 0; x < 8; x++) {
                unsigned long mask = ONE << (x + y * 8);
                unsigned long current_mask = jumpMasks[i] & mask;
                if (current_mask) {
                    std::cout << FULL_BLOCK;
                } else {
                    std::cout << HALF_BLOCK;
                }
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }
}
