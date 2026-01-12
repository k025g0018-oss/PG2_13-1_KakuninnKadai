#pragma once
#include "Vector2.h"
#include <Novice.h>

class Bullet {
protected:
	Vector2 position_;
	float radius_;
	float speed_;
	bool isActive_;

};

class PlayerBullet : public Bullet {
public:
	static int BulletCount; // 撃たれたらカウントを増やす
	PlayerBullet();

	//~PlayerBullet();

	// 飛ぶだけの処理
	void Update();
	// 発射処理
	void Shot(Vector2 position);

	void Draw();

	// ゲッター
	Vector2 GetPosition() {
		return position_; 
	}

	float GetRadius() {
		return radius_; 
	}

	bool GetIsActive() { 
		return isActive_;
	}
};

class EnemyBullet : public Bullet {
public:
};