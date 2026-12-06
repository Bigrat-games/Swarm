#pragma once
#include <string>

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

class Rat
{
	int mHealth;
	int mDamage;
	bool mRanged;
	std::string mSpecialization;
	int mSpeed;
	Loot mLoot;
	bool pregnant;
	bool baby;
	int pregTimer;
	int babyTimer;

public:

	Rat(int health = 5, int damage = 3, bool ranged = false, std::string specialization = "None", int speed = 4, bool preggers = false, bool bab = false, int babytimer = 0) {
		mHealth = health;
		mDamage = damage;
		mRanged = ranged;
		mSpecialization = specialization;
		mSpeed = speed;
		mLoot = NONE;
		pregnant = preggers;
		baby = bab;
		pregTimer = 0;
		babyTimer = babytimer;
	};

	int getSpeed();

	void growUp();

	int getHealth();

	void setHealth(int heal);

	int getDamage();

	bool getRanged();

	std::string getSpecialization();

	Loot getLoot();

	void gestate();

	void newBorn();

	void preggers();

	bool getPreg();

	bool getBaby();
};

