#pragma once

#include "../Data/GameData.h"

class Player
{
private:
	int x = 0; // X座標
	int y = 0; // Y座標
	int i = 0; // キー入力値

	void CoordinateUpdate(int, int);

public:
	Player() : x(GameData::kPlayerStartPos.x), y(GameData::kPlayerStartPos.y) {}
	~Player() = default;

	int GetX() const { return x; }
	int GetY() const { return y; }
	void KeyboardInput();
	void Draw() const;
};
