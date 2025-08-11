#include <memory>
#include <Windows.h>
#include <stdio.h>
#include <conio.h>

#include "../Core/IScene.h"
#include "TitleScene.h"
#include "PlayScene.h"
#include "../Data/GameData.h"

void TitleScene::Start() {}

void TitleScene::Draw() const
{
	GameData::DrawMap(GameData::title);
}

std::unique_ptr<IScene> TitleScene::Update(bool& is_game_running)
{
	i = _getch(); // キー入力待ち

	// qキーが押された場合は終了
	if (i == 'q' || i == 'Q')
	{
		printf("\x1b[H\x1b[2J"); // 画面クリア
		is_game_running = false; // ゲーム終了
	}

	return std::make_unique<PlayScene>();
}
