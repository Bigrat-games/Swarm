#pragma once
#include "Rat.h"
#include "Enemy.h"
#include <vector>
#include <ctime>
#include <cstdlib>
#include <iostream>
#include <random>

enum Loot {
	ROACHEGGS,
	ROACHCARCASS,
	BIRDMEAT,
	NONE,
	COIN,
	NUGGET,
	DOLLARBILL,
	BIRDEGG,
	DOGTOOTH,
	REPTILEEGG,
	POTATO,
	TOMATO,
	CORN,
	DRUMSTICK,
	DOGMEAT,
	WOLFMEAT,
	WOLFTOOTH,
	EAGLEFEATHER,
	BEETLESHELL,
	CROWN,
	SILVERFISHCARCASS,
	CENTIPEDESHELL,
	CRICKETCARCASS,
	BEETLEHORN,
	MOLENOSE,
	MINNOW,
	SALMON,
};


struct Room {
	std::vector<Enemy*> enemies;
	std::vector<Rat*> rats;
	bool active = false;
	bool entered = false;
	bool currRoom = false;
	bool bossRoom = false;
	std::vector<Loot> lootVec;
};

class Dungeon
{

	std::vector<Room*> mMap;

	std::vector<Rat*> mParty;

	int mDifficulty;

	std::string mType;

	std::vector<Loot> collectedLoot;

	

public:

	Dungeon(std::vector<Rat*> party, std::string type, int difficulty) {
		for (int i = 0; i < party.size(); i++) {
			mParty.push_back(party.at(i));
		}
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
			

			for (int o = 0; o < mMap.at(i)->rats.size(); o++) {
				delete mMap.at(i)->rats.at(o);
				mMap.at(i)->rats.at(o) = nullptr;
			}
			

			delete mMap.at(i);
			mMap.at(i) = nullptr;
		}

		mMap.clear();

		for (int l = 0; l < mParty.size(); l++) {
			delete mParty.at(l);
			mParty.at(l) = nullptr;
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

