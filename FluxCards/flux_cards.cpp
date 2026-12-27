// flux_cards_start.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdlib> // Needed for rand() and srand()
#include <ctime>   // Needed for time()
#include <vector> //need for vectors
#include <algorithm> //needed for the random shuffle
#include <set>
#include <random>
#include <limits>
#include <crtdbg.h>
#include "Player.h"
#include "HumanPlayer.h"
#include "ComputerPlayer.h"
#include "Card.h"

using namespace std;

bool get_charge(int counter);
string get_suit();
char get_value();
void create_deck(vector <Card*>& flux_deck);
void shuffle_cards(vector <Card*>& flux_deck);
void test_shuffle(vector <Card*>& flux_deck); //this function is only for demo purposes
void play_game(Card* human_card, Card* computer_card, int round_number, Player& human, Player& computer);
int get_card_value(char card_value);
int get_suit_value(string);



int main()
{
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

	// Get a different random number each time the program runs
	srand(static_cast<unsigned int>(time(0)));
	HumanPlayer human;
	ComputerPlayer computer;
	cout << "Human score: " << human.getScore() << endl;

	cout << "Computer score: " << computer.getScore() << endl;

	//create a vector of pointers to a card struct
	//in real life we do not make copies of cards as we play, so it makes sense to use pointers
	vector<Card*> flux_deck;

	//populate the vector with cards
	create_deck(flux_deck);

	vector<Card*> human_hand;
	vector<Card*> computer_hand;

	cout << "Total cards: " << flux_deck.size() << endl;
	set<string> unique_cards;

	for (Card* card : flux_deck) {
		unique_cards.insert(string(1, card->value) + card->suit
			+ (card->charge ? "Positive" : "Negative"));
	}
	
	cout << "Unique cards: " << unique_cards.size() << endl;

	shuffle_cards(flux_deck);

	for (int i = 0; i < flux_deck.size(); i++) {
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
	
	while (!human_hand.empty() && !computer_hand.empty()) {

		Player* currentPlayer = &human;

		Card* selected_card = currentPlayer->pickCard(human_hand);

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
		/*Card test_human = { 'C', "Mercury", false };
		Card test_computer = { 'D', "Venus", true };

		cout << "\nControlled test: C Mercury Negative vs D Venus Positive" << endl;

		play_game(&test_human, &test_computer, round_number, human, computer);*/

		cout << "\nScore after Round " << round_number << endl;
		cout << "Human score: " << human.getScore() << endl;
		cout << "Computer score: " << computer.getScore() << endl;

		human_hand.erase(remove(human_hand.begin(),
			human_hand.end(), selected_card), human_hand.end());

		cout << "Human cards remaining: " << human_hand.size() << endl;

		computer_hand.erase(remove(computer_hand.begin(),
			computer_hand.end(), computer_card), computer_hand.end());

		cout << "Computer cards remaining: " << computer_hand.size() << endl;

		round_number++;
	}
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

	human_hand.clear();
	computer_hand.clear();

	for (Card* card : flux_deck) {
		delete card;
	}
	flux_deck.clear();

	cout << "\nCard memory released." << endl;
	cout << "Deck pointers remaining: " << flux_deck.size() << endl;
}



void play_game(Card* human_card, Card* computer_card, int round_number, Player& human, Player& computer) {

	int computer_value = get_card_value(computer_card->value);
	int human_value = get_card_value(human_card->value);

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
	int human_suit = get_suit_value(human_card->suit);
	int computer_suit = get_suit_value(computer_card->suit);

	cout << "\nStage 2: Suit comparison" << endl;
	cout << "Human suit value: " << human_suit << endl;
	cout << "Computer suit value: " << computer_suit << endl;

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
		int_value = 1 ;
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

	for (int i = 0; i < 50; i++) {

		value = 'A' + (i / 2) % 5;
		suit = suits[i / 10];
		charge = get_charge(i);

		//put a new card on the heap and assign it to a pointer
		Card* theCard = new Card{ value, suit, charge };
		flux_deck.push_back(theCard);
	}
}

void test_shuffle(vector <Card*>& flux_deck) {
	//notice the two different ways of writing the values of the cards
	for (int i = 0; i < 5; i++) {
		cout << flux_deck[i]->value << " of " << (*flux_deck[i]).suit << " with a " << (flux_deck[i]->charge ? "Positive" : "Negative") << " charge" << endl;
	}
}

//we send in a vector of points - no need to return a value
void shuffle_cards(vector <Card*>& flux_deck) {
	random_device rd;
	mt19937 generator(rd());
	shuffle(flux_deck.begin(), flux_deck.end(), generator);
}

//return the value for each card
char get_value() {
	char values[5] = { 'A', 'B', 'C', 'D', 'E'};
	int randomNum = rand() % 5;
	return values[randomNum];
}

//return the suit for each card
string get_suit() {
	string suits[5] = { "Mercury", "Venus", "Mars", "Jupiter", "Saturn"};
	// Generate a random number between 0 and 4
	int randomNum = rand() % 5;
	return suits[randomNum];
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
