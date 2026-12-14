#include "Enemy.h"

int Enemy::getEnemyHealth() {
	return mHealth;
};

int Enemy::getEnemyDamage() {
	return mDamage;
};

bool Enemy::getCleave() {
	return mCleave;
};

bool Enemy::getFlying() {
	return mFlying;
};

std::string Enemy::getName() {
	return mName;
};

bool Enemy::getDead() {
	return mDead;
}

void Enemy::takeDamage(int dmg) {
	mHealth = mHealth - dmg;
	if (mHealth <= 0) {
		mDead = true;
	}
}

int Enemy::getStunned() {
	return mStunned;
};

int Enemy::getStunres() {
	return mStunres;
};

void Enemy::Stunned() {
	mStunned = mStunned + 2;
	mStunres = mStunres + 40;
};

void Enemy::StunTimer() {
	mStunned--;
}