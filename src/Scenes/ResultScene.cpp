#include <memory>
#include <stdio.h>
#include <conio.h>

#include "../Core/IScene.h"
#include "ResultScene.h"
#include "TitleScene.h"

void ResultScene::Start()
{
	printf("\n\n  Press [Enter] to return\n   to the title.\n");
}

std::unique_ptr<IScene> ResultScene::Update(bool& is_game_running)
{
	(void)is_game_running;

	i = _getch(); // キー入力待ち

	if (i != '\r' && i != '\n')
	{
		return nullptr; // Enter以外のキーが押された場合は何もしない
	}
	else if (i == '\r' || i == '\n')
	{
		printf("\x1b[H\x1b[2J"); // 画面クリア
		return std::make_unique<TitleScene>();
	}

	return nullptr;
}

void ResultScene::Draw() const
{
}
