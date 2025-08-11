#pragma once

#include <memory>

#include "IScene.h"

class Game {
private:
	std::unique_ptr<IScene> current_scene_;
	bool is_running_ = true;

public:
	Game();
	~Game();

	void run();
};
