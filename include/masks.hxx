#ifndef MASKS_HXX
#define MASKS_HXX

int getPositionBit(unsigned long n);

unsigned long getSpreadMask(unsigned long center);

unsigned long getJumpMask(unsigned long center);

void printMasks();

#endif
