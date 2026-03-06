#ifndef BOARD_HXX
#define BOARD_HXX

#include <iostream>

enum status {
    EMPTY = 0,
    BLUE = 1,
    RED = 2,
};

enum moveType {
    SPREAD = 0,
    JUMP = 1,
};

class Board {
    private:
        unsigned long blue;
        unsigned long red;
    public:
        Board(unsigned long start_blue, unsigned long start_red);

        enum status operator()(int x, int y) const;

        Board& operator=(const Board& other);

        friend std::ostream& operator<<(std::ostream& os, const Board& me);

        bool operator==(const Board& other) const;

        Board& playMove(unsigned long origin, unsigned long destination, enum status whoseMove, enum moveType movetype);

        bool isFinished() const;

        int blueScore() const;

        int redScore() const;
    private:
        Board& playMoveBlue(unsigned long origin, unsigned long destination, enum moveType movetype);

        Board& playMoveRed(unsigned long origin, unsigned long destination, enum moveType movetype);

        Board& playMoveBlueSpread(unsigned long origin, unsigned long destination);
        
        Board& playMoveBlueJump(unsigned long origin, unsigned long destination);

        Board& playMoveRedSpread(unsigned long origin, unsigned long destination);
        
        Board& playMoveRedJump(unsigned long origin, unsigned long destination);
};

#endif
