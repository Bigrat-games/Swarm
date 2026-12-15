#pragma once
#include <string>
#include <iostream>
class Enemy
{

	int mHealth;
	int mDamage;
	bool mCleave;
	bool mFlying;
	std::string mName;
	bool mDead;
	int mStunned;
	int mStunres;

public:

	Enemy(int health = 1, int damage = 1, bool cleave = false, bool flying = false, std::string name = "Roach") {
		mHealth = health;
		mDamage = damage;
		mFlying = flying;
		mCleave = cleave;
		mName = name;
		mDead = false;
		mStunned = 0;
		mStunres = 0;
	}

	

	int getEnemyHealth();

	int getEnemyDamage();

	bool getCleave();

	bool getFlying();

	bool getDead();

	std::string getName();

	int getStunned();

	int getStunres();

	void Stunned();

	void takeDamage(int dmg);

	void StunTimer();

};

