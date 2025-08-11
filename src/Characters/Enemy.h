#pragma once

#include "../Data/GameData.h"

class Enemy
{
private:
	int x = 0; // X座標
	int y = 0; // Y座標

	GameData::Point prev_pos = {-1, -1}; // 前の座標 

	void CoordinateUpdate(int, int);

public:
	Enemy() : x(0), y(0) {}
	Enemy(int ix, int iy) : x(ix), y(iy) {}
	~Enemy() = default;

	const Enemy& operator=(const Enemy&);

	int GetX() const { return x; }
	int GetY() const { return y; }
	void Draw() const;
	void Move(); // 敵の移動処理
};
