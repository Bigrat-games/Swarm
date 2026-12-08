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
	mMap.at(starterRoom)->entered == true;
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
			else if (mMap.at(index)->bossRoom && mMap.at(index)->entered) {
				std::cout << "B";
			}
			else if (mMap.at(index)->active && mMap.at(index)->entered) {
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
	generateMap();
	Room* currentRoom = mMap.at(0);

	while (exit == false) {
		for (int i = 0; i < mMap.size(); i++) {
			if (mMap.at(i)->currRoom) {
				currentRoom = mMap.at(i);
			}
		}
		system("cls");
		std::cout << "\n\n";
		displayMap();
		if (currentRoom->enemies.size() > 0) {
			Combat(currentRoom);
			if (mParty.size() == 0) {
				exit = true;
				collectedLoot.clear();
			}
		};
		if (exit == true) {
			break;
		}
		exit = NavigateDungeon();
		

	}
}

void Dungeon::Combat(Room* room) {
	while (mParty.size() > 0 && room->enemies.size() > 0) {

		bool moved = false;
		while (moved == false) {
		std::cout << "1. Have your archers loose their arrows!\n";
		std::cout << "2. Have your flamethrowers burn it down!\n";
		std::cout << "3. Have your warriors go wild!\n";
		std::cout << "4. Have your shieldbearers hold the line!\n\n";

		int choice = inputCheck(4);



			if (choice == 1) {
				std::cout << "1. Focus fire.\n";
				std::cout << "2. Scattershot\n";
				std::cout << "3. Pick a different unit.\n\n";

				int archerAttack = inputCheck(3);

				if (archerAttack == 1) {
					FocusFire(room);
					moved = true;
				}
				if (archerAttack == 2) {
					Scattershot(room);
					moved = true;
				}
			}




			if (choice == 2) {
				std::cout << "1. Light em up!\n";
				std::cout << "2. Light the arrows!\n";
				std::cout << "3. Pick a different unit.\n\n";

				int throwerAttack = inputCheck(3);

				if (throwerAttack == 1) {
					LightEmUp(room);
					moved = true;
				}
				if (throwerAttack == 2) {
					LightArrows(room);
					moved = true;
				}
			}





		}
	}
};

void Dungeon::LootRoom(Room* room) {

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

void Dungeon::Scattershot(Room* room) {
	int archernum = 0;
	int damage = 0;
	int flamedamage = 0;


	if (room->arrowsLit) {
		for (int i = 0; i < mParty.size(); i++) {
			if (mParty.at(i)->getSpecialization() == "Flamethrower") {
				int flamedamage = mParty.at(i)->getDamage();
			}
		}
	}

	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i)->getSpecialization() == "Archer") {
			int damage = mParty.at(i)->getDamage();
			archernum++;
		}
	}

	if (room->arrowsLit) {
		damage = damage + flamedamage;
	}

	for (int d = 0; d < archernum; d++) {
		int target = rand() % room->enemies.size() + 1;
		if (target = room->enemies.size()) {
			std::cout << "Miss!";
		}
		else {
			room->enemies.at(target)->takeDamage(damage);
			std::cout << room->enemies.at(target)->getName() << " took " << damage << " damage!\n";
			if (room->enemies.at(target)->getDead()) {
				std::cout << room->enemies.at(target)->getName() << " is dead!\n";
			}
		}
	}
};

void Dungeon::FocusFire(Room* room) {
	int damage = 0;
	int flamedamage = 0;

	if (room->arrowsLit) {
		for (int i = 0; i < mParty.size(); i++) {
			if (mParty.at(i)->getSpecialization() == "Flamethrower") {
				int flamedamage = mParty.at(i)->getDamage();
			}
		}
	}


	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i)->getSpecialization() == "Archer") {
			int damage = damage + mParty.at(i)->getDamage();
			if (room->arrowsLit) {
				damage = damage + flamedamage;
			}
		}
	}

	std::cout << "Choose the enemy to focus.\n\n";

	for (int o = 0; o < room->enemies.size(); o++) {
		std::cout << o + 1 << ". " << room->enemies.at(o)->getName() << "\n";
	}

	int choice = inputCheck(room->enemies.size());

	room->enemies.at(choice - 1)->takeDamage(damage);
	std::cout << room->enemies.at(choice - 1)->getName() << " took " << damage << " damage!\n";
	if (room->enemies.at(choice - 1)->getDead()) {
		std::cout << room->enemies.at(choice - 1)->getName() << " is dead!\n";
	}

};

void Dungeon::LightEmUp(Room* room) {
	int damage = 0;
	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i)->getSpecialization() == "Flamethrower") {
			int damage = mParty.at(i)->getDamage();
		}
	}

	damage = damage / room->enemies.size();

	std::cout << "All enemies took " << damage << " damage!\n";

	for (int o = 0; o < room->enemies.size(); o++) {
		room->enemies.at(o)->takeDamage(damage);
		if (room->enemies.at(o)->getDead()) {
			std::cout << room->enemies.at(o)->getName() << " is dead!\n";
		}
	}
}

void Dungeon::LightArrows(Room* room) {
	room->arrowsLit = true;
}

void Dungeon::offWithTheirHead(Room* room) {
	int damage = 0;
	int warriornum = 0;
	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i)->getSpecialization() == "Warrior") {
			int damage = mParty.at(i)->getDamage();
			warriornum++;
		}
	}

	int highhealth = 0;
	int index = -1;


	while (warriornum > 0) {
		for (int o = 0; o < room->enemies.size(); o++) {
			if (room->enemies.at(o)->getFlying() == false && room->enemies.at(o)->getEnemyHealth() > highhealth) {
				highhealth = room->enemies.at(o)->getEnemyHealth();
				index = o;
			}
		}

		while (room->enemies.at(index)->getDead() == false) {
			room->enemies.at(index)->takeDamage(damage);
			warriornum--;
			if (warriornum == 0) {
				break;
			}
		}
	}

};

void Dungeon::WarCry(Room* room) {
	room->warCry = true;
};