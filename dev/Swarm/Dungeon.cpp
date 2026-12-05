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


		for (int o = 0; o < mMap.at(i)->rats.size(); o++) {
			delete mMap.at(i)->rats.at(o);
			mMap.at(i)->rats.at(o) = nullptr;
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
	mMap.at(starterRoom)->rats = mParty;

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
		iter == mMap.at(rand() % mMap.size());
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

int Dungeon::inputCheck(int num) {
	std::cout << "Make your choice: ";

	std::string input;

	std::cin >> input;
	size_t intSize;
	while (true) {
		try {
			
			int choice = std::stoi(input, &intSize);

			if (intSize != input.length()) {
				throw std::invalid_argument("Improper characters");
				return false;
			}

			if (choice <= 0 || choice > num) {
				throw std::out_of_range("Choice was out of range");
			}

			return choice;

		}

		catch (const std::invalid_argument&) {
			std::cout << "Invalid input. Please enter an integer.\n";
			std::cin >> input;
			int choice = std::stoi(input, &intSize);
		}

		catch (const std::out_of_range&) {
			std::cout << "Invalid integer. Please consult your options.\n";
			std::cin >> input;
			int choice = std::stoi(input, &intSize);
		}
	}
}