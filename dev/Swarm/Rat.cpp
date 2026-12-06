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

int Rat::getSpeed() {
	return mSpeed;
};

Loot Rat::getLoot() {
	return mLoot;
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
