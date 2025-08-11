#pragma once

class ResultScene : public IScene
{
private:
	int i = 0; // ƒL[“ü—Í’l

public:
	ResultScene() = default;
	~ResultScene() override = default;

	void Start() override;
	std::unique_ptr<IScene> Update(bool&) override;
	void Draw() const override;
};
