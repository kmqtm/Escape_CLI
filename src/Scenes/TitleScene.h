#pragma once

#include <array>

class TitleScene : public IScene
{
private:
	int i = 0; // ƒL[“ü—Í’l
	
public:
	TitleScene() = default;
	~TitleScene() override = default;

	void Start() override;
	std::unique_ptr<IScene> Update(bool&) override;
	void Draw() const override;
};
