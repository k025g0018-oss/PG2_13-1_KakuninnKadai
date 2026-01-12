#include <Novice.h>
#define _USE_MATH_DEFINES
#include <assert.h>
#include <math.h>

#include "Vector2.h"
#include "Enemy.h"
#include "Player.h"
#include "Bullet.h"

const char kWindowTitle[] = "LC1B_21_タヤ_ナオユキ_タイトル";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	//////////
	/// 変数の宣言
	//////////

	// 画面
	Vector2 screenSize;
	screenSize.x = 1280.0f;
	screenSize.y = 720.0f;

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, static_cast<int>(screenSize.x), static_cast<int>(screenSize.y));

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	// 自機
	Player player;

	// 敵
	Enemy enemyA({100.0f, 100.0f}, 8.0f);
	Enemy enemyB({400.0f, 300.0f}, -5.0f);

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		//////////
		/// 自機
		//////////

		player.Update(keys);

		//////////
		/// 敵
		//////////

		enemyA.Update();
		enemyB.Update();

		if (keys[DIK_R]) {
			Enemy::Reset();
		}

		//////////
		/// 当たり判定
		//////////

		// 自機の弾と敵
		for (int i = 0; i < player.kMaxBullets; i++) {
			if (player.bullets[i].GetIsActive()) {
				// 敵Aとの判定
				float dxA = enemyA.GetPosition().x - player.bullets[i].GetPosition().x;
				float dyA = enemyA.GetPosition().y - player.bullets[i].GetPosition().y;
				float distA = sqrtf(dxA * dxA + dyA * dyA);

				// 敵Bとの判定
				float dxB = enemyB.GetPosition().x - player.bullets[i].GetPosition().x;
				float dyB = enemyB.GetPosition().y - player.bullets[i].GetPosition().y;
				float distB = sqrtf(dxB * dxB + dyB * dyB);

				// どちらかに当たったら
				if (distA < enemyA.GetRadius() + player.bullets[i].GetRadius() ||
					distB < enemyB.GetRadius() + player.bullets[i].GetRadius()) {
					enemyA.HitCheck(); // すべて消す(static)
				}
			}


		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		//////////
		/// 敵
		//////////

		enemyA.Draw();
		enemyB.Draw();

		//////////
		/// 自機
		//////////

		player.Draw(); // 自機と自機が持ってる弾が描画される

		//////////
		/// デバッグ処理
		//////////

		Novice::ScreenPrintf(10, 10, "Enemy Count: %d", Enemy::EnemyCount);
		Novice::ScreenPrintf(10, 30, "Bullet Count: %d", PlayerBullet::BulletCount);

		Novice::ScreenPrintf(800, 10, "WASD: Move");

		// 敵の生存状況
		Novice::ScreenPrintf(10, 60, "EnemyA Alive: %s", enemyA.GetIsAlive() ? "TRUE" : "FALSE");
		Novice::ScreenPrintf(10, 80, "EnemyB Alive: %s", enemyB.GetIsAlive() ? "TRUE" : "FALSE");

		// たーま
		for (int i = 0; i < player.kMaxBullets; i++) {
			Novice::ScreenPrintf(200, 10 + (i * 20), "Bullet[%d] Active: %s", i,
				player.bullets[i].GetIsActive() ? "ON" : "OFF");
		}

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
