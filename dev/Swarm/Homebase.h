#pragma once
#include "Dungeon.h"
class Homebase
{
	int mFood;
	int mMoney;
	std::vector<Rat*> mRats;
	Dungeon* mCurrDungeon;
	int mWarriorTrain;
	int mArcherTrain;
	int mFlamethrowerTrain;
	int mShieldbearerTrain;
	bool gameEnd;

public:

	Homebase() {
		mFood = 200;
		mMoney = 0;
		for (int i = 0; i < 30; i++) {
			mRats.push_back(new Rat());
		}
		mCurrDungeon = new Dungeon(mRats, "NULL", 0);
		mWarriorTrain = 5;
		mArcherTrain = 5;
		mFlamethrowerTrain = 5;
		mShieldbearerTrain = 5;
		gameEnd = false;
	}

	void addFood(int food);

	void addMoney(int money);

	void generateDungeon();

	void nextFloor();

	void manageBase();

	void Proliferate();

	void SaveAndExit();

	void EnterDungeon();

	void Shop();

	void TrainRats();

	bool getEnd();
};

