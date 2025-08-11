#pragma once

#include <iostream>
#include <array>
#include <string>

namespace GameData
{	
	constexpr int kMAP_WIDTH		= 32;	// ゲーム画面の幅
	constexpr int kMAP_HEIGHT	= 24;	// ゲーム画面の高さ
	constexpr int kENEMY_NUM	= 16;	// 敵の数

	struct Point
	{
		int x;	// X座標
		int y;	// Y座標
	};

	constexpr Point kPlayerStartPos = {2, 22};	// プレイヤーの初期座標

	// 複数の敵の初期座標
	constexpr std::array<Point, kENEMY_NUM> kEnemyStartPos =
	{
		Point{11,  1},
		Point{22,  1},
		Point{ 2,  5},
		Point{21,  7},
		Point{26, 10},
		Point{22, 13},
		Point{ 7, 16},
		Point{14, 17},
		Point{27, 19},
		Point{12, 20},
		Point{ 6,  8},
		Point{14, 11},
		Point{18, 16},
		Point{ 7, 21},
		Point{20, 22},
		Point{19,  3},
	};

	constexpr Point kGoalPos = {9, 6};	// ゴールの座標

	extern const std::array<std::string, kMAP_HEIGHT> title;
	extern const std::array<std::string, kMAP_HEIGHT> map;
	extern const std::array<std::string, kMAP_HEIGHT> enemy_walk_rout_map;

	void DrawMap(const std::array<std::string, kMAP_HEIGHT>&);
	void DrawGoal();
}
