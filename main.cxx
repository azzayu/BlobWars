#include "board.hxx"
#include "masks.hxx"
#include <iostream>
#include <limits.h>
#include "display_cst.h"

const unsigned long ONE = 1;

void printBoardWithOrigin(Board b, unsigned long origin) {
    std::cout << "  0 1 2 3 4 5 6 7" << std::endl;    
    for (int y = 0; y < 8; y++) {
        std::cout << y;
        for (int x = 0; x < 8; x++) {
            enum status localStatus = b(x, y);
            unsigned long possible_mask = getSpreadMask(origin) | getJumpMask(origin);
            switch (localStatus) {
                case EMPTY:
                    if (possible_mask & ONE << (x + y * 8)) {
                        std::cout << DISPLAY_BRIGHT_BLACK;
                    } else {
                        std::cout << DISPLAY_WHITE;
                    }
                    break;
                    break;
                case RED:
                    if (origin & ONE << (x + y * 8)) {
                        std::cout << DISPLAY_RED;
                    } else {
                        std::cout << DISPLAY_BRIGHT_RED;
                    }
                    break;
                case BLUE:
                    if (origin & ONE << (x + y * 8)) {
                        std::cout << DISPLAY_BLUE;
                    } else {
                        std::cout << DISPLAY_BRIGHT_BLUE;
                    }
                    break;
            }
            std::cout << FULL_BLOCK ;
        }
        std::cout << DISPLAY_WHITE << y << std::endl;
    }
    std::cout << "  0 1 2 3 4 5 6 7" << std::endl;  
}

void printMask(unsigned long mask) {
    std::cout << "  0 1 2 3 4 5 6 7" << std::endl;    
    for (int y = 0; y < 8; y++) {
        std::cout << y;
        for (int x = 0; x < 8; x++) {
            if (mask & ONE << (x + y * 8)) {
                std::cout << DISPLAY_BRIGHT_MAGENTA;
            } else {
                std::cout << DISPLAY_WHITE;
            }
            std::cout << FULL_BLOCK ;
        }
        std::cout << DISPLAY_WHITE << y << std::endl;
    }
    std::cout << "  0 1 2 3 4 5 6 7" << std::endl;  
}

void playGame() {
    Board b(ONE + (ONE << 56), 128 + (ONE << 63));
    int turn = 0;
    while(!b.isFinished()) {
        int originx, originy;
        int destinationx, destinationy;
        unsigned long origin, destination;
        bool originValid = false;
        bool destinationValid = false;
        enum moveType movetype;
        std::cout << b;
        std::cout << "Which blob to spread/move" << std::endl;
        while (!originValid) {  
            std::cout << "x : ";
            std::cin >> originx;
            std::cout << "y : ";
            std::cin >> originy;
            if (0 <= originx && originx < 8 && 0 <= originy && originy < 8) {
                if (turn % 2) {
                    if (b(originx, originy) == RED) {
                        originValid = true;
                    }
                } else if (b(originx, originy) == BLUE) {
                    originValid = true;
                } 
            }
        }
        origin = ONE << (originx + originy * 8);
        printBoardWithOrigin(b, origin);
        std::cout << "Where to spread/move it" << std::endl;
        while (!destinationValid) {
            std::cout << "x : ";
            std::cin >> destinationx;
            std::cout << "y : ";
            std::cin >> destinationy;
            if (0 <= destinationx && destinationx < 8 && 0 <= destinationy && destinationy < 8) {
                destination = (ONE << (destinationx + destinationy * 8));
                if (b(destinationx, destinationy) == EMPTY) {
                    if (destination & getSpreadMask(origin)) {
                        destinationValid = true;
                        movetype = SPREAD;
                    }
                    if (destination & getJumpMask(origin)) {
                        destinationValid = true;
                        movetype = JUMP;
                    }
                }
            }
        }
        if (turn % 2) {
            b.playMove(origin, destination, RED, movetype);
        } else {
            b.playMove(origin, destination, BLUE, movetype);
        }
        turn++;
    }
    std::cout << b;
    int blueScore = b.blueScore();
    int redScore = b.redScore();
    if (blueScore > redScore) {
        std::cout << "BLUE WINS!!" << std::endl;
    } else if (redScore < blueScore) {
        std::cout << "RED WINS!!" << std::endl;
    } else {
        std::cout << "It's a draw." << std::endl;
    }
}

int main() {
    playGame();
}
