#pragma once
#include "Player.h"
class HumanPlayer : public Player
{
public:
	Card* pickCard(const std::vector<Card*>& hand) override;
};

