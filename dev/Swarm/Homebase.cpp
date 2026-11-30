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