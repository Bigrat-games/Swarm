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
	std::vector<Enemy> enemies;
	bool active = false;
	bool entered = false;
	bool currRoom = false;
	bool bossRoom = false;
	std::vector<Loot> lootVec;
	bool shieldsRaised = false;
	bool arrowsLit = false;
	bool warCry = false;


	void AddEnemy(Enemy enemy) {
		enemies.push_back(enemy);
	}

};

class Dungeon
{

	std::vector<Room*> mMap;

	std::vector<Rat> mParty;

	int mDifficulty;

	std::string mType;

	std::vector<Loot> collectedLoot;

	int totalfood;

	int totalgold;
	

public:

	Dungeon(std::string type, int difficulty) {
		mType = type;
		mDifficulty = difficulty;
	}

	void generateMap();

	std::vector<Room*> getMap();

	std::vector<Rat> getParty();

	std::string getType();

	void setType(std::string type);

	int getDifficulty();

	void setDifficulty(int diff);

	void setParty(std::vector<Rat> party);

	void displayMap();

	void AddToParty(Rat rat);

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

	void GenerateEnemies();

	void GenerateBoss(Room* room);

	void CountLoot(std::vector<Loot> thegoods);

	void Continue();

	void DisplayEnemies(Room* room);

	int getFood();

	int getGold();

	void nextFloor();

	std::vector<Loot> getLoot();
};

