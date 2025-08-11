#pragma once

#include <memory>

class IScene
{
public:
	virtual ~IScene() = default;

	virtual void Start() = 0;
	
	// シーンの更新を行い、次のシーンを返す
	virtual std::unique_ptr<IScene> Update(bool& is_game_running) = 0;

	virtual void Draw() const = 0;
};
