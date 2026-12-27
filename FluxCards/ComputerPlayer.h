#pragma once
#include "Player.h"

// Derived class responsible for computer-controlled card selection
class ComputerPlayer : public Player
{
public:
	Card* pickCard(const std::vector<Card*>& hand) override;
};

