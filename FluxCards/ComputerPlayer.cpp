#include "ComputerPlayer.h"
#include <iostream>
#include <random>

Card* ComputerPlayer::pickCard(const std::vector<Card*>& hand)
{
	std::cout << "Computer is selecting a card." << std::endl;

	if (hand.empty()) {
		return nullptr;
	}
	std::random_device rd;
	std::mt19937 generator(rd());

	std::uniform_int_distribution<int> distribution(
		0, static_cast<int>(hand.size()) - 1);

	int index = distribution(generator);

	return hand[index];
}