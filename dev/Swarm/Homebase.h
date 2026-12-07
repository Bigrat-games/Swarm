#pragma once
#include "Dungeon.h"
#include <cstdlib>
class Homebase
{
	int mFood;
	int mMoney;
	std::vector<Rat*> mRats;
	Dungeon* mCurrDungeon;
	int mWarriorLevel;
	int mArcherLevel;
	int mFlamethrowerLevel;
	int mShieldbearerLevel;
	bool gameEnd;

public:

	Homebase() {
		mFood = 200;
		mMoney = 25;
		for (int i = 0; i < 30; i++) {
			mRats.push_back(new Rat());
		}
		mCurrDungeon = new Dungeon(mRats, "NULL", 0);
		mWarriorLevel = 1;
		mArcherLevel = 1;
		mFlamethrowerLevel = 1;
		mShieldbearerLevel = 1;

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

	int inputCheck(int num);

	void ageUp();

	void eat();

	void Heal();

	void CountRats();


};

