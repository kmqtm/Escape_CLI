#include <windows.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <io.h>
#include <conio.h>
#include <stdio.h>

#include "Core/Game.h"

/* 
 * 反省or改善点:
 * ・ゴールの位置座標を設定しているが，そのデータをゴール判定に使用していないのが妙な設計になってしまっている
 * ・敵の移動アルゴリズムとしてプレイヤーの追尾を実装したかった
 * ・PlaySceneからResultSceneへの遷移時に，「クリアorゲームオーバー」のデータを受け渡して結果を表示するように実装したかった
 * ・ゲームが用いるデータを GameData.h にまとめたが，jsonやxmlなどの外部ファイルから読み込むような実装にしたかった
 * ・ツールやデバッグ用機能を実装したかった(マップのエディットツール，デバッグ時にメモリアロケーターのuserを辿れるようにする，など)
 * ・道を照らすアイテムや，回収するとスコアが上がるシステムを実装したかった
 * ・プレイヤーが動ける歩数に制限をかけることで，敵を避けながらも，早く先へ進まなければならない動機を追加しても良かった
 */

int main()
{
	// エスケープシーケンスを有効に
	HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD mode = 0;
	GetConsoleMode(hStdOut, &mode);
	SetConsoleMode(hStdOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

	// カーソルを消す
	printf("\x1b[?25l");

	Game game;
	game.run();

	// カーソルを表示
	printf("\x1b[?25h");
	return EXIT_SUCCESS;
}
