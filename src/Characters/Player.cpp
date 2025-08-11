#include <conio.h>

#include "Player.h"
#include "../Data/GameData.h"

void Player::KeyboardInput()
{
	i = _getch(); // キー入力待ち

	switch (i)
	{
	case '2':
	case 's':
		CoordinateUpdate(0, 1);
		break;
	case '4':
	case 'a':
		CoordinateUpdate(-1, 0);
		break;
	case '6':
	case 'd':
		CoordinateUpdate(1, 0);
		break;
	case '8':
	case 'w':
		CoordinateUpdate(0, -1);
		break;
	case 224: // 矢印キーのプレフィックス
		i = _getch();
		switch (i)
		{
		case 72: // 上矢印
			CoordinateUpdate(0, -1);
			break;
		case 80: // 下矢印
			CoordinateUpdate(0, 1);
			break;
		case 75: // 左矢印
			CoordinateUpdate(-1, 0);
			break;
		case 77: // 右矢印
			CoordinateUpdate(1, 0);
			break;
		}
		break;
	}
}

void Player::CoordinateUpdate(int dx, int dy) {
	if (GameData::map.at(y + dy).at(x + dx) == '#') return; // 壁にぶつかる場合は移動しない

	x += dx;
	y += dy;
}

void Player::Draw() const {
	printf("\x1b[%d;%dH@", y+1, x+1); // 現在の座標に'@'を表示
}
