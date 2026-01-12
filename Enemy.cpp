#include "Enemy.h"
#include <Novice.h>

// 静的メンバ変数
int Enemy::EnemyCount = 0;
bool Enemy::isAlive_ = true;

Enemy::Enemy(Vector2 position, float speed) {
	if (isAlive_) {
		EnemyCount++; // 出現したらカウント

		position_ = position;
		speed_ = speed;
		radius_ = 20.0f;
	}
}

Enemy::~Enemy() {
	EnemyCount--;
}

void Enemy::Update() {
	if (isAlive_) {
		position_.x += speed_;
		if (position_.x > 1280.0f - radius_ || position_.x < 0.0f + radius_) {
			speed_ *= -1.0f;
		}
	}
}

void Enemy::HitCheck() {
	if (isAlive_) { // すでに死んでいる場合は何もしない
		isAlive_ = false;
		EnemyCount = 0;
	}
}

void Enemy::Reset() {
	isAlive_ = true;
	EnemyCount = 2;
}

void Enemy::Draw() {
	if (isAlive_) {
		Novice::DrawEllipse(
			static_cast<int>(position_.x),
			static_cast<int>(position_.y),
			static_cast<int>(radius_),
			static_cast<int>(radius_),
			0.0f,
			0x00FF00FF,
			kFillModeSolid
		);
	}
}