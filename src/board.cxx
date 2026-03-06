#include "board.hxx"
#include "display_cst.h"
#include "masks.hxx"
#include <limits.h>
#include <iostream>

int sum_of_bits(unsigned long n);

Board::Board(unsigned long start_blue, unsigned long start_red): blue(start_blue), red(start_red) {
    if (blue & red) {
        std::cerr << "conflict on blobs in the board" << std::endl;
        exit(1);
    }
};

enum status Board::operator()(int x, int y) const {
    unsigned long mask = ((unsigned long) 1 << (x + y * 8));

    if (mask & blue) {
        return BLUE;
    }

    if (mask & red) {
        return RED;
    }

    return EMPTY;
}

Board& Board::operator=(const Board& other) {
    red = other.red;
    blue = other.blue;
    return *this;
}

bool Board::operator==(const Board& other) const {
    return red == other.red && blue == other.blue;
}

std::ostream& operator<<(std::ostream& os, const Board& me) {
    os << "  0 1 2 3 4 5 6 7" << std::endl;    
    for (int y = 0; y < 8; y++) {
        os << y;
        for (int x = 0; x < 8; x++) {
            enum status localStatus = me(x, y);
            switch (localStatus) {
                case EMPTY:
                    os << DISPLAY_WHITE;
                    break;
                case RED:
                    os << DISPLAY_BRIGHT_RED;
                    break;
                case BLUE:
                    os << DISPLAY_BRIGHT_BLUE;
                    break;
            }
            os << FULL_BLOCK ;
        }
        os << DISPLAY_WHITE << y << std::endl;
    }
    os << "  0 1 2 3 4 5 6 7" << std::endl;   
    return os;
}

Board& Board::playMoveBlueSpread(unsigned long origin, unsigned long destination) {
    if (!(destination & getSpreadMask(origin))) {
        std::cerr << "Problem with the arrival is not next to start point" << std::endl;
        exit(1);
    }
    blue |= destination;
    blue |= red & getSpreadMask(destination);
    red -= red & getSpreadMask(destination);
    return *this;
}

Board& Board::playMoveBlueJump(unsigned long origin, unsigned long destination) {
    if (!(destination & getJumpMask(origin))) {
        std::cerr << "Problem with the arrival is not 1 away from start point" << std::endl;
        exit(1);
    }
    blue -= origin;
    blue |= destination;
    blue |= red & getSpreadMask(destination);
    red -= red & getSpreadMask(destination);
    return *this;
}

Board& Board::playMoveBlue(unsigned long origin, unsigned long destination, enum moveType movetype) {
    if (sum_of_bits(origin) != 1) {
        std::cerr << "Problem with the depart point of given move, more than 1 location selected" << std::endl;
        exit(1);
    }
    if (sum_of_bits(destination) != 1) {
        std::cerr << "Problem with the arrival point of given move, more than 1 location selected" << std::endl;
        exit(1);
    }
    if (!(origin & blue)) {
        std::cerr << "Problem with the depart point of given move, doesn't corespond to a blob" << std::endl;
        exit(1);
    }
    if (destination & blue || destination & red) {
        std::cerr << "Problem with the arrival point of given move, space selected isn't empty" << std::endl;
        exit(1);
    }
    switch (movetype) {
        case SPREAD:
            return playMoveBlueSpread(origin, destination);
        case JUMP: 
            return playMoveBlueJump(origin, destination);
    }
    // doesn't happen
    return *this;
}

Board& Board::playMoveRedSpread(unsigned long origin, unsigned long destination) {
    if (!(destination & getSpreadMask(origin))) {
        std::cerr << "Problem with the arrival is not next to start point" << std::endl;
        exit(1);
    }
    red |= destination;
    red |= blue & getSpreadMask(destination);
    blue -= blue & getSpreadMask(destination);
    return *this;
}

Board& Board::playMoveRedJump(unsigned long origin, unsigned long destination) {
    if (!(destination & getJumpMask(origin))) {
        std::cerr << "Problem with the arrival is not 1 away from start point" << std::endl;
        exit(1);
    }
    red -= origin;
    red |= destination;
    red |= blue & getSpreadMask(destination);
    blue -= blue & getSpreadMask(destination);
    return *this;
}

Board& Board::playMoveRed(unsigned long origin, unsigned long destination, enum moveType movetype) {
    if (sum_of_bits(origin) != 1) {
        std::cerr << "Problem with the depart point of given move, more than 1 location selected" << std::endl;
        exit(1);
    }
    if (sum_of_bits(destination) != 1) {
        std::cerr << "Problem with the arrival point of given move, more than 1 location selected" << std::endl;
        exit(1);
    }
    if (!(origin & red)) {
        std::cerr << "Problem with the depart point of given move, doesn't corespond to a blob" << std::endl;
        exit(1);
    }
    if (destination & blue || destination & red) {
        std::cerr << "Problem with the arrival point of given move, space selected isn't empty" << std::endl;
        exit(1);
    }
    switch (movetype) {
        case SPREAD:
            return playMoveRedSpread(origin, destination);
        case JUMP: 
            return playMoveRedJump(origin, destination);
    }
    // doesn't happen
    return *this;
}

Board& Board::playMove(unsigned long origin, unsigned long destination, enum status whoseMove, enum moveType movetype) {
    switch (whoseMove) {
        case BLUE:
            return playMoveBlue(origin, destination, movetype);
        case RED:
            return playMoveRed(origin, destination, movetype);
        case EMPTY:
            std::cerr << "Move made by a non player" << std::endl;
            exit(1);
    }
    //doesn't happen
    return *this;
}

bool Board::isFinished() const {
    if (!blue) {
        return true;
    }
    
    if (!red) {
        return true;
    }

    if ((blue | red) == ULLONG_MAX) {
        return true;
    }

    return false;
}

int sum_of_bits(unsigned long n) {
    // Taken from : https://stackoverflow.com/questions/77063536/exercise-about-counting-1-bits-in-an-integer-in-c
    // thank you Luis Colorado for your wizardery
    n = ((n & 0xaaaaaaaaaaaaaaaaULL) >>  1) + (n & 0x5555555555555555ULL);
    n = ((n & 0xccccccccccccccccULL) >>  2) + (n & 0x3333333333333333ULL);
    n = ((n & 0xf0f0f0f0f0f0f0f0ULL) >>  4) + (n & 0x0f0f0f0f0f0f0f0fULL);
    n = ((n & 0xff00ff00ff00ff00ULL) >>  8) + (n & 0x00ff00ff00ff00ffULL);
    n = ((n & 0xffff0000ffff0000ULL) >> 16) + (n & 0x0000ffff0000ffffULL);
    n = ((n & 0xffffffff00000000ULL) >> 32) + (n & 0x00000000ffffffffULL);
    return n;
}

int Board::blueScore() const {
    return sum_of_bits(blue);
}

int Board::redScore() const {
    return sum_of_bits(red);
}
