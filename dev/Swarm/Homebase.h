#pragma once
#include "Dungeon.h"
#include <cstdlib>
#include <fstream>
class Homebase
{
	int mFood;
	int mMoney;
	std::vector<Rat> mRats;
	Dungeon* mCurrDungeon;
	int mWarriorLevel;
	int mArcherLevel;
	int mFlamethrowerLevel;
	int mShieldbearerLevel;
	bool gameEnd;
	int starvation;

public:

	Homebase() {
		mFood = 200;
		mMoney = 25;
		for (int i = 0; i < 30; i++) {
			mRats.push_back(Rat());
		}
		mCurrDungeon = new Dungeon("NULL", 0);
		mWarriorLevel = 1;
		mArcherLevel = 1;
		mFlamethrowerLevel = 1;
		mShieldbearerLevel = 1;
		starvation = 4;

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

	void Save();

	void Load();

	void CountRats();

	void ReturnFromDungeon();
};

