#pragma once
class Player
{
private:
	int score = 0;

public:
	int getScore() const;
	void addScore(int points);
	virtual ~Player() = default;
};

