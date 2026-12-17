#include "Dungeon.h"

std::vector<Room*> Dungeon::getMap() {
	return mMap;
};

std::vector<Rat> Dungeon::getParty() {
	return mParty;
};

void Dungeon::setParty(std::vector<Rat> party) {
	mParty = party;
};

void Dungeon::AddToParty(Rat rat) {
	mParty.push_back(rat);
}

std::string Dungeon::getType() {
	return mType;
};

int Dungeon::getDifficulty() {
	return mDifficulty;
};

void Dungeon::setDifficulty(int diff) {
	mDifficulty = diff;
};

void Dungeon::generateMap() {
	std::cout << "Generating dungeon..." << "\n";
	
	for (int i = 0; i < mMap.size(); i++) {
		mMap.at(i)->enemies.clear();
		delete mMap.at(i);
		mMap.at(i) = nullptr;
	}

	mMap.clear();

	

	for (int i = 0; i < 49; i++) {
		mMap.push_back(new Room);
	}

	int starterRoom = rand() % 49;

	mMap.at(starterRoom)->active = true;
	mMap.at(starterRoom)->entered = true;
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
		iter = activeRooms.at(rand() % activeRooms.size());
	}

	iter->bossRoom = true;

	GenerateEnemies();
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
	CountParty();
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

	std::cout << "Enter g to count your loot.\n";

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
				nextFloor();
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

		else if (input == 'g' || input == 'G') {
				validInput = true;
				CountLoot(collectedLoot);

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
	CountLoot(collectedLoot);
}

void Dungeon::setType(std::string type) {
	mType = type;
}

void Dungeon::Combat(Room* room) {

	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getSpecialization() == "Shieldbearer") {
			if (mParty.at(i).getHealth() > mParty.at(i).getDamage() * 20) {
				mParty.at(i).setHealth(mParty.at(i).getDamage() * 20);
			}
		}
	}


	while (mParty.size() > 0 && room->enemies.size() > 0) {


		DisplayEnemies(room);
		bool moved = false;
		while (moved == false) {
			CountParty();
		std::cout << "\n1. Have your archers loose their arrows!\n";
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



			if (choice == 3) {
				std::cout << "1. Off with their heads!\n";
				if (room->warCry) {
					std::cout << "Your warriors have already rallied the troops!\n";
				}
				else {
					std::cout << "2. Let out a fearsome war cry!\n";
				}
				std::cout << "3. Pick a different unit.\n\n";

				int warriorAttack = inputCheck(3);

				if (warriorAttack == 1) {
					offWithTheirHead(room);
					moved = true;
				}
				if (room->warCry == false) {
					if (warriorAttack == 2) {
						WarCry(room);
						moved = true;
					}
				}
			}


			if (choice == 4) {
				std::cout << "1. Shield bash!\n";
				if (room->shieldsRaised) {
					std::cout << "Your shieldbearers are already blocking the enemy!\n";
				}
				else {
					std::cout << "2. Hold the line!\n";
				}
				std::cout << "3. Pick a different unit.\n\n";

				int shieldAttack = inputCheck(3);

				if (shieldAttack == 1) {
					ShieldBash(room);
					moved = true;
				}
				if (room->shieldsRaised == false) {
					if (shieldAttack == 2) {
						RaiseShields(room);
						moved = true;
					}
				}
			}
		}

		EnemyDeadCheck(room);

		for (int e = 0; e < room->enemies.size(); e++) {
			std::vector<Rat*> shieldRats;
			for (int i = 0; i < mParty.size(); i++) {
				if (mParty.at(i).getSpecialization() == "Shieldbearer") {
					shieldRats.push_back(&mParty.at(i));
				}
			}

			if (room->enemies.at(e).getStunned() == false) {
				if (room->shieldsRaised) {
					int targetNum = rand() % shieldRats.size();

					if (room->enemies.at(e).getCleave()) {
						int damagenum = room->enemies.at(e).getEnemyDamage();
						while (damagenum > 0) {
							shieldRats.at(targetNum)->TakeDamage(damagenum);
							damagenum = damagenum - shieldRats.at(targetNum)->getHealth();
							RatDeadCheck();
							int targetNum = rand() % shieldRats.size();
						}
					}
					else {
						shieldRats.at(targetNum)->TakeDamage(room->enemies.at(e).getEnemyDamage());
					}
				}

				else {
					int targetNum = rand() % mParty.size();

					if (room->enemies.at(e).getCleave()) {
						int damagenum = room->enemies.at(e).getEnemyDamage();
						int healthoffset = 0;
						while (damagenum > 0 && mParty.size() > 0) {
							healthoffset = mParty.at(targetNum).getHealth();
							mParty.at(targetNum).TakeDamage(damagenum);
							damagenum = damagenum - healthoffset;
							RatDeadCheck();
							if (mParty.size() == 0) { break; }
							targetNum = rand() % mParty.size();
						}
					}
					else {
						mParty.at(targetNum).TakeDamage(room->enemies.at(e).getEnemyDamage());
					}
				}
			}

			else {
				room->enemies.at(e).StunTimer();
			}
		}

		RatDeadCheck();
	}

	if (mParty.size() == 0) {
		std::cout << "PARTY WIPE!!!\n\n";
	}
	else if (room->enemies.size() >= 0) {
		std::cout << "Another victory!\n\n";
		LootRoom(room);
	}


};

void Dungeon::LootRoom(Room* room) {
	for (int i = 0; i < room->lootVec.size(); i++) {
		collectedLoot.push_back(room->lootVec.at(i));
	}
};

int Dungeon::inputCheck(int num) {
	std::cout << "Make your choice: ";

	std::string input;

	size_t intSize;
	while (true) {
		try {
			std::cin >> input;
			int choice = std::stoi(input, &intSize);

			if (intSize != input.length()) {
				throw std::invalid_argument("Improper characters");
			}

			if (choice <= 0 || choice > num) {
				throw std::out_of_range("Choice was out of range");
			}

			return choice;

		}

		catch (const std::invalid_argument&) {
			std::cout << "Invalid input. Please enter an integer.\n";
		}

		catch (const std::out_of_range&) {
			std::cout << "Invalid integer. Please consult your options.\n";
		}
	}
}

void Dungeon::Scattershot(Room* room) {
	int archernum = 0;
	int damage = 0;
	int flamedamage = 0;


	if (room->arrowsLit) {
		for (int i = 0; i < mParty.size(); i++) {
			if (mParty.at(i).getSpecialization() == "Flamethrower") {
				flamedamage = mParty.at(i).getDamage();
			}
		}
	}

	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getSpecialization() == "Archer") {
			damage = mParty.at(i).getDamage();
			archernum++;
		}
	}

	if (room->arrowsLit) {
		damage = damage + flamedamage;
	}

	int target = 0;

	for (int d = 0; d < archernum; d++) {
		target = rand() % (room->enemies.size() + 1);
		if (room->enemies.size() != 0) {
			if (target == room->enemies.size()) {
				std::cout << "Miss!\n";
			}
			else {
				room->enemies.at(target).takeDamage(damage);
				EnemyDeadCheck(room);
			}
		}
	}
};

void Dungeon::FocusFire(Room* room) {
	int damage = 0;
	int flamedamage = 0;
	int warcrydamage = 0;

	if (room->arrowsLit) {
		for (int i = 0; i < mParty.size(); i++) {
			if (mParty.at(i).getSpecialization() == "Flamethrower") {
				flamedamage = mParty.at(i).getDamage();
			}
		}
	}

	if (room->warCry) {
		for (int i = 0; i < mParty.size(); i++) {
			if (mParty.at(i).getSpecialization() == "Warrior") {
				warcrydamage = (mParty.at(i).getDamage() / 3);
			}
		}
	}


	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getSpecialization() == "Archer") {
			damage = damage + warcrydamage + flamedamage + mParty.at(i).getDamage();
		}
	}

	std::cout << "Choose the enemy to focus.\n\n";

	for (int o = 0; o < room->enemies.size(); o++) {
		std::cout << o + 1 << ". " << room->enemies.at(o).getName() << "\n";
	}

	int choice = inputCheck(room->enemies.size());

	room->enemies.at(choice - 1).takeDamage(damage);

};

void Dungeon::LightEmUp(Room* room) {
	int damage = 0;
	int warcrydamage = 0;

	if (room->warCry) {
		for (int i = 0; i < mParty.size(); i++) {
			if (mParty.at(i).getSpecialization() == "Warrior") {
				warcrydamage = mParty.at(i).getDamage() / 3;
			}
		}
	}

	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getSpecialization() == "Flamethrower") {
			damage = damage + warcrydamage + mParty.at(i).getDamage();
		}
	}

	damage = damage / room->enemies.size();

	if (damage < 1) {
		damage = 1;
	}

	std::cout << "All enemies took " << damage << " damage!\n";

	for (int o = 0; o < room->enemies.size(); o++) {
		room->enemies.at(o).takeDamage(damage);
	}
}

void Dungeon::LightArrows(Room* room) {
	room->arrowsLit = true;
}

void Dungeon::offWithTheirHead(Room* room) {
	int damage = 0;
	int warriornum = 0;
	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getSpecialization() == "Warrior") {
			damage = mParty.at(i).getDamage();
			warriornum++;
		}
	}

	int highhealth = 0;
	int index = -1;


	while (warriornum > 0 && room->enemies.size() > 0) {
		index = -1;
		highhealth = 0;

		for (int o = 0; o < room->enemies.size(); o++) {
			if (room->enemies.at(o).getFlying() == false && room->enemies.at(o).getEnemyHealth() > highhealth) {
				highhealth = room->enemies.at(o).getEnemyHealth();
				index = o;
			}
		}

		if (index != -1) {
			while (room->enemies.at(index).getDead() == false && warriornum > 0) {
				room->enemies.at(index).takeDamage(damage);
				warriornum--;
			}
		}
		else {
			break;
		}

		EnemyDeadCheck(room);
	}

};

void Dungeon::WarCry(Room* room) {
	room->warCry = true;
	int warriornum = 0;
	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getSpecialization() == "Warrior") {
			warriornum++;
		}
	}

	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getSpecialization() == "Shieldbearer") {
			mParty.at(i).setHealth(mParty.at(i).getHealth() + warriornum);
		}
	}

};

void Dungeon::RaiseShields(Room* room) {
	room->shieldsRaised = true;
};

void Dungeon::ShieldBash(Room* room) {
	int damage = 0;
	int bashnum = 0;
	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getSpecialization() == "Shieldbearer") {
			damage =+ mParty.at(i).getDamage();
		}
	}

	bashnum = damage * 5;

	std::cout << "Choose the enemy to bash.\n\n";

	for (int o = 0; o < room->enemies.size(); o++) {
		std::cout << o + 1 << ". " << room->enemies.at(o).getName() << "\n";
	}

	int choice = inputCheck(room->enemies.size());

	room->enemies.at(choice - 1).takeDamage(damage);
	std::cout << room->enemies.at(choice - 1).getName() << " took " << damage << " damage!\n";
	if (room->enemies.at(choice - 1).getDead()) {
		std::cout << room->enemies.at(choice - 1).getName() << " is dead!\n";
	}

	else {
		int bashchance = (rand() % 101) + room->enemies.at(choice-1).getStunres();

		if (bashnum > bashchance) {
			room->enemies.at(choice - 1).Stunned();
			std::cout << room->enemies.at(choice - 1).getName() << " is stunned!\n";
		}
		else {
			std::cout << "Stun failed!\n";
		}
	}
};

void Dungeon::RatDeadCheck() {
	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getDead()) {
			mParty.erase(mParty.begin() + i);
			i--;
		}
	}
};

void Dungeon::EnemyDeadCheck(Room* room) {
	int i = 0;
	while (i < room->enemies.size()) {
		if (room->enemies.at(i).getDead()) {
			room->enemies.erase(room->enemies.begin() + i);
				i--;
		}
		i++;
	}
};

void Dungeon::CountParty() {
	int archernum = 0;
	int throwernum = 0;
	int warriornum = 0;
	int shieldnum = 0;


	for (int i = 0; i < mParty.size(); i++) {
		if (mParty.at(i).getSpecialization() == "Archer") {
			archernum++;
		}
		else if (mParty.at(i).getSpecialization() == "Flamethrower") {
			throwernum++;
		}
		else if (mParty.at(i).getSpecialization() == "Warrior") {
			warriornum++;
		}
		else if (mParty.at(i).getSpecialization() == "Shieldbearer") {
			shieldnum++;
		}
	}

	std::cout << "You have " << archernum << " archers\n";
	std::cout << "You have " << throwernum << " flamethrowers\n";
	std::cout << "You have " << warriornum << " warriors\n";
	std::cout << "You have " << shieldnum << " shieldbearers\n";
}

void Dungeon::GenerateEnemies() {
	int spawns = 100 * mDifficulty;
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	int enemynum = 0;

	while (spawns > 0) {
		Room* currRoom = mMap.at(rand() % mMap.size());
		while (currRoom->active == false) {
			currRoom = mMap.at(rand() % mMap.size());
		}
		enemynum = rand() % 7;
		
		if (mType == "Warrens") {

			if (spawns >= 10 && enemynum == 6) {
				currRoom->enemies.push_back(Enemy(40, 5, false, false, "Mole"));
				currRoom->lootVec.push_back(MOLENOSE);
				spawns = spawns - 10;

			}


			if (spawns >= 8 && enemynum == 5) {
				currRoom->enemies.push_back(Enemy(30, 8, false, false, "Rhinocerous Beetle"));
				currRoom->lootVec.push_back(BEETLESHELL);
				spawns = spawns - 8;

			}


			if (spawns >= 6 && enemynum == 4) {

				currRoom->enemies.push_back(Enemy(10, 3, false, false, "Silverfish"));
				currRoom->enemies.push_back(Enemy(10, 3, false, false, "Silverfish"));
				currRoom->enemies.push_back(Enemy(10, 3, false, false, "Silverfish"));
				currRoom->lootVec.push_back(SILVERFISHCARCASS);
				currRoom->lootVec.push_back(SILVERFISHCARCASS);
				currRoom->lootVec.push_back(SILVERFISHCARCASS);

				spawns = spawns - 6;
			}

			if (spawns >= 5 && enemynum == 3) {
				currRoom->enemies.push_back(Enemy(20, 12, false, false, "Centipede"));
				currRoom->lootVec.push_back(CENTIPEDESHELL);
				spawns = spawns - 5;
			}


			if (spawns >= 3 && enemynum == 2) {
				currRoom->enemies.push_back(Enemy(15, 2, false, false, "Sentient Tomato"));
				currRoom->lootVec.push_back(TOMATO);
				spawns = spawns - 3;
			}


			if (spawns >= 2 && enemynum == 1) {
				for (int i = 0; i < 3; i++) {
					currRoom->enemies.push_back(Enemy(10, 2, false, false, "Roach"));
					currRoom->lootVec.push_back(ROACHEGGS);
				}
				spawns = spawns - 2;
			}


			if (spawns >= 1 && enemynum == 0) {
				for (int i = 0; i < 3; i++) {
					currRoom->enemies.push_back(Enemy(10, 2, false, false, "Roach"));
					currRoom->lootVec.push_back(ROACHCARCASS);
					spawns = spawns - 1;
				}
			}

		}

		if (mType == "Nest") {

			if (spawns >= 10 && enemynum == 6) {
				Enemy newenemy = Enemy(300, 40, true, true, "Owl");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(BIRDMEAT);
				spawns = spawns - 10;
			}


			if (spawns >= 8 && enemynum == 5) {
				Enemy newenemy = Enemy(200, 30, false, false, "Turkey");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(BIRDMEAT);
				currRoom->lootVec.push_back(BIRDMEAT);
				currRoom->lootVec.push_back(DRUMSTICK);
				currRoom->lootVec.push_back(DRUMSTICK);
				spawns = spawns - 8;
			}


			if (spawns >= 7 && enemynum == 4) {
				Enemy newenemy = Enemy(150, 15, false, false, "Chicken");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(BIRDMEAT);
				currRoom->lootVec.push_back(DRUMSTICK);
				currRoom->lootVec.push_back(DRUMSTICK);
				spawns = spawns - 7;
			}


			if (spawns >= 5 && enemynum == 3) {
				Enemy newenemy = Enemy(20, 8, false, true, "Sparrow");
				for (int i = 0; i < 3; i++) {
					currRoom->enemies.push_back(newenemy);
					currRoom->lootVec.push_back(BIRDMEAT);
				}
				spawns = spawns - 5;
			}


			if (spawns >= 4 && enemynum == 2) {
				Enemy newenemy = Enemy(75, 12, false, true, "Crow");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(BIRDMEAT);
				spawns = spawns - 4;
			}


			if (spawns >= 3 && enemynum == 1) {
				Enemy newenemy = Enemy(50, 0, false, false, "A helpless kiwi");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(BIRDMEAT);
				spawns = spawns - 3;
			}


			if (spawns >= 1 && enemynum == 0) {
				Enemy newenemy = Enemy(10, 2, false, true, "A flying roach");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(ROACHCARCASS);
				spawns = spawns - 1;
			}

		}

		if (mType == "Ruins") {

			if (spawns >= 10 && enemynum == 6) {
				Enemy newenemy = Enemy(400 + (50 * mDifficulty), 50 + (10 * mDifficulty), true, false, "Iguana");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(SCALYHIDE);
				currRoom->lootVec.push_back(REPTILEEGG);
				currRoom->lootVec.push_back(REPTILEEGG);
				currRoom->lootVec.push_back(REPTILEEGG);
				spawns = spawns - 10;
			}


			if (spawns >= 8 && enemynum == 5) {
				Enemy newenemy = Enemy(800 + (50 * mDifficulty), 20, false, false, "Turtle");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(TURTLESHELL);
				spawns = spawns - 8;
			}


			if (spawns >= 6 && enemynum == 4) {
				Enemy newenemy = Enemy(250 + (25 * mDifficulty), 30, false, false, "Bearded Dragon");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(SCALYHIDE);
				spawns = spawns - 6;
			}


			if (spawns >= 5 && enemynum == 3) {
				Enemy newenemy = Enemy(50, 100, false, false, "Toxic Gecko");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(SCALYHIDE);
				spawns = spawns - 5;
			}


			if (spawns >= 3 && enemynum == 2) {
				Enemy newenemy = Enemy(100, 15, false, false, "Toad");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(SCALYHIDE);
				spawns = spawns - 3;
			}


			if (spawns >= 2 && enemynum == 1) {
				Enemy newenemy = Enemy(40 + (5 * mDifficulty), 8, false, false, "Skink");
				for (int i = 0; i < 5;) {
					currRoom->enemies.push_back(newenemy);
					currRoom->lootVec.push_back(SKINKTAIL);
				}
				spawns = spawns - 2;
			}


			if (spawns >= 1 && enemynum == 0) {
				Enemy newenemy = Enemy(25, 2, false, false, "Tough Roach");
				for (int i = 0; i < 5;) {
					currRoom->enemies.push_back(newenemy);
					currRoom->lootVec.push_back(ROACHEGGS);
				}
				spawns = spawns - 1;
			}

		}

		if (mType == "Den") {

			if (spawns >= 10 && enemynum == 6) {
				Enemy newenemy = Enemy(150, 100 + (25 * mDifficulty), true, false, "Rabid Hound");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(DOGMEAT);
				currRoom->lootVec.push_back(DOGMEAT);
				currRoom->lootVec.push_back(DOGMEAT);
				currRoom->lootVec.push_back(DOGTOOTH);
				currRoom->lootVec.push_back(DOGTOOTH);
				spawns = spawns - 10;
			}


			if (spawns >= 8 && enemynum == 5) {
				Enemy newenemy = Enemy(80, 50, true, false, "Wolf pup");
				for (int i = 0; i < 3; i++) {
					currRoom->enemies.push_back(newenemy);
					currRoom->lootVec.push_back(WOLFTOOTH);
				}
				spawns = spawns - 8;
			}


			if (spawns >= 6 && enemynum == 4) {
				Enemy newenemy = Enemy(125, 50 + (10 * mDifficulty), true, false, "Coyote");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(DOGTOOTH);
				spawns = spawns - 6;
			}


			if (spawns >= 4 && enemynum == 3) {
				Enemy newenemy = Enemy(40, 25, false, false, "A traitorous rat!");
				currRoom->enemies.push_back(newenemy);
				spawns = spawns - 4;
			}


			if (spawns >= 3 && enemynum == 2) {
				Enemy newenemy = Enemy(100, 50, true, false, "Mutated mole");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(MOLENOSE);
				spawns = spawns - 3;
			}


			if (spawns >= 2 && enemynum == 1) {
				Enemy newenemy = Enemy(50, 75, true, false, "Starving dog");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(DOGTOOTH);
				spawns = spawns - 2;
			}


			if (spawns >= 1 && enemynum == 0) {
				Enemy newenemy = Enemy(10, 20, true, false, "Diseased roach");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(ROACHCARCASS);
				spawns = spawns - 1;
			}

		}

		if (mType == "Bossrush") {

			if (enemynum == 6) {
				Enemy newenemy = Enemy(5, 1, false, false, "Roach");
				for (int i = 0; i < 30 * mDifficulty; i++) {
					currRoom->enemies.push_back(newenemy);
					currRoom->lootVec.push_back(ROACHCARCASS);
				}
				spawns = spawns - 5;
			}


			if (enemynum == 5) {
				Enemy newenemy = Enemy(450 + (75 * mDifficulty), 100 + (25 * mDifficulty), true, true, "Eagle");
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(EAGLEFEATHER);
				currRoom->lootVec.push_back(EAGLEFEATHER);
				currRoom->lootVec.push_back(EAGLEFEATHER);
				currRoom->lootVec.push_back(EAGLEFEATHER);
				currRoom->lootVec.push_back(EAGLEFEATHER);
				currRoom->lootVec.push_back(DRUMSTICK);
				currRoom->lootVec.push_back(DRUMSTICK);

				spawns = spawns - 5;
			}
	


			if (enemynum == 4) {
			Enemy newenemy = Enemy(500 + (100 * mDifficulty), 100 + (75 * mDifficulty), true, false, "Denmother");
			currRoom->enemies.push_back(newenemy);
			currRoom->lootVec.push_back(WOLFTOOTH);
			currRoom->lootVec.push_back(WOLFTOOTH);
			currRoom->lootVec.push_back(WOLFTOOTH);
			currRoom->lootVec.push_back(WOLFTOOTH);
			currRoom->lootVec.push_back(WOLFTOOTH);
			currRoom->lootVec.push_back(WOLFTOOTH);
			currRoom->lootVec.push_back(WOLFTOOTH);
			currRoom->lootVec.push_back(WOLFTOOTH);
			spawns = spawns - 5;
			}


		if (enemynum == 3) {
			Enemy newenemy = Enemy(400 + (50 * mDifficulty), 50 + (25 * mDifficulty), true, false, "Iguana");
			currRoom->enemies.push_back(newenemy);
			currRoom->lootVec.push_back(SCALYHIDE);
			currRoom->lootVec.push_back(REPTILEEGG);
			currRoom->lootVec.push_back(REPTILEEGG);
			currRoom->lootVec.push_back(REPTILEEGG);
			spawns = spawns - 10;
			spawns = spawns - 5;
		}


		if (spawns >= 3 && enemynum == 2) {
			Enemy newenemy = Enemy(300+(50*mDifficulty), 40+(20*mDifficulty), true, true, "Owl");
			currRoom->enemies.push_back(newenemy);
			currRoom->lootVec.push_back(BIRDMEAT);
			spawns = spawns - 10;
			spawns = spawns - 5;
		}


		if (spawns >= 2 && enemynum == 1) {
			Enemy newenemy = Enemy(50, 75, true, false, "Starving dog");
			for (int i = 0; i < 5; i++) {
				currRoom->enemies.push_back(newenemy);
				currRoom->lootVec.push_back(DOGTOOTH);
			}
			spawns = spawns - 5;
		}


		if (spawns >= 1 && enemynum == 0) {
			Enemy newenemy = Enemy(800 + (50 * mDifficulty), 20, false, false, "Turtle");
			currRoom->enemies.push_back(newenemy);
			currRoom->lootVec.push_back(TURTLESHELL);
			spawns = spawns - 5;
		}
	}

}


	Room* bossRoom = mMap.at(0);

	for (int b = 0; b < mMap.size(); b++) {
		if (mMap.at(b)->bossRoom) {
			bossRoom = mMap.at(b);
			break;
		}
	}

	if (mType == "Warrens") {
		Enemy newenemy = Enemy(5, 1, false, false, "Roach");
		for (int i = 0; i < 30*mDifficulty; i++) {
			bossRoom->enemies.push_back(newenemy);
			bossRoom->lootVec.push_back(ROACHCARCASS);
		}
	}

	if (mType == "Nest") {
		Enemy newenemy = Enemy(450 + (75 * mDifficulty), 100 + (25 * mDifficulty), true, true, "Eagle");
		bossRoom->enemies.push_back(newenemy);
		bossRoom->lootVec.push_back(EAGLEFEATHER);
		bossRoom->lootVec.push_back(EAGLEFEATHER);
		bossRoom->lootVec.push_back(EAGLEFEATHER);
		bossRoom->lootVec.push_back(EAGLEFEATHER);
		bossRoom->lootVec.push_back(EAGLEFEATHER);
		bossRoom->lootVec.push_back(DRUMSTICK);
		bossRoom->lootVec.push_back(DRUMSTICK);
	}

	if (mType == "Den") {
		Enemy newenemy = Enemy(500 + (100 * mDifficulty), 100 + (75 * mDifficulty), true, false, "Denmother");
		bossRoom->enemies.push_back(newenemy);
		bossRoom->lootVec.push_back(WOLFTOOTH);
		bossRoom->lootVec.push_back(WOLFTOOTH);
		bossRoom->lootVec.push_back(WOLFTOOTH);
		bossRoom->lootVec.push_back(WOLFTOOTH);
		bossRoom->lootVec.push_back(WOLFTOOTH);
		bossRoom->lootVec.push_back(WOLFTOOTH);
		bossRoom->lootVec.push_back(WOLFTOOTH);
		bossRoom->lootVec.push_back(WOLFTOOTH);
	}

	if (mType == "Ruins") {
		Enemy newenemy = Enemy(1000 + (200 * mDifficulty), 200, true, false, "Alligator");
		bossRoom->enemies.push_back(newenemy);
		bossRoom->lootVec.push_back(GATOREGG);
		bossRoom->lootVec.push_back(GATOREGG);
		bossRoom->lootVec.push_back(GATOREGG);
		bossRoom->lootVec.push_back(GATOREGG);
		bossRoom->lootVec.push_back(GATOREGG);
	}

	if (mType == "Bossrush") {
		if (mDifficulty == 7) {
			Enemy newenemy = Enemy(10000, 400, true, true, "DRAGON!!!");
			bossRoom->enemies.push_back(newenemy);
			bossRoom->lootVec.push_back(CROWN);
		}
	}

	Continue();
};

void Dungeon::CountLoot(std::vector<Loot> thegoods) {
	int roacheggs = 0;
	int roachcarcass = 0;
	int birdmeats = 0;
	int coins = 0;
	int nuggets = 0;
	int dollars = 0;
	int birdeggs = 0;
	int dogteeth = 0;
	int reptileeggs = 0;
	int scalyhides = 0;
	int potatoes = 0;
	int tomatoes = 0;
	int corn = 0;
	int turtleshells = 0;
	int skinktails = 0;
	int gatoreggs = 0;
	int drumsticks = 0;
	int dogmeats = 0;
	int wolfmeats = 0;
	int wolfteeth = 0;
	int eaglefeathers = 0;
	int beetleshells = 0;
	int crowns = 0;
	int silverfishcarcasses = 0;
	int centipedeshells = 0;
	int molenoses = 0;

	totalfood = 0;
	totalgold = 0;

	for (int i = 0; i < thegoods.size(); i++) {
		if (thegoods.at(i) == ROACHEGGS) {
			roacheggs++;
			totalgold = totalgold + 5;
		}
		if (thegoods.at(i) == ROACHCARCASS) {
			roachcarcass++;
			totalfood = totalfood + 5;
		}
		if (thegoods.at(i) == BIRDMEAT) {
			birdmeats++;
			totalfood = totalfood + 25;
		}
		if (thegoods.at(i) == COIN) {
			coins++;
			totalgold = totalgold + 50;
		}
		if (thegoods.at(i) == NUGGET) {
			nuggets++;
			totalgold = totalgold + 150;
		}
		if (thegoods.at(i) == DOLLARBILL) {
			dollars++;
			totalgold = totalgold + 100;
		}
		if (thegoods.at(i) == BIRDEGG) {
			birdeggs++;
			totalfood = totalfood + 35;
		}
		if (thegoods.at(i) == DOGTOOTH) {
			dogteeth++;
			totalgold = totalgold + 30;
		}
		if (thegoods.at(i) == REPTILEEGG) {
			reptileeggs++;
			totalfood = totalfood + 40;
		}
		if (thegoods.at(i) == SCALYHIDE) {
			scalyhides++;
			totalgold = totalgold + 25;
		}
		if (thegoods.at(i) == POTATO) {
			potatoes++;
			totalfood = totalfood + 75;
		}
		if (thegoods.at(i) == TOMATO) {
			tomatoes++;
			totalfood = totalfood + 50;
		}
		if (thegoods.at(i) == CORN) {
			corn++;
			totalfood = totalfood + 100;
		}
		if (thegoods.at(i) == TURTLESHELL) {
			turtleshells++;
			totalgold = totalgold + 150;
		}
		if (thegoods.at(i) == SKINKTAIL) {
			skinktails++;
			totalgold = totalgold + 15;
			totalfood = totalfood + 15;
		}
		if (thegoods.at(i) == GATOREGG) {
			gatoreggs++;
			totalgold = totalgold + 150;
			totalfood = totalfood + 75;
		}
		if (thegoods.at(i) == DRUMSTICK) {
			drumsticks++;
			totalfood = totalfood + 75;
		}
		if (thegoods.at(i) == DOGMEAT) {
			dogmeats++;
			totalfood = totalfood + 20;
		}
		if (thegoods.at(i) == WOLFMEAT) {
			wolfmeats++;
			totalfood = totalfood + 40;
		}
		if (thegoods.at(i) == WOLFTOOTH) {
			wolfteeth++;
			totalgold = totalgold + 80;
		}
		if (thegoods.at(i) == EAGLEFEATHER) {
			eaglefeathers++;
			totalgold = totalgold + 60;
		}
		if (thegoods.at(i) == BEETLESHELL) {
			beetleshells++;
			totalgold = totalgold + 20;
		}
		if (thegoods.at(i) == CROWN) {
			crowns++;
			totalgold = totalgold + 1000;
		}
		if (thegoods.at(i) == SILVERFISHCARCASS) {
			silverfishcarcasses++;
			totalfood = totalfood + 10;
		}
		if (thegoods.at(i) == CENTIPEDESHELL) {
			centipedeshells++;
			totalgold = totalgold + 20;
		}
		if (thegoods.at(i) == MOLENOSE) {
			molenoses++;
			totalgold = totalgold + 5;
			totalfood = totalfood + 5;
		}
	}

	std::cout << "You have: \n";

	if (roacheggs > 0) {
		std::cout << "Roach egg x " << roacheggs << "\n";
	}
	if (roachcarcass > 0) {
		std::cout << "Roach carcass x " << roachcarcass << "\n";
	}
	if (birdmeats > 0) {
		std::cout << "Bird meats x " << birdmeats << "\n";
	}
	if (coins > 0) {
		std::cout << "Coin x " << coins << "\n";
	}
	if (nuggets > 0) {
		std::cout << "Gold nugget x " << nuggets << "\n";
	}
	if (dollars > 0) {
		std::cout << "Dollar bill x " << dollars << "\n";
	}
	if (birdeggs > 0) {
		std::cout << "Bird egg x " << birdeggs << "\n";
	}
	if (dogteeth > 0) {
		std::cout << "Dog tooth x " << dogteeth << "\n";
	}
	if (reptileeggs > 0) {
		std::cout << "Reptile egg x " << reptileeggs << "\n";
	}
	if (scalyhides > 0) {
		std::cout << "Scaly hides x " << scalyhides << "\n";
	}
	if (potatoes > 0) {
		std::cout << "Potato x " << potatoes << "\n";
	}
	if (tomatoes > 0) {
		std::cout << "Tomato x " << tomatoes << "\n";
	}
	if (corn > 0) {
		std::cout << "Corn x " << corn << "\n";
	}
	if (turtleshells > 0) {
		std::cout << "Turtleshell x " << turtleshells << "\n";
	}
	if (skinktails > 0) {
		std::cout << "Skink tail x " << skinktails << "\n";
	}
	if (gatoreggs > 0) {
		std::cout << "Gator egg x " << gatoreggs << "\n";
	}
	if (drumsticks > 0) {
		std::cout << "Tasty drumstick x " << drumsticks << "\n";
	}
	if (dogmeats > 0) {
		std::cout << "Dog meat x " << dogmeats << "\n";
	}
	if (wolfmeats > 0) {
		std::cout << "Wolf meat x " << wolfmeats << "\n";
	}
	if (wolfteeth > 0) {
		std::cout << "Wolf tooth x " << wolfteeth << "\n";
	}
	if (eaglefeathers > 0) {
		std::cout << "Eagle feather x " << eaglefeathers << "\n";
	}
	if (beetleshells > 0) {
		std::cout << "Beetle shell x " << beetleshells << "\n";
	}
	if (crowns > 0) {
		std::cout << "Crown x " << crowns << "\n";
	}
	if (silverfishcarcasses > 0) {
		std::cout << "Silverfish carcasses x " << silverfishcarcasses << "\n";
	}
	if (centipedeshells > 0) {
		std::cout << "Centipede shells x " << centipedeshells << "\n";
	}
	if (molenoses > 0) {
		std::cout << "Mole noses x " << molenoses << "\n";
	}

	std::cout << "\n";

	std::cout << "Totaling:\n";
	std::cout << totalfood << " food\n";
	std::cout << totalgold << " gold\n";

	Continue();
};

void Dungeon::Continue() {
	char cont;
	std::cout << "Enter anything to continue\n";
	std::cin >> cont;
}

void Dungeon::DisplayEnemies(Room* room) {
	for (int i = 0; i < room->enemies.size(); i++) {
		std::cout << room->enemies.at(i).getName() << " HP: " << room->enemies.at(i).getEnemyHealth() << " DMG: " << room->enemies.at(i).getEnemyDamage() << "\n";
	}
}

int Dungeon::getFood() {
	return totalfood;
}

int Dungeon::getGold() {
	return totalgold;
}

void Dungeon::nextFloor() {

	setDifficulty(getDifficulty() + 1);

	generateMap();

	displayMap();
}

std::vector<Loot> Dungeon::getLoot() {
	return collectedLoot;
}