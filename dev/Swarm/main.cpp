
#include "Homebase.h"
#include <iostream>

int main()
{
    Homebase thegame;

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    while (thegame.getEnd() == false) {
        thegame.manageBase();
    }
    
    thegame.generateDungeon();
    thegame.nextFloor();
    thegame.nextFloor();
    thegame.nextFloor();
    thegame.nextFloor();
    thegame.nextFloor();
    thegame.nextFloor();
}

