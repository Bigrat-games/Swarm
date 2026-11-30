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
	std::vector<Rat*> ratHolder = mCurrDungeon->getParty();
	std::string typeHolder = mCurrDungeon->getType();
	int difficultyHolder = mCurrDungeon->getDifficulty() + 1;

	mCurrDungeon->Destructor();

	delete mCurrDungeon;
	mCurrDungeon = nullptr;

	mCurrDungeon = new Dungeon(ratHolder, typeHolder, difficultyHolder);

	mCurrDungeon->displayMap();
}