#pragma once
#include "Player.h"

// Derived class responsible for human-controlled card selection
class HumanPlayer : public Player
{
public:
	Card* pickCard(const std::vector<Card*>& hand) override;
};

