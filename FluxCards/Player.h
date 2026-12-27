#pragma once
#include "Card.h"
#include <vector>

// Abstract base class for human and computer players
class Player
{
private:
	// Encapsulate the player's score
	int score = 0;

public:
	// Retrieve the current score without modifying it
	int getScore() const;
	void addScore(int points);
	// Require derived classes to implement their own card selection
	virtual Card* pickCard(const std::vector<Card*>& hand) = 0;
};

