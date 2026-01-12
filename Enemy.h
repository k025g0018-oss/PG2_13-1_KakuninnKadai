#pragma once
#include "Vector2.h"
#include <Novice.h>

class Enemy {
private:
	Vector2 position_;
	float speed_;
	float radius_;
	static bool isAlive_;

public:
	static int EnemyCount; // 敵の総数

	// コンストラクタ
	Enemy(Vector2 position,float speed);

	// デストラクタ
	~Enemy();

	// 更新処理
	void Update();

	// 当たり判定
	void HitCheck();

	// リセット
	static void Reset();

	// 描画処理
	void Draw();

	// ゲッター
	Vector2 GetPosition() {
		return position_;
	}

	float GetRadius() {
		return radius_;
	}

	bool GetIsAlive() {
		return isAlive_;
	}
};