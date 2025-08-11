#pragma once

#include "../Data/GameData.h"
#include "../Characters/Player.h"
#include "../Characters/Enemy.h"
#include "../Core/PoolAllocator.h"

class PlayScene : public IScene
{
private:
	Player player;

	PoolAllocator<Enemy, GameData::kENEMY_NUM> enemy_allocator_;
	std::array<Enemy*, GameData::kENEMY_NUM> enemies_;

public:
	PlayScene();
	~PlayScene() override = default;

	void Start() override;
	std::unique_ptr<IScene> Update(bool&) override;
	void Draw() const override;

	bool IsPlayerDead() const;
	bool IsPlayerGoaled() const;
};
