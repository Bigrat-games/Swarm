#pragma once
#include "Rat.h"
#include "Enemy.h"
#include <vector>
#include <ctime>
#include <cstdlib>
#include <iostream>


struct Room {
	std::vector<Enemy*> enemies;
	std::vector<Rat*> rats;
	bool active = false;
	bool entered = false;
	bool currRoom;
};

class Dungeon
{

	std::vector<Room*> mMap;

	std::vector<Rat*> mParty;

	int mDifficulty;

	std::string mType;

	

public:

	Dungeon(std::vector<Rat*> party, std::string type, int difficulty) {
		mParty = party;
		mType = type;
		mDifficulty = difficulty;
		generateMap();
	}

	void Destructor() {
		for (int i = 0; i < mMap.size(); i++) {
			for (int o = 0; o < mMap.at(i)->enemies.size(); o++) {
				delete mMap.at(i)->enemies.at(o);
				mMap.at(i)->enemies.at(o) = nullptr;
			}
			mMap.at(i)->enemies.clear();

			for (int o = 0; o < mMap.at(i)->rats.size(); o++) {
				delete mMap.at(i)->rats.at(o);
				mMap.at(i)->rats.at(o) = nullptr;
			}
			mMap.at(i)->rats.clear();

			delete mMap.at(i);
			mMap.at(i) = nullptr;
		}

		mMap.clear();

		for (int i = 0; i < mParty.size(); i++) {
			delete mParty.at(i);
			mParty.at(i) = nullptr;
		}

		mParty.clear();
	}

	Dungeon& operator=(Dungeon oldDungeon) {
		for (int i = 0; i < oldDungeon.getParty().size(); i++) {
			mParty.push_back(oldDungeon.getParty().at(i));
		}
		mType = oldDungeon.getType();
		mDifficulty = oldDungeon.getDifficulty();
		for (int i = 0; i < oldDungeon.getMap().size(); i++) {
			mMap.push_back(oldDungeon.getMap().at(i));
		}
	}

	void generateMap();

	std::vector<Room*> getMap();

	std::vector<Rat*> getParty();

	std::string getType();

	int getDifficulty();

	void setParty(std::vector<Rat*> party);

	void displayMap();

};

