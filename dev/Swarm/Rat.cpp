#include "Rat.h"

int Rat::getHealth() {
	return mHealth;
};

void Rat::setHealth(int heal) {
	mHealth = heal;
}

int Rat::getDamage() {
	return mDamage;
};

bool Rat::getRanged() {
	return mRanged;
};

std::string Rat::getSpecialization() {
	return mSpecialization;
};

void Rat::growUp() {
	babyTimer--;
	if (babyTimer == 0) {
		baby = false;
	}
}

void Rat::gestate() {
	pregTimer--;
	if (pregTimer == 0) {
		pregnant = false;
	}
}

void Rat::newBorn() {
	baby = true;
	babyTimer = 2;
}

void Rat::preggers() {
	pregnant = true;
	pregTimer = 2;
}

bool Rat::getPreg() {
	return pregnant;
};

bool Rat::getBaby() {
	return baby;
};

void Rat::Levelup(std::string spec, int level) {
	if (spec == mSpecialization) {
		mHealth = mHealth * level;
		mDamage = mDamage * level;
	}
};

void Rat::TrainArcher(int level) {
	mSpecialization = "Archer";
	mHealth = 5 * level;
	mDamage = 7 * level;
	mRanged = true;
};

void Rat::TrainFlamethrower(int level) {
	mSpecialization = "Flamethrower";
	mHealth = 7 * level;
	mDamage = 3 * level;
	mRanged = true;
};

void Rat::TrainWarrior(int level) {
	mSpecialization = "Warrior";
	mHealth = 13 * level;
	mDamage = 15 * level;
};

void Rat::TrainShieldbearer(int level) {
	mSpecialization = "Shieldbearer";
	mHealth = 20 * level;
	mDamage = 1 * level;
};

void Rat::TakeDamage(int damage) {
	mHealth = mHealth - damage;
	std::cout << "A " << mSpecialization << " took " << damage << " damage!\n";
	if (mHealth <= 0) {
		mDead = true;
		std::cout << "You lost a " << mSpecialization << "!\n";
	}
};

bool Rat::getDead() {
	return mDead;
}