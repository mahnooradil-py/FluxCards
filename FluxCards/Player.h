#pragma once
#include "Card.h"
#include <vector>

class Player
{
private:
	int score = 0;

public:
	int getScore() const;
	void addScore(int points);
	virtual Card* pickCard(const std::vector<Card*>& hand) = 0;
};

