#include "Player.h"

int Player::getScore() const
{
	return score;
}

void Player::addScore(int points)
{
	score += points;
}
