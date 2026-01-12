#include "Bullet.h"
#include <Novice.h>
#include "Player.h"

// 静的メンバ変数
int PlayerBullet::BulletCount = 0;

PlayerBullet::PlayerBullet() {
	position_ = {0.0f,0.0f}; // プレイヤーの位置から
	radius_ = 5.0f;
	speed_ = 10.0f;
	isActive_ = false;
}

void PlayerBullet::Update() {
	if (isActive_) {
		position_.y -= speed_;
		if(position_.y <= 0.0f - radius_) {
			isActive_ = false;
			BulletCount--;
		}
	}
}

void PlayerBullet::Shot(Vector2 position) {
	if (!isActive_) {
		position_ = position;
		isActive_ = true;
		BulletCount++;
	}
}

void PlayerBullet::Draw() {
	if (isActive_) {
		Novice::DrawEllipse(
			static_cast<int>(position_.x),
			static_cast<int>(position_.y),
			static_cast<int>(radius_),
			static_cast<int>(radius_),
			0.0f,
			0xFF0000FF,
			kFillModeSolid
		);
	}
}