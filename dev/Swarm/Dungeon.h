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
	COIN,
	NUGGET,
	DOLLARBILL,
	BIRDEGG,
	DOGTOOTH,
	REPTILEEGG,
	SCALYHIDE,
	POTATO,
	TOMATO,
	CORN,
	TURTLESHELL,
	SKINKTAIL,
	GATOREGG,
	DRUMSTICK,
	DOGMEAT,
	WOLFMEAT,
	WOLFTOOTH,
	EAGLEFEATHER,
	BEETLESHELL,
	CROWN,
	SILVERFISHCARCASS,
	CENTIPEDESHELL,
	MOLENOSE,
};


struct Room {
	std::vector<Enemy*> enemies;
	bool active = false;
	bool entered = false;
	bool currRoom = false;
	bool bossRoom = false;
	std::vector<Loot> lootVec;
	bool shieldsRaised = false;
	bool arrowsLit = false;
	bool warCry = false;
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

	void setType(std::string type);

	int getDifficulty();

	void setParty(std::vector<Rat*> party);

	void displayMap();

	bool NavigateDungeon();

	void RunDungeon();

	void Combat(Room* room);

	void LootRoom(Room* room);

	int inputCheck(int num);

	void Scattershot(Room* room);

	void FocusFire(Room* room);

	void LightEmUp(Room* room);

	void LightArrows(Room* room);

	void offWithTheirHead(Room* room);

	void WarCry(Room* room);

	void RaiseShields(Room* room);

	void ShieldBash(Room* room);

	void RatDeadCheck();

	void EnemyDeadCheck(Room* room);

	void CountParty();

	void GenerateEnemies(std::vector<Room*> activerooms);

	void GenerateBoss(Room* room);

	void CountLoot(std::vector<Loot> thegoods);
};

