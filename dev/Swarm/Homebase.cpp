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
	std::cout << "1. Enter the dungeon \n";
	std::cout << "2. Proliferate rats\n";
	std::cout << "3. Enter the shop\n";
	std::cout << "4. Train rats\n";
	std::cout << "5. Save and exit\n";

	int choice = mCurrDungeon->inputCheck(5);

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
		SaveAndExit();
	}
}

void Homebase::Proliferate() {
	return;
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