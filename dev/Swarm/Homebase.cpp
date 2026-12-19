#include "Homebase.h"

void Homebase::addFood(int food) {
	mFood = mFood + food;
}

void Homebase::addMoney(int money) {
	mMoney = mMoney + money;
}

void Homebase::manageBase() {

	int choice = 0;

	while (choice != 6 && gameEnd == false) {
		
		std::cout << "You have " << mFood << " food.\n";
		std::cout << "You have " << mMoney << " gold.\n";


		CountRats();

		std::cout << "1. Enter the dungeon \n";
		std::cout << "2. Proliferate rats\n";
		std::cout << "3. Enter the shop\n";
		std::cout << "4. Train rats\n";
		std::cout << "5. Wait a week. (Allows rats to have babies and grow up. Consumes food!)\n";
		std::cout << "6. Save and exit\n";

		choice = inputCheck(6);
		system("cls");

		if (choice == 1) {
			EnterDungeon();
		}
		else if (choice == 2) {
			Proliferate();
		}
		else if (choice == 3) {
			Shop();
		}
		else if (choice == 4) {
			TrainRats();
		}
		else if (choice == 5) {
			eat();
			ageUp();
		}
		else if (choice == 6) {
			SaveAndExit();
		}
	}
}

void Homebase::Proliferate() {
	std::cout << "You currently have " << mRats.size() << " rats.\n";
	std::cout << "Half of your rats are female. Half of your rats are male.\n";
	std::cout << "Your females will be unavailable for 2 weeks as they will be pregnant\n";
	std::cout << "After that, the babies will be unavailable for 2 weeks while they mature.\n";
	std::cout << "Litters will be 8 to 12 pups. Be sure you have enough food!\n\n";
	std::cout << "Rats with no specialization will be chosen to breed first, then archers,\nthen flamethrowers, then warriors, then shieldbearers.\n";

	std::cout << "How many females would you like to proliferate?\n";

	int currPreg = 0;

	for (int n = 0; n < mRats.size(); n++) {
		if (mRats.at(n).getPreg() == true) {
			currPreg++;
		}
	}

	std::cout << currPreg << " rats are currently pregnant.\n";

	int femaleNum = inputCheck((mRats.size() / 2) - currPreg);

	bool availablenormal = true;
	bool availablearchers = true;
	bool availablethrowers = true;
	bool availablewarriors = true;
	bool availableshields = true;

	for (int i = 0; i < femaleNum; i++) {

		if (availablenormal == true) {
			for (int n = 0; n < mRats.size(); n++) {
				if (mRats.at(n).getSpecialization() == "None" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false && i < femaleNum) {
					mRats.at(n).preggers();
					i++;
				}
				if (n == mRats.size()) {
					availablenormal = false;
				}
			}
		}
		else if (availablearchers == true) {
			for (int a = 0; a < mRats.size(); a++) {
				if (mRats.at(a).getSpecialization() == "Archer" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false && i < femaleNum) {
					mRats.at(a).preggers();
					i++;
				}
				if (a == mRats.size()) {
					availablearchers = false;
				}
			}
		}
		else if (availablethrowers == true) {
			for (int t = 0; t < mRats.size(); t++) {
				if (mRats.at(t).getSpecialization() == "Flamethrower" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false && i < femaleNum) {
					mRats.at(t).preggers();
					i++;
				}
				if (t == mRats.size()) {
					availablethrowers = false;
				}
			}
		}
		else if (availablewarriors == true) {
			for (int w = 0; w < mRats.size(); w++) {
				if (mRats.at(w).getSpecialization() == "Warrior" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false && i < femaleNum) {
					mRats.at(w).preggers();
					i++;
				}
				if (w == mRats.size()) {
					availablewarriors = false;
				}
			}
		}
		else if (availableshields == true) {
			for (int s = 0; s < mRats.size(); s++) {
				if (mRats.at(s).getSpecialization() == "Shieldbearer" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false && i < femaleNum) {
					mRats.at(s).preggers();
					i++;
				}
				if (s == mRats.size()) {
					availableshields = false;
				}
			}
		}
	}
};

void Homebase::SaveAndExit() {
	gameEnd = true;
};

void Homebase::EnterDungeon() {
	system("cls");

	int archernum = 0;
	int throwernum = 0;
	int warriornum = 0;
	int shieldnum = 0;

	for (int i = 0; i < mRats.size(); i++) {
		if (mRats.at(i).getSpecialization() == "Archer" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false) {
			archernum++;
		}
		else if (mRats.at(i).getSpecialization() == "Flamethrower" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false) {
			throwernum++;
		}
		else if (mRats.at(i).getSpecialization() == "Warrior" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false) {
			warriornum++;
		}
		else if (mRats.at(i).getSpecialization() == "Shieldbearer" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false) {
			shieldnum++;
		}
	}

	std::cout << "You have " << archernum << " archers which are level " << mArcherLevel << "\n";
	std::cout << "You have " << throwernum << " flamethrowers which are level " << mFlamethrowerLevel << "\n";
	std::cout << "You have " << warriornum << " warriors which are level " << mWarriorLevel << "\n";
	std::cout << "You have " << shieldnum << " shieldbearers which are level " << mShieldbearerLevel << "\n";


	std::vector<Rat> party;

	if (archernum != 0) {
		std::cout << "How many archers would you like to bring?\n";
		int numarch = inputCheck(archernum);
		int partybuilder = 0;

		while (partybuilder < numarch) {
			for (int o = 0; o < mRats.size(); o++) {
				if (mRats.at(o).getSpecialization() == "Archer" && mRats.at(o).getPreg() == false && mRats.at(o).getBaby() == false) {
					party.push_back(mRats.at(o));
					partybuilder++;
					mRats.erase(mRats.begin() + o);
					if (partybuilder == numarch) {
						break;
					}
				}
			}
		}
	}

	if (throwernum != 0) {
		std::cout << "How many flamethrowers would you like to bring?\n";
		int numthrower = inputCheck(throwernum);
		int partybuilder = 0;

		while (partybuilder < numthrower) {
			for (int o = 0; o < mRats.size(); o++) {
				if (mRats.at(o).getSpecialization() == "Flamethrower" && mRats.at(o).getPreg() == false && mRats.at(o).getBaby() == false) {
					party.push_back(mRats.at(o));
					partybuilder++;
					mRats.erase(mRats.begin() + o);
					if (partybuilder == numthrower) {
						break;
					}
				}
			}
		}
	}

	if (warriornum != 0) {
		std::cout << "How many warriors would you like to bring?\n";
		int numwar = inputCheck(warriornum);
		int partybuilder = 0;

		while (partybuilder < numwar) {
			for (int o = 0; o < mRats.size(); o++) {
				if (mRats.at(o).getSpecialization() == "Warrior" && mRats.at(o).getPreg() == false && mRats.at(o).getBaby() == false) {
					party.push_back(mRats.at(o));
					partybuilder++;
					mRats.erase(mRats.begin() + o);
					if (partybuilder == numwar) {
						break;
					}
				}
			}
		}
	}

	if (shieldnum != 0) {
		std::cout << "How many shieldbearers would you like to bring?\n";
		int numshield = inputCheck(shieldnum);
		int partybuilder = 0;

		while (partybuilder < numshield) {
			for (int o = 0; o < mRats.size(); o++) {
				if (mRats.at(o).getSpecialization() == "Shieldbearer" && mRats.at(o).getPreg() == false && mRats.at(o).getBaby() == false) {
					party.push_back(mRats.at(o));
					partybuilder++;
					mRats.erase(mRats.begin() + o);
					if (partybuilder == numshield) {
						break;
					}
				}
			}
		}
	}

	for (int p = 0; p < party.size(); p++) {
			mCurrDungeon->AddToParty(party.at(p));
	}

	if (shieldnum != 0 || warriornum != 0 || archernum != 0 || throwernum != 0) {
		system("cls");

		std::cout << "Which dungeon would you like to enter?\n\n";

		std::cout << "1. The warrens. Infested by bugs. Lots of small enemies. \nA good beginner dungeon. Flamethrowers will excel here.\n\n";

		std::cout << "2. The nest. Home of the birds. Lots of flying enemies. \nBird meat is very nutritious! Don't forget your archers!\n\n";

		std::cout << "3. The den. Home of the canines. High damage enemies that can hit multiple units. \nTheir teeth will fetch a nice price. You WILL need shieldbearers.\n\n";

		std::cout << "4. The ruins. Home of the reptiles. Good balance of food and gold. \nExtremely tanky enemies. Warriors will make quick work of them.\n\n";

		std::cout << "5. BOSS RUSH! All off the toughest enemies from all of the dungeons. The dragon lurks on level 7.\nSlay it and return to base to win the game!\n\n";

		int dungeonchoice = inputCheck(5);

		if (dungeonchoice == 1) {
			mCurrDungeon->setType("Warrens");
		}
		if (dungeonchoice == 2) {
			mCurrDungeon->setType("Nest");
		}
		if (dungeonchoice == 3) {
			mCurrDungeon->setType("Den");
		}
		if (dungeonchoice == 4) {
			mCurrDungeon->setType("Ruins");
		}
		if (dungeonchoice == 5) {
			mCurrDungeon->setType("Bossrush");
		}
		mCurrDungeon->getLoot().clear();
		mCurrDungeon->setDifficulty(1);
		mCurrDungeon->RunDungeon();
		ReturnFromDungeon();
	}
	else {
		std::cout << "No usable rats!\n";
	}
};

void Homebase::Shop() {
	system("cls");
	std::cout << "Welcome to the shop!\n";
	std::cout << "Here, you can upgrade your classes, as well as trade food.\n";
	
	int input = 0;

	while (input != 7) {

		int archercost = 5;
		for (int i = 0; i < mArcherLevel - 1; i++) {
			archercost = archercost * 2;
		}
		int throwercost = 5;
		for (int o = 0; o < mFlamethrowerLevel - 1; o++) {
			throwercost = throwercost * 2;
		}
		int warriorcost = 5;
		for (int w = 0; w < mWarriorLevel - 1; w++) {
			warriorcost = warriorcost * 2;
		}
		int shieldcost = 5;
		for (int s = 0; s < mShieldbearerLevel - 1; s++) {
			shieldcost = shieldcost * 2;
		}

			if (input == 1) {
				if (mMoney < 2) {
					std::cout << "Not enough gold!\n";
				}
				else {
					std::cout << "How much food would you like to buy?\n";
					int buyFood = 0;
					buyFood = inputCheck(mMoney / 2);
					mMoney = mMoney - (buyFood * 2);
					mFood = mFood + buyFood;
				}
			}
			else if (input == 2) {
				if (mFood < 2) {
					std::cout << "Not enough food!\n";
				}
				else {
					std::cout << "How much food would you like to sell?\n";
					int sellFood = 0;
					sellFood = inputCheck(mFood);
					mMoney = mMoney + (sellFood / 2);
					mFood = mFood - sellFood;
				}
			}
			else if (input == 3) {
				if (archercost > mMoney) {
					std::cout << "Not enough gold!\n";
				}
				else {
					mMoney = mMoney - archercost;
					mArcherLevel++;
					archercost = archercost * 2;
					for (int a = 0; a < mRats.size(); a++) {
							mRats.at(a).Levelup("Archer", mArcherLevel);
					}
				}
			}
			else if (input == 4) {
				if (throwercost > mMoney) {
					std::cout << "Not enough gold!\n";
				}
				else {
					mMoney = mMoney - throwercost;
					mFlamethrowerLevel++;
					throwercost = throwercost * 2;
					for (int f = 0; f < mRats.size(); f++) {
						mRats.at(f).Levelup("Flamethrower", mFlamethrowerLevel);
					}
				}
			}
			else if (input == 5) {
				if (warriorcost > mMoney) {
					std::cout << "Not enough gold!\n";
				}
				else {
					mMoney = mMoney - warriorcost;
					mWarriorLevel++;
					warriorcost = warriorcost * 2;
					for (int b = 0; b < mRats.size(); b++) {
						mRats.at(b).Levelup("Warrior", mWarriorLevel);
					}
				}
			}
			else if (input == 6) {
				if (shieldcost > mMoney) {
					std::cout << "Not enough gold!\n";
				}
				else {
					mMoney = mMoney - shieldcost;
					mShieldbearerLevel++;
					shieldcost = shieldcost * 2;
					for (int z = 0; z < mRats.size(); z++) {
						mRats.at(z).Levelup("Shieldbearer", mShieldbearerLevel);
					}
				}
			}


			std::cout << "You have " << mMoney << " gold.\n";
			std::cout << "You have " << mFood << " food\n";
			std::cout << "1. Buy food. 2 gold for each unit of food.\n";
			std::cout << "2. Sell food. 1 gold for each 2 units of food.\n";
			std::cout << "3. Upgrade archers. " << archercost << " gold.\n";
			std::cout << "4. Upgrade flamethrowers. " << throwercost << " gold.\n";
			std::cout << "5. Upgrade warriors. " << warriorcost << " gold.\n";
			std::cout << "6. Upgrade shieldbearers. " << shieldcost << " gold.\n";
			std::cout << "7. Exit shop.\n";

			input = inputCheck(7);
			system("cls");
	}
};

void Homebase::TrainRats() {
	system("cls");

	std::cout << "This is where you can train your normal rats to be a certain class.\n";
	std::cout << "Be warned! Once a rat has been assigned a class, it is permanent!\n\n";


	int input = 0;

	while (input != 5) {
		int normalnum = 0;
		for (int i = 0; i < mRats.size(); i++) {
			if (mRats.at(i).getSpecialization() == "None" && mRats.at(i).getBaby() == false && mRats.at(i).getPreg() == false) {
				normalnum++;
			}
		}
		std::cout << "You have " << mMoney << " gold.\n\n";
		std::cout << "1. Train archers. Archers can focus fire on one unit at a time or scattershot\nto hit random enemies and can hit flying enemies.\n";
		std::cout << "Level " << mArcherLevel << " archers cost " << mArcherLevel << " apiece.\n\n";

		std::cout << "2. Train flamethrowers. Flamethrowers evenly spread damage to all enemies in the room and can hit flying enemies.\nThey can also light the arrows of archers to increase their damage\n";
		std::cout << "Level " << mFlamethrowerLevel << " flamethrowers cost " << mFlamethrowerLevel << " apiece.\n\n";

		std::cout << "3. Train warriors. Can let out a fearsome battle cry to heal shieldbearers and buff ranged units. \nHigh health. High Damage. However, cannot hit flying enemies.\n Their attacks will focus the enemy with the highest health.\n";
		std::cout << "Level " << mWarriorLevel << " warriors cost " << mWarriorLevel << " apiece.\n\n";

		std::cout << "4. Train shieldbearers. Highest health of them all. Shieldbearers can shield bash for low damage but a chance to stun, \nand can raise their shields to protect the other units. Cannot hit flying enemies.\n";
		std::cout << "Level " << mShieldbearerLevel << " shieldbearers cost " << mShieldbearerLevel << " apiece.\n\n";

		std::cout << "5. Exit training.\n\n";

		std::cout << "You have " << normalnum << " normal rats ready for training.\n";

		if (normalnum == 0) {
			std::cout << "You have no rats for training!\n";
			input = 5;
		}
		else {
			int trainingnum = 0;
			input = inputCheck(5);
			if (input == 1) {
				std::cout << "How many archers would you like to train?\n";

				trainingnum = inputCheck(normalnum);
				int fulltraincheck = 0;
				bool fullytrained = false;

				int costCheck = mMoney / mArcherLevel;

				while (trainingnum > costCheck) {
					std::cout << "Can't afford that many! Try again.";
					trainingnum = inputCheck(normalnum);
				}

				while (fullytrained == false) {
					for (int j = 0; j < mRats.size(); j++) {
						if (mRats.at(j).getSpecialization() == "None" && mRats.at(j).getBaby() == false && mRats.at(j).getPreg() == false) {

							if (fullytrained == false) {
								mRats.at(j).TrainArcher(mArcherLevel);
								fulltraincheck++;
								mMoney = mMoney - mArcherLevel;

								if (fulltraincheck == trainingnum) {
									fullytrained = true;
								}
							}

						}
					}
				}
			}

			if (input == 2) {
				std::cout << "How many flamethrowers would you like to train?\n";

				trainingnum = inputCheck(normalnum);
				int fulltraincheck = 0;
				bool fullytrained = false;

				int costCheck = mMoney / mFlamethrowerLevel;

				while (trainingnum > costCheck) {
					std::cout << "Can't afford that many! Try again.";
					trainingnum = inputCheck(normalnum);
				}

				while (fullytrained == false) {
					for (int j = 0; j < mRats.size(); j++) {
						if (mRats.at(j).getSpecialization() == "None" && mRats.at(j).getBaby() == false && mRats.at(j).getPreg() == false) {
							if (fullytrained == false) {
								mRats.at(j).TrainFlamethrower(mFlamethrowerLevel);
								fulltraincheck++;
								mMoney = mMoney - mFlamethrowerLevel;

								if (fulltraincheck == trainingnum) {
									fullytrained = true;
								}
							}

						}
					}
				}
			}

			if (input == 3) {
				std::cout << "How many warriors would you like to train?\n";

				trainingnum = inputCheck(normalnum);
				int fulltraincheck = 0;
				bool fullytrained = false;

				int costCheck = mMoney / mWarriorLevel;

				while (trainingnum > costCheck) {
					std::cout << "Can't afford that many! Try again.";
					trainingnum = inputCheck(normalnum);
				}

				while (fullytrained == false) {
					for (int j = 0; j < mRats.size(); j++) {
						if (mRats.at(j).getSpecialization() == "None" && mRats.at(j).getBaby() == false && mRats.at(j).getPreg() == false) {
							if (fullytrained == false) {
								mRats.at(j).TrainWarrior(mWarriorLevel);
								fulltraincheck++;
								mMoney = mMoney - mWarriorLevel;

								if (fulltraincheck == trainingnum) {
									fullytrained = true;
								}
							}

						}
					}
				}
			}

			if (input == 4) {
				std::cout << "How many shieldbearers would you like to train?\n";

				trainingnum = inputCheck(normalnum);
				int fulltraincheck = 0;
				bool fullytrained = false;

				int costCheck = mMoney / mShieldbearerLevel;

				while (trainingnum > costCheck) {
					std::cout << "Can't afford that many! Try again.";
					trainingnum = inputCheck(normalnum);
				}

				while (fullytrained == false) {
					for (int j = 0; j < mRats.size(); j++) {
						if (mRats.at(j).getSpecialization() == "None" && mRats.at(j).getBaby() == false && mRats.at(j).getPreg() == false) {
							if (fullytrained == false) {
								mRats.at(j).TrainShieldbearer(mShieldbearerLevel);
								fulltraincheck++;
								mMoney = mMoney - mShieldbearerLevel;

								if (fulltraincheck == trainingnum) {
									fullytrained = true;
								}
							}

						}
					}
				}
			}

			system("cls");
		}
	}
};

bool Homebase::getEnd() {
	return gameEnd;
}

void Homebase::eat() {
	if (mRats.size() > mFood) {
		starvation--;
		std::cout << "Rats are starving! Get " << mRats.size() << " food within " << starvation << " weeks or lose the game!\n";
		if (starvation <= 0) {
			gameEnd = true;
			std::cout << "Your rats starved to death!\n GAME OVER!!!\n";
		}
	}
	else {
		starvation = 4;
		mFood = mFood - mRats.size();
		std::cout << "Your rats ate " << mRats.size() << " units of food.\n";
		if (mFood < 0) {
			mFood = 0;
		}
	}
}

void Homebase::ageUp() {

	for (int i = 0; i < mRats.size(); i++) {
		if (mRats.at(i).getBaby()) {
			mRats.at(i).growUp();
		}
		if (mRats.at(i).getPreg()) {
			mRats.at(i).gestate();
			if (mRats.at(i).getPreg() == false) {
				int litter = (rand() % 5) + 8;
				std::cout << litter << " baby rats were born!\n";
				for (int o = 0; o < litter; o++) {
					Rat newbaby = Rat();
					newbaby.newBorn();
					mRats.push_back(newbaby);
				}
			}
		}
	}
}

int Homebase::inputCheck(int num) {
	std::cout << "Make your choice: ";

	std::string input;

	
	size_t intSize;
	bool check = true;
	while (check) {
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

void Homebase::Heal() {
	for (int i = 0; i < mRats.size(); i++) {
		if (mRats.at(i).getSpecialization() == "None") {
			mRats.at(i).setHealth(5);
		}
		if (mRats.at(i).getSpecialization() == "Archer") {
			mRats.at(i).setHealth(5*mArcherLevel);
		}
		if (mRats.at(i).getSpecialization() == "Flamethrower") {
			mRats.at(i).setHealth(8*mFlamethrowerLevel);
		}
		if (mRats.at(i).getSpecialization() == "Warrior") {
			mRats.at(i).setHealth(13*mWarriorLevel);
		}
		if (mRats.at(i).getSpecialization() == "Shieldbearer") {
			mRats.at(i).setHealth(20*mShieldbearerLevel);
		}
	}
};

void Homebase::CountRats() {
	int normalnum = 0;
	int babynum = 0;
	int pregnum = 0;
	int archernum = 0;
	int throwernum = 0;
	int warriornum = 0;
	int shieldnum = 0;

	for (int i = 0; i < mRats.size(); i++) {
		if (mRats.at(i).getBaby()) {
			babynum++;
		}
		else if (mRats.at(i).getPreg()) {
			pregnum++;
		}
		else if (mRats.at(i).getSpecialization() == "None") {
			normalnum++;
		}
		else if (mRats.at(i).getSpecialization() == "Archer") {
			archernum++;
		}
		else if (mRats.at(i).getSpecialization() == "Flamethrower") {
			throwernum++;
		}
		else if (mRats.at(i).getSpecialization() == "Warrior") {
			warriornum++;
		}
		else if (mRats.at(i).getSpecialization() == "Shieldbearer") {
			shieldnum++;
		}
	}

	std::cout << "You have " << mRats.size() << " total rats.\n";
	std::cout << "You have " << babynum << " baby rats.\n";
	std::cout << "You have " << pregnum << " pregnant rats.\n";
	std::cout << "You have " << normalnum << " normal rats.\n";
	std::cout << "You have " << archernum << " archers which are level " << mArcherLevel << "\n";
	std::cout << "You have " << throwernum << " flamethrowers which are level " << mFlamethrowerLevel << "\n";
	std::cout << "You have " << warriornum << " warriors which are level " << mWarriorLevel << "\n";
	std::cout << "You have " << shieldnum << " shieldbearers which are level " << mShieldbearerLevel << "\n";
}

void Homebase::ReturnFromDungeon() {
	std::cout << "You return from the dungeons.\n";
	for (int i = 0; i < mCurrDungeon->getLoot().size(); i++) {
		if (mCurrDungeon->getLoot().at(i) == CROWN) {
			std::cout << "You have slayed the dragon! Your rats are free from the dungeon!\n YOU WIN!!!\n";
			gameEnd = true;
		}
	}

	mFood = mFood + mCurrDungeon->getFood();
	mMoney = mMoney + mCurrDungeon->getGold();
	
	for (int i = 0; i < mCurrDungeon->getParty().size(); i++) {
		mRats.push_back(mCurrDungeon->getParty().at(i));
	}

	mCurrDungeon->getParty().clear();
	eat();
	ageUp();
}

void Homebase::Save() {

};

void Homebase::Load() {
	std::cout << "1. New game.\n";
	std::cout << "2. Load game.\n";
	int choice = inputCheck(2);

	if (choice == 2) {
		std::ifstream save("savedata.txt");

		if (!save.is_open()) {
			std::cout << "No file found.\n";
			return;
		}
		else {

			mRats.clear();

			std::string line;

			std::getline(save, line);
			int food = stoi(line);
			mFood = food;

			std::getline(save, line);
			int money = stoi(line);
			mMoney = money;

			std::getline(save, line);
			int archerlvl = stoi(line);
			mArcherLevel = archerlvl;

			std::getline(save, line);
			int throwerlvl = stoi(line);
			mFlamethrowerLevel = throwerlvl;

			std::getline(save, line);
			int warriorlvl = stoi(line);
			mWarriorLevel = warriorlvl;

			std::getline(save, line);
			int shieldlvl = stoi(line);
			mShieldbearerLevel = shieldlvl;

			std::getline(save, line);
			int totalrats = stoi(line);

			std::getline(save, line);
			int totalarchers = stoi(line);

			std::getline(save, line);
			int totalthrowers = stoi(line);

			std::getline(save, line);
			int totalwarriors = stoi(line);

			std::getline(save, line);
			int totalshields = stoi(line);

			std::getline(save, line);
			int totalbabies = stoi(line);

			std::getline(save, line);
			int totalpreggers = stoi(line);

			for (int i = 0; i < totalrats; i++) {
				mRats.push_back(Rat());
			}

			int index = 0;

			while (index < totalarchers) {
				mRats.at(index).TrainArcher(mArcherLevel);
				index++;
			}

			while (index < totalarchers + totalthrowers) {
				mRats.at(index).TrainFlamethrower(mFlamethrowerLevel);
				index++;
			}

			while (index < totalarchers + totalthrowers + totalwarriors) {
				mRats.at(index).TrainWarrior(mWarriorLevel);
				index++;
			}

			while (index < totalarchers + totalthrowers + totalwarriors + totalshields) {
				mRats.at(index).TrainShieldbearer(mShieldbearerLevel);
				index++;
			}
		}
	}
};

