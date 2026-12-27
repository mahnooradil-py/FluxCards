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

	std::cout << "\nSelect a card number: ";
	std::cin >> choice;

	// Validate input and prevent out-of-range card selection
	while (std::cin.fail() || choice < 1 || choice > static_cast<int>(hand.size())) {
		
		// Return a null pointer if the input stream ends
		if (std::cin.eof()) {
			return nullptr;
		}
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid card number! Please try again: ";
		std::cin >> choice;
	}

	std::cout << "You selected card number: " << choice << std::endl;

	// Return a pointer to the selected card without copying it
	return hand[choice - 1];
}