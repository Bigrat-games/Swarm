#include "Dungeon.h"

std::vector<Room*> Dungeon::getMap() {
	return mMap;
};

std::vector<Rat*> Dungeon::getParty() {
	return mParty;
};

void Dungeon::setParty(std::vector<Rat*> party) {
	mParty = party;
};

std::string Dungeon::getType() {
	return mType;
};

int Dungeon::getDifficulty() {
	return mDifficulty;
};

void Dungeon::generateMap() {
	std::cout << "Generating dungeon..." << "\n";
	
	for (int i = 0; i < mMap.size(); i++) {
		for (int o = 0; o < mMap.at(i)->enemies.size(); o++) {
			delete mMap.at(i)->enemies.at(o);
			mMap.at(i)->enemies.at(o) = nullptr;
		}


		delete mMap.at(i);
		mMap.at(i) = nullptr;
	}

	mMap.clear();

	

	for (int i = 0; i < 49; i++) {
		mMap.push_back(new Room);
	}

	int starterRoom = rand() % 49;

	mMap.at(starterRoom)->active = true;
	mMap.at(starterRoom)->currRoom = true;

	int amountOfRooms = rand() % 26 + 10;

	Room* iter = mMap.at(starterRoom);
	int index = starterRoom;

	std::vector<Room*> activeRooms;
	activeRooms.push_back(iter);
	int direction = rand() % 4;

	for (int i = 0; i < amountOfRooms; i++) {
		bool canGenerateNorth = true;
		bool canGenerateSouth = true;
		bool canGenerateEast = true;
		bool canGenerateWest = true;


			bool canGenerate = true;
			if ((iter == mMap.at(0) || iter == mMap.at(1) || iter == mMap.at(2) || iter == mMap.at(3) || iter == mMap.at(4) || iter == mMap.at(5) || iter == mMap.at(6)) && direction == 0) {
				canGenerateNorth = false;
			}
			if ((iter == mMap.at(6) || iter == mMap.at(13) || iter == mMap.at(20) || iter == mMap.at(27) || iter == mMap.at(34) || iter == mMap.at(41) || iter == mMap.at(48)) && direction == 1) {
				canGenerateEast = false;
			}
			if ((iter == mMap.at(42) || iter == mMap.at(43) || iter == mMap.at(44) || iter == mMap.at(45) || iter == mMap.at(46) || iter == mMap.at(47) || iter == mMap.at(48)) && direction == 2) {
				canGenerateSouth = false;
			}
			if ((iter == mMap.at(0) || iter == mMap.at(7) || iter == mMap.at(14) || iter == mMap.at(21) || iter == mMap.at(28) || iter == mMap.at(35) || iter == mMap.at(42)) && direction == 3) {
				canGenerateWest = false;
			}
			
			if (!canGenerateNorth && !canGenerateSouth && !canGenerateEast && !canGenerateWest) {
				canGenerate = false;
			}

		for (int o = 0; o < 49; o++) {
			if (iter == mMap.at(o)) {
				index = o;
				break;
			}
		}

		if (canGenerate == true) {
			canGenerate = false;

			if (direction == 0 && canGenerateNorth) {
				if (mMap.at(index - 7)->active == false) {
					mMap.at(index - 7)->active = true;
					activeRooms.push_back(mMap.at(index - 7));
					canGenerate = true;
				}
			}

			else if (direction == 1 && canGenerateEast) {
				if (mMap.at(index + 1)->active == false) {
					mMap.at(index + 1)->active = true;
					activeRooms.push_back(mMap.at(index + 1));
					canGenerate = true;
				}
			}

			else if (direction == 2 && canGenerateSouth) {
				if (mMap.at(index + 7)->active == false) {
					mMap.at(index + 7)->active = true;
					activeRooms.push_back(mMap.at(index + 7));
					canGenerate = true;
				}
			}

			else if (direction == 3 && canGenerateWest) {
				if (mMap.at(index - 1)->active == false) {
					mMap.at(index - 1)->active = true;
					activeRooms.push_back(mMap.at(index - 1));
					canGenerate = true;
				}
			}

			if (canGenerate == false) {
				i--;
			}
		}

		int iterindex = rand() % activeRooms.size();
		iter = activeRooms.at(iterindex);
		direction = rand() % 4;
	}

	while (iter == mMap.at(starterRoom)) {
		iter = mMap.at(rand() % mMap.size());
	}

	iter->bossRoom = true;

};

void Dungeon::displayMap() {
	int index = 0;
	for (int i = 0; i < 7; i++) {
		std::cout << "\t";
		for (int o = 0; o < 7; o++) {
			std::cout << "[  ";
			if (mMap.at(index)->currRoom == true) {
				std::cout << "X";
			}
			else if (mMap.at(index)->bossRoom == true) {
				std::cout << "B";
			}
			else if (mMap.at(index)->active == true) {
				std::cout << "*";
			}
			else {
				std::cout << " ";
			}
			std::cout << "  ]";
			index++;
		}
		std::cout << "\n";
	}
};

bool Dungeon::NavigateDungeon() {

	bool exitDungeon = false;

	Room* iter = mMap.at(0);
	int index = 0;
	for (int i = 0; i < mMap.size(); i++) {
		if (mMap.at(i)->currRoom) {
			iter = mMap.at(i);
			index = i;
			break;
		}
	}

	bool canMoveNorth = true;
	bool canMoveSouth = true;
	bool canMoveEast = true;
	bool canMoveWest = true;

	if ((iter == mMap.at(0) || iter == mMap.at(1) || iter == mMap.at(2) || iter == mMap.at(3) || iter == mMap.at(4) || iter == mMap.at(5) || iter == mMap.at(6))) {
		canMoveNorth = false;
	}
	if ((iter == mMap.at(6) || iter == mMap.at(13) || iter == mMap.at(20) || iter == mMap.at(27) || iter == mMap.at(34) || iter == mMap.at(41) || iter == mMap.at(48))) {
		canMoveEast = false;
	}
	if ((iter == mMap.at(42) || iter == mMap.at(43) || iter == mMap.at(44) || iter == mMap.at(45) || iter == mMap.at(46) || iter == mMap.at(47) || iter == mMap.at(48))) {
		canMoveSouth = false;
	}
	if ((iter == mMap.at(0) || iter == mMap.at(7) || iter == mMap.at(14) || iter == mMap.at(21) || iter == mMap.at(28) || iter == mMap.at(35) || iter == mMap.at(42))) {
		canMoveWest = false;
	}


	if (canMoveNorth == true) {
		if (mMap.at(index - 7)->active == false) {
			canMoveNorth = false;
		}
	}
	if (canMoveEast == true) {
		if (mMap.at(index + 1)->active == false) {
			canMoveEast = false;
		}
	}
	if (canMoveSouth == true) {
		if (mMap.at(index + 7)->active == false) {
			canMoveSouth = false;
		}
	}
	if (canMoveWest == true) {
		if (mMap.at(index - 1)->active == false) {
			canMoveWest = false;
		}
	}


	char input;

	if (canMoveNorth) {
		std::cout << "Enter w to move north.\n";
	}
	else {
		std::cout << "Nothing to the north\n";
	}
	if (canMoveEast) {
		std::cout << "Enter d to move east.\n";
	}
	else {
		std::cout << "Nothing to the east\n";
	}
	if (canMoveSouth) {
		std::cout << "Enter s to move south.\n";
	}
	else {
		std::cout << "Nothing to the south\n";
	}
	if (canMoveWest) {
		std::cout << "Enter a to move west.\n";
	}
	else {
		std::cout << "Nothing to the west\n";
	}

	std::cout << "Enter e to flee the dungeon.\n";

	if (iter->bossRoom) {
		std::cout << "Enter B to delve deeper into the dungeon.\n";
	}

	std::cin >> input;

	bool validInput = false;

	while (validInput == false) {
		if (input == 'w' || input == 'W') {
			if (canMoveNorth) {
				validInput = true;
				iter->currRoom = false;
				iter = mMap.at(index - 7);
				iter->currRoom = true;
				iter->entered = true;
				
			}
			else {
				std::cout << "Can't move north!\n";
				std::cin >> input;
			}
		}
		else if (input == 'd' || input == 'D') {
			if (canMoveEast) {
				validInput = true;
				iter->currRoom = false;
				iter = mMap.at(index + 1);
				iter->currRoom = true;
				iter->entered = true;
				
			}
			else {
				std::cout << "Can't move east!\n";
				std::cin >> input;
			}

		}
		else if (input == 's' || input == 'S') {
			if (canMoveSouth) {
				validInput = true;
				iter->currRoom = false;
				iter = mMap.at(index + 7);
				iter->currRoom = true;
				iter->entered = true;
				
			}
			else {
				std::cout << "Can't move south!\n";
				std::cin >> input;
			}
		}
		else if (input == 'a' || input == 'A') {
			if (canMoveWest) {
				validInput = true;
				iter->currRoom = false;
				iter = mMap.at(index - 1);
				iter->currRoom = true;
				iter->entered = true;
				
			}
			else {
				std::cout << "Can't move West!\n";
				std::cin >> input;
			}
		}

		else if (input == 'b' || input == 'B') {
			if (iter->bossRoom) {
				mDifficulty++;
				generateMap();
				validInput = true;
				
			}
			else {
				std::cout << "This is not the boss room!\n";
				std::cin >> input;
			}
		}

		else if (input == 'e' || input == 'E') {
			exitDungeon = true;
			validInput = true;
		}

		else {
			std::cout << "Invalid input!\n";
			std::cin >> input;
		}
	}

	return exitDungeon;
};

void Dungeon::RunDungeon() {
	bool exit = false;

	Room* currentRoom = mMap.at(0);

	while (exit == false) {
		for (int i = 0; i < mMap.size(); i++) {
			if (mMap.at(i)->currRoom) {
				currentRoom = mMap.at(i);
			}
		}
		displayMap();
		if (currentRoom->enemies.size() > 0) {
			Combat(currentRoom);
			if (mParty.size() == 0) {
				exit = true;
				collectedLoot.clear();
			}
		};

		exit = NavigateDungeon();
		

	}
}

void Dungeon::Combat(Room* room) {

};

void Dungeon::LootRoom(Room* room) {

};