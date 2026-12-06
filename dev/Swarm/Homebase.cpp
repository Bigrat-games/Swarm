#include "Homebase.h"

void Homebase::addFood(int food) {
	mFood = mFood + food;
}

void Homebase::addMoney(int money) {
	mMoney = mMoney + money;
}

void Homebase::generateDungeon() {
	mCurrDungeon = new Dungeon(mRats, "Warrens", 1);
	mCurrDungeon->displayMap();
};

void Homebase::nextFloor() {
	std::vector<Rat*> ratHolder;
	std::string typeHolder = mCurrDungeon->getType();
	int difficultyHolder = mCurrDungeon->getDifficulty() + 1;
	for (int i=0; i < mCurrDungeon->getParty().size(); i++)

	mCurrDungeon = new Dungeon(ratHolder, typeHolder, difficultyHolder);
	mCurrDungeon->generateMap();

	mCurrDungeon->displayMap();
}

void Homebase::manageBase() {

	int choice = 0;

	while (choice != 6) {
		CountRats();

		std::cout << "1. Enter the dungeon \n";
		std::cout << "2. Proliferate rats\n";
		std::cout << "3. Enter the shop\n";
		std::cout << "4. Train rats\n";
		std::cout << "5. Wait a week. (Allows rats to heal, have babies, and grow up. Consumes food!)\n";
		std::cout << "6. Save and exit\n";

		choice = inputCheck(6);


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

			if (mFood > 0) {
				Heal();
			}
			else {
				std::cout << "Not enough food to heal! Buy some food or brave the dungeon!\n";
			}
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
	std::cout << "Rats with no specialization will be chosen to breed first, then archers,\n then flamethrowers, then warriors, then shieldbearers.\n";

	std::cout << "How many females would you like to proliferate?\n";

	int femaleNum = inputCheck(mRats.size() / 2);

	bool availablenormal = true;
	bool availablearchers = true;
	bool availablethrowers = true;
	bool availablewarriors = true;
	bool availableshields = true;

	for (int i = 0; i < femaleNum; i++) {

		if (availablenormal == true) {
			for (int n = 0; n < mRats.size(); n++) {
				if (mRats.at(n)->getSpecialization() == "None" && mRats.at(i)->getBaby() == false && mRats.at(i)->getPreg() == false && i < femaleNum) {
					mRats.at(n)->preggers();
					i++;
				}
				if (n == mRats.size()) {
					availablenormal = false;
				}
			}
		}
		else if (availablearchers == true) {
			for (int a = 0; a < mRats.size(); a++) {
				if (mRats.at(a)->getSpecialization() == "Archer" && mRats.at(i)->getBaby() == false && mRats.at(i)->getPreg() == false && i < femaleNum) {
					mRats.at(a)->preggers();
					i++;
				}
				if (a == mRats.size()) {
					availablearchers = false;
				}
			}
		}
		else if (availablethrowers == true) {
			for (int t = 0; t < mRats.size(); t++) {
				if (mRats.at(t)->getSpecialization() == "Flamethrower" && mRats.at(i)->getBaby() == false && mRats.at(i)->getPreg() == false && i < femaleNum) {
					mRats.at(t)->preggers();
					i++;
				}
				if (t == mRats.size()) {
					availablethrowers = false;
				}
			}
		}
		else if (availablewarriors == true) {
			for (int w = 0; w < mRats.size(); w++) {
				if (mRats.at(w)->getSpecialization() == "Warrior" && mRats.at(i)->getBaby() == false && mRats.at(i)->getPreg() == false && i < femaleNum) {
					mRats.at(w)->preggers();
					i++;
				}
				if (w == mRats.size()) {
					availablewarriors = false;
				}
			}
		}
		else if (availableshields == true) {
			for (int s = 0; s < mRats.size(); s++) {
				if (mRats.at(s)->getSpecialization() == "Shieldbearer" && mRats.at(i)->getBaby() == false && mRats.at(i)->getPreg() == false && i < femaleNum) {
					mRats.at(s)->preggers();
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
	return;
};

void Homebase::Shop() {
	return;
};

void Homebase::TrainRats() {
	return;
};

bool Homebase::getEnd() {
	return gameEnd;
}

void Homebase::eat() {
	mFood = mFood - mRats.size();
	std::cout << "Your rats need " << mRats.size() << " units of food to eat.\n";
	if (mFood < 0) {
		mFood = 0;
	}
}

void Homebase::ageUp() {

	std::vector<Rat*> babies;

	for (int i = 0; i < mRats.size(); i++) {
		if (mRats.at(i)->getBaby()) {
			mRats.at(i)->growUp();
		}
		if (mRats.at(i)->getPreg()) {
			mRats.at(i)->gestate();
			if (mRats.at(i)->getPreg() == false) {
				int litter = (rand() % 4) + 8;
				std::cout << litter << " baby rats were born!\n";
				for (int o = 0; o < litter; o++) {
					babies.push_back(new Rat());
				}
				for (int l = 0; l < babies.size(); l++) {
					babies.at(l)->newBorn();
				}
				for (int k = 0; k < babies.size(); k++) {
					mRats.push_back(babies.at(k));
				}
				babies.clear();
			}
		}
	}
}

int Homebase::inputCheck(int num) {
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

void Homebase::Heal() {
	for (int i = 0; i < mRats.size(); i++) {
		if (mRats.at(i)->getSpecialization() == "None") {
			mRats.at(i)->setHealth(5);
		}
		if (mRats.at(i)->getSpecialization() == "Archer") {
			mRats.at(i)->setHealth(5*mArcherLevel);
		}
		if (mRats.at(i)->getSpecialization() == "Flamethrower") {
			mRats.at(i)->setHealth(8*mFlamethrowerLevel);
		}
		if (mRats.at(i)->getSpecialization() == "Warrior") {
			mRats.at(i)->setHealth(13*mWarriorLevel);
		}
		if (mRats.at(i)->getSpecialization() == "Shieldbearer") {
			mRats.at(i)->setHealth(20*mShieldbearerLevel);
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
		if (mRats.at(i)->getBaby()) {
			babynum++;
		}
		else if (mRats.at(i)->getPreg()) {
			pregnum++;
		}
		else if (mRats.at(i)->getSpecialization() == "None") {
			normalnum++;
		}
		else if (mRats.at(i)->getSpecialization() == "Archer") {
			archernum++;
		}
		else if (mRats.at(i)->getSpecialization() == "Flamethrower") {
			throwernum++;
		}
		else if (mRats.at(i)->getSpecialization() == "Warrior") {
			warriornum++;
		}
		else if (mRats.at(i)->getSpecialization() == "Shieldbearer") {
			shieldnum++;
		}
	}

	std::cout << "You have " << mRats.size() << " total rats.\n";
	std::cout << "You have " << babynum << " baby rats.\n";
	std::cout << "You have " << pregnum << " pregnant rats.\n";
	std::cout << "You have " << normalnum << " normal rats.\n";
	std::cout << "You have " << archernum << " archers.\n";
	std::cout << "You have " << throwernum << " flamethrowers\n";
	std::cout << "You have " << warriornum << " warriors\n";
	std::cout << "You have " << shieldnum << " shieldbearers\n";
}