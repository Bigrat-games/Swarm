
#include "Homebase.h"
#include <iostream>

int main()
{
    Homebase thegame;

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    thegame.generateDungeon();
    thegame.nextFloor();
    thegame.nextFloor();
    thegame.nextFloor();
    thegame.nextFloor();
    thegame.nextFloor();
}

