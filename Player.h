#pragma once
#include "Vector2.h"
#include "Bullet.h"

class Player {
public:
	Vector2 position_;
	float speed_;
	float radius_;

	Player();
	~Player();

	static const int kMaxBullets = 20;
	PlayerBullet bullets[kMaxBullets];
	int shotCoolTime = 0;

	void Update(const char* keys);
	void Draw();
};