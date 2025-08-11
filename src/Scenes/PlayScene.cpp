#include <memory>
#include <stdio.h>
#include <conio.h>
#include <math.h>
#include <windows.h>

#include "../Core/IScene.h"
#include "PlayScene.h"
#include "ResultScene.h"
#include "../Characters/Player.h"
#include "../Characters/Enemy.h"
#include "../Core/PoolAllocator.h"

PlayScene::PlayScene()
{
	enemies_.fill(nullptr);
}

void PlayScene::Start()
{
	Enemy* enemy_ptr[GameData::kENEMY_NUM];

	for (size_t i = 0; i < GameData::kENEMY_NUM; ++i)
	{
		enemy_ptr[i] = enemy_allocator_.Alloc();
		if (nullptr == enemy_ptr[i])
		{
			printf("Failed to allocate enemy %zu\n", i);
			return;
		}
		new (enemy_ptr[i]) Enemy(GameData::kEnemyStartPos[i].x, GameData::kEnemyStartPos[i].y);
		this->enemies_[i] = enemy_ptr[i];
	}
}

std::unique_ptr<IScene> PlayScene::Update(bool& is_game_running)
{
	(void)is_game_running;

	// プレイヤーからの操作受付
	player.KeyboardInput();

	// プレイヤー移動後のプレイヤー死亡チェック
	if (IsPlayerDead())
	{
		printf("\x1b[H\x1b[2J"); // 画面クリア
		printf("\n\n\n       Game Over!\n");
		return std::make_unique<ResultScene>(); // 結果シーンに遷移
	}
	else if (IsPlayerGoaled())
	{
		printf("\x1b[H\x1b[2J"); // 画面クリア
		printf("\n\n\n       Game Clear!\n");
		return std::make_unique<ResultScene>(); // 結果シーンに遷移
	}

	// 敵の移動アルゴリズム実行
	for (Enemy* enemy : enemies_)
	{
		if (enemy != nullptr)
		{
			enemy->Move(); // 敵の移動処理を呼び出す
		}
	}

	// 敵移動後のプレイヤー死亡チェック
	if (IsPlayerDead())
	{
		printf("\x1b[H\x1b[2J"); // 画面クリア
		printf("\n\n\n       Game Over!\n");
		return std::make_unique<ResultScene>(); // 結果シーンに遷移
	}

	return nullptr;
}

void PlayScene::Draw() const
{
	for (int y = 0; y < GameData::kMAP_HEIGHT; ++y)
	{
		std::string line_buffer;
		for (int x = 0; x < GameData::kMAP_WIDTH; ++x)
		{
			// マンハッタン距離2の範囲を計算
			const bool isVisible = (std::abs(x - player.GetX()) + std::abs(y - player.GetY()) <= 2);

			// デバッグ用(すべてのタイルを表示)
			//const bool isVisible = true;
			
			if (isVisible)
			{
				line_buffer += GameData::map[y][x];
			}
			else
			{
				line_buffer += ' ';
			}
		}
		printf("%s\n", line_buffer.c_str());
	}

	player.Draw();

	for (const auto* enemy : enemies_)
	{
		if (enemy)
		{
			// 敵の描画判定も同じくマンハッタン距離で行う
			const bool isEnemyVisible = (std::abs(enemy->GetX() - player.GetX()) +
				std::abs(enemy->GetY() - player.GetY()) <= 2);

			// デバッグ用(すべての敵を表示)
			//const bool isEnemyVisible = true;
			
			if (isEnemyVisible)
			{
				enemy->Draw();
			}
		}
	}

	GameData::DrawGoal(); // ゴールの描画
}

bool PlayScene::IsPlayerDead() const
{
	// プレイヤーの座標を取得
	const int playerX = player.GetX();
	const int playerY = player.GetY();

	// 全ての敵をループでチェック
	for (const Enemy* enemy : enemies_)
	{
		// 敵ポインタが有効か確認
		if (enemy != nullptr)
		{
			// 敵とプレイヤーの座標が一致したら true を返す
			if (enemy->GetX() == playerX && enemy->GetY() == playerY)
			{
				return true;
			}
		}
	}
	// どの敵とも重なっていなければ false を返す
	return false;
}

bool PlayScene::IsPlayerGoaled() const
{
	const char currentTile = GameData::map[player.GetY()][player.GetX()];

	// そのタイルがゴール('G')かどうかを返す
	return currentTile == 'G';
}
