#include "Game.h"
#include "../Scenes/TitleScene.h"

Game::Game() : current_scene_(std::make_unique<TitleScene>()) {}

Game::~Game() = default;

void Game::run()
{
	if (current_scene_)
	{
		current_scene_->Start();
	}

	while (is_running_) // current_scene_がnullptrでない限りループ
	{
		printf("\x1b[H");		// カーソルを左上に移動
		current_scene_->Draw();	// 現在のシーンを描画

		std::unique_ptr<IScene> nextScene = current_scene_->Update(is_running_);

		if (nextScene)
		{
			current_scene_ = std::move(nextScene);

			// 新しくなった現在のシーンの開始処理を呼び出す
			if (current_scene_) {
				current_scene_->Start();
			}
		}
	}
}