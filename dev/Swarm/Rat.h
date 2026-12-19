#pragma once
#include <string>
#include <iostream>



class Rat
{
	int mHealth;
	int mDamage;
	bool mRanged;
	std::string mSpecialization;
	bool pregnant;
	bool baby;
	int pregTimer;
	int babyTimer;
	bool mDead;

public:

	Rat(int health = 5, int damage = 3, bool ranged = false, std::string specialization = "None", bool preggers = false, bool bab = false, int babytimer = 0) {
		mHealth = health;
		mDamage = damage;
		mRanged = ranged;
		mSpecialization = specialization;
		pregnant = preggers;
		baby = bab;
		pregTimer = 0;
		babyTimer = babytimer;
		mDead = false;
	};

	int getSpeed();

	void growUp();

	int getHealth();

	void setHealth(int heal);

	int getDamage();

	bool getRanged();

	std::string getSpecialization();

	void gestate();

	void newBorn();

	void preggers();

	bool getPreg();

	bool getBaby();

	void Levelup(std::string spec, int level);

	void TrainArcher(int level);

	void TrainFlamethrower(int level);

	void TrainWarrior(int level);

	void TrainShieldbearer(int level);

	void TakeDamage(int damage);

	bool getDead();
};

