#include "Player.h"
#include <Novice.h>

Player::Player() {
	position_ = {600.0f, 600.0f};
	speed_ = 5.0f;
	radius_ = 20.0f;
	shotCoolTime = 0;
}

Player::~Player() {
}

void Player::Update(const char* keys) {
	if(keys[DIK_A]) {
		position_.x -= speed_;
	}

	if(keys[DIK_D]) {
		position_.x += speed_;
	}

	if(keys[DIK_W]) {
		position_.y -= speed_;
	}

	if(keys[DIK_S]) {
		position_.y += speed_;
	}

	if (position_.x > 1280.0f - radius_) {
		position_.x = 1280.0f - radius_;
	} else if (position_.x < 0.0f + radius_) {
		position_.x = 0.0f + radius_;
	}

	if(position_.y > 720.0f - radius_) {
		position_.y = 720.0f - radius_;
	} else if (position_.y < 0.0f + radius_) {
		position_.y = 0.0f + radius_;
	}

	if (shotCoolTime > 0) {
		shotCoolTime--;
	}

	// 発射処理
	if (keys[DIK_SPACE] && shotCoolTime <= 0) {
		for (int i = 0; i < kMaxBullets; i++) {
			if (!bullets[i].GetIsActive()) { // 空いている弾を探す
				bullets[i].Shot(position_);
				shotCoolTime = 10;
				break;
			}
		}
	}

	// 全ての弾を更新
	for (int i = 0; i < kMaxBullets; i++) {
		bullets[i].Update();
	}
}

void Player::Draw() {
	Novice::DrawEllipse(
		static_cast<int>(position_.x),
		static_cast<int>(position_.y),
		static_cast<int>(radius_),
		static_cast<int>(radius_),
		0.0f,
		0xFFFFFFFF,
		kFillModeSolid
	);

	// プレイヤーが持っている弾を描画
	for (int i = 0; i < kMaxBullets; i++) {
		bullets[i].Draw();
	}
}