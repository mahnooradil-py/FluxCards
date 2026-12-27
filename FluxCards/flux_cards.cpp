// flux_cards.cpp : Main entry point for the Flux Deck game.

#include <iostream> // Console input and output
#include <vector> //need for vectors
#include <algorithm> //Required for shuffle and remove operations
#include <set> //Verify unique card combinations
#include <random>  // Random number generation for card shuffling
#include <string>
#include <crtdbg.h> // Microsoft debug memory leak detection

// Project header files
#include "Player.h" // Abstract base class for players
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "Card.h" // Card structure definition

using namespace std;

bool get_charge(int counter);
void create_deck(vector <Card*>& flux_deck);
void shuffle_cards(vector <Card*>& flux_deck);
void play_game(Card* human_card, Card* computer_card, int round_number, Player& human, Player& computer);
int get_card_value(char card_value);
int get_suit_value(string);



int main()
{
	// Enable automatic memory leak detection in Debug mode
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	cout << "\n=== Welcome to Flux Deck ===" << endl;
	cout << "Human vs Computer\n" << endl;

	// Create human and computer player objects
	HumanPlayer human;
	ComputerPlayer computer;

	cout << "Human score: " << human.getScore() << endl;

	cout << "Computer score: " << computer.getScore() << endl;

	//Store pointers to dynamically allocated card objects
	//Use pointers to avoid unnecessary copies of cards during gameplay
	vector<Card*> flux_deck;

	//populate the vector with cards
	create_deck(flux_deck);

	// Store pointers to the cards dealt to each player
	vector<Card*> human_hand;
	vector<Card*> computer_hand;

	cout << "Total cards: " << flux_deck.size() << endl;

	// Check for duplicate cards using a set
	set<string> unique_cards;

	for (Card* card : flux_deck) {
		unique_cards.insert(string(1, card->value) + card->suit
			+ (card->charge ? "Positive" : "Negative"));
	}
	
	cout << "Unique cards: " << unique_cards.size() << endl;

	shuffle_cards(flux_deck);

	// Deal cards alternately to the human and computer players
	for (std::size_t i = 0; i < flux_deck.size(); i++) {
		if (i % 2 == 0) {
			human_hand.push_back(flux_deck[i]);
			}
		else {
			computer_hand.push_back(flux_deck[i]);
		}
	}
	cout << "Human hand: " << human_hand.size() << endl;
	cout << "Computer hand: " << computer_hand.size() << endl;

	int round_number = 1;
	
	// Continue playing while both players have cards remaining
	while (!human_hand.empty() && !computer_hand.empty()) {

		// Use a base class pointer for polymorphic card selection
		Player* currentPlayer = &human;

		Card* selected_card = currentPlayer->pickCard(human_hand);

		// Exit the game loop safely if no card is selected
		if (selected_card == nullptr) {
			cout << "\nGame ended early." << endl;
			break;
		}

		currentPlayer = &computer;
		Card* computer_card = currentPlayer->pickCard(computer_hand);

		if (computer_card == nullptr) {
			cout << "\nGame ended early." << endl;
			break;
		}

		// Reveal both cards only after both players have selected
		cout << "Your selected card: " << selected_card->value
			<< " of " << selected_card->suit << " with a "
			<< (selected_card->charge ? "Positive" : "Negative")
			<< " charge" << endl;

		cout << "Computer selected card: " << computer_card->value
			<< " of " << computer_card->suit << " with a "
			<< (computer_card->charge ? "Positive" : "Negative")
			<< " charge" << endl;

		cout << "\nRound " << round_number << endl;

		play_game(selected_card, computer_card, round_number, human, computer);

		cout << "\nScore after Round " << round_number << endl;
		cout << "Human score: " << human.getScore() << endl;
		cout << "Computer score: " << computer.getScore() << endl;

		// Remove played card pointers without deleting the card objects
		human_hand.erase(remove(human_hand.begin(),
			human_hand.end(), selected_card), human_hand.end());

		cout << "Human cards remaining: " << human_hand.size() << endl;

		computer_hand.erase(remove(computer_hand.begin(),
			computer_hand.end(), computer_card), computer_hand.end());

		cout << "Computer cards remaining: " << computer_hand.size() << endl;

		round_number++;
	}

	// Announce the overall result only after a complete game
	if (human_hand.empty() && computer_hand.empty()) {

		cout << "\nGame Over!" << endl;
		cout << "Final human score: " << human.getScore() << endl;
		cout << "Final computer score: " << computer.getScore() << endl;

		if (human.getScore() > computer.getScore()) {
			cout << "Human wins the game!" << endl;
		}
		else if (computer.getScore() > human.getScore()) {
			cout << "Computer wins the game!" << endl;
		}
		else {
			cout << "The game is a draw!" << endl;
		}
	}

	// Clear non-owning card pointers before deleting the card objects
	human_hand.clear();
	computer_hand.clear();

	// Release all dynamically allocated card objects
	for (Card* card : flux_deck) {
		delete card;
	}

	// Remove dangling pointers from the deck after deleting the cards
	flux_deck.clear();

	cout << "\nCard memory released." << endl;
	cout << "Deck pointers remaining: " << flux_deck.size() << endl;
}



void play_game(Card* human_card, Card* computer_card, int round_number, Player& human, Player& computer) {

	int computer_value = get_card_value(computer_card->value);
	int human_value = get_card_value(human_card->value);

	// Stage 1: Adjust both card values according to the round number
	if (round_number % 2 != 0) {
		cout << "Odd round: Reducing both card values by 1" << endl;

		human_value--;
		computer_value--;
	}

	else {
		cout << "Even round: Increasing both card values by 1" << endl;

		human_value++;
		computer_value++;
	}

	cout << "Adjusted human value: " << human_value << endl;
	cout << "Adjusted computer value: " << computer_value << endl;

	// Check automatic draws before individual losses
	if ((human_value < 1 && computer_value < 1) ||
		(human_value > 5 && computer_value > 5)) {

		cout << "Automatic draw! Neither player scores a point." << endl;
		return;
	}

	if (human_value < 1 || human_value > 5) {
		cout << "Human automatically loses. Computer wins!" << endl;
		computer.addScore(1);
		return;
	}

	if (computer_value < 1 || computer_value > 5) {
		cout << "Computer automatically loses. Human wins!" << endl;
		human.addScore(1);
		return;
	}

	// Stage 2: Compare card suits using their circular order
	int human_suit = get_suit_value(human_card->suit);
	int computer_suit = get_suit_value(computer_card->suit);

	cout << "\nStage 2: Suit comparison" << endl;
	cout << "Human suit value: " << human_suit << endl;
	cout << "Computer suit value: " << computer_suit << endl;

	// Calculate the circular distance between suits using modulo arithmetic
	int suit_difference = (computer_suit - human_suit + 5) % 5;

	cout << "Suit difference: " << suit_difference << endl;

	if (suit_difference == 0) {
		cout << "Same suit: No value adjustment." << endl;
	}

	else if (suit_difference == 1) {
		human_value++;
		cout << "Human narrow suit win: +1 value." << endl;
	}
	else if (suit_difference == 4) {
		computer_value++;
		cout << "Computer narrow suit win: +1 value." << endl;
	}

	else if (suit_difference == 2) {
		human_value += 2;
		cout << "Human decisive suit win: +2 value." << endl;
	}
	else if (suit_difference == 3) {
		computer_value += 2;
		cout << "Computer decisive suit win: +2 value." << endl;
	}

	cout << "\nValues after Stage 2:" << endl;
	cout << "Human card value: " << human_value << endl;
	cout << "Computer card value: " << computer_value << endl;

	// Stage 3: Compare adjusted card values and use charges to resolve ties
	cout << "\nStage 3: Final comparison" << endl;

	if (computer_value > human_value) {
		cout << "Computer wins!";
		computer.addScore(1);
	}
	else if (human_value > computer_value) {
		cout << "Human wins!";
		human.addScore(1);
	}
	else {
		cout << "Both cards have equal values." << endl;
		cout << "Comparing card charges..." << endl;

		cout << "Human charge: "
			<< (human_card->charge ? "Positive" : "Negative") << endl;

		cout << "Computer charge: "
			<< (computer_card->charge ? "Positive" : "Negative") << endl;

		if (human_card->charge == computer_card->charge) {
			cout << "Same charge: A draw!" << endl;

			human.addScore(1);
			computer.addScore(1);
		}

		else if (round_number % 2 != 0) {
			cout << "Odd round: Negative charge wins." << endl;

			if (human_card->charge == false) {
				cout << "Human wins!" << endl;
				human.addScore(1);
			}
			else {
				cout << "Computer wins!" << endl;
				computer.addScore(1);
			}
		}

		else {
			cout << "Even round: Positive charge wins." << endl;

			if (human_card->charge == true) {
				cout << "Human wins!" << endl;
				human.addScore(1);
			}
			else {
				cout << "Computer wins!" << endl;
				computer.addScore(1);
			}
		}
	}
}

int get_card_value(char the_card_value) {
	int int_value = 0;

	switch (the_card_value) {
	case 'A':
		int_value = 1;
		break;
	case 'B':
		int_value = 2;
		break;
	case 'C':
		int_value = 3;
		break;
	case 'D':
		int_value = 4;
		break;
	case 'E':
		int_value = 5;
		break;
	}
	return int_value;
}

int get_suit_value(string suit) {
	if (suit == "Mercury") {
		return 0;
	}
	else if (suit == "Venus") {
		return 1;
	}
	else if (suit == "Mars") {
		return 2;
	}
	else if (suit == "Jupiter") {
		return 3;
	}
	else if (suit == "Saturn") {
		return 4;
	}

	return -1;
}

void create_deck(vector <Card*>& flux_deck) {
	bool charge;
	string suit;
	string suits[5] = { "Mercury", "Venus", "Mars", "Jupiter", "Saturn" };
	char value;

	// Generate all 50 unique combinations of values, suits and charges
	for (int i = 0; i < 50; i++) {

		value = 'A' + (i / 2) % 5;
		suit = suits[i / 10];
		charge = get_charge(i);

		//put a new card on the heap and assign it to a pointer
		Card* theCard = new Card{ value, suit, charge };
		flux_deck.push_back(theCard);
	}
}

//Pass the vector of card pointers by reference to shuffle it directly
void shuffle_cards(vector <Card*>& flux_deck) {
	// Randomise the deck order using a modern random number generator
	random_device rd;
	mt19937 generator(rd());
	shuffle(flux_deck.begin(), flux_deck.end(), generator);
}

//get the charge for each card
bool get_charge(int counter) {
	bool theCharge;

	if (counter % 2 == 0) {
		theCharge = true;
	}
	else {
		theCharge = false;
	}
	return theCharge;
}
