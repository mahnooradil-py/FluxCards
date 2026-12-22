#include "HumanPlayer.h"
#include <iostream>
#include <limits>

Card* HumanPlayer::pickCard(const std::vector<Card*>& hand)
{
	std::cout << "Human is selecting a card." << std::endl;
	std::cout << "\nYour available cards: " << std::endl;

	int card_number = 1;

	for (Card* card : hand) {
		std::cout << card_number << ". " << card->value << " of  " << card->suit
			<< " with a "
			<< (card->charge ? "Positive" : "Negative")
			<< " charge" << std::endl;
		card_number++;
	}

	int choice = 0;

	cout << "\nSelect a card number: ";
	cin >> choice;

	while (cin.fail() || choice < 1 || choice > static_cast<int>(human_hand.size())) {
		if (cin.eof()) {
			return 0;
		}
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid card number! Please try again: ";
		cin >> choice;
	}
	return nullptr;
}