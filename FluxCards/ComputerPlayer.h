#pragma once
#include "Player.h"

class ComputerPlayer : public Player
{
public:
	Card* pickCard(const std::vector<Card*>& hand) override;
};

