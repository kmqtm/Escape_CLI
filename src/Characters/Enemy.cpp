#include "Enemy.h"
#include "../Data/GameData.h"

void Enemy::Draw() const
{
	// Eの字を赤色で表示
	printf("\x1b[31m"); // 赤色に設定
	printf("\x1b[%d;%dHE", y + 1, x + 1); // 現在の座標に'E'を表示
	printf("\x1b[0m"); // 色をリセット
}

void Enemy::Move()
{
	// 上，右，下，左の順に方向を定義
	const std::array<GameData::Point, 4> directions = { {{0, -1}, {1, 0}, {0, 1}, {-1, 0}} };

	for (const auto& dir : directions)
	{
		int new_x = x + dir.x;
		int new_y = y + dir.y;

		// 「移動先が順路'~'である」かつ「移動先が１つ前の行動時に居た場所ではない」
		if (GameData::enemy_walk_rout_map.at(new_y).at(new_x) == '~' &&
			(prev_pos.y != new_y || prev_pos.x != new_x))
		{
			// 前の座標を保存
			prev_pos = {x, y};
			// 座標更新
			x = new_x;
			y = new_y;
			return; // 一度移動したら終了
		}
	}
	// 前の座標を保存
	prev_pos = {x, y};
}

const Enemy& Enemy::operator=(const Enemy & rhs){
	if (this != &rhs)
	{
		x = rhs.x;
		y = rhs.y;
	}
	return *this;
}