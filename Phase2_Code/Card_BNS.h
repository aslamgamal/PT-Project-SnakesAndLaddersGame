#pragma once
#include "../../Phase2_Code/NormalCard.h"
// [ Card_BNS ] Summary:
// Its Apply() Function: gives the player extra lives or extra health.
// Its Card Inputs: The action (lives or health) and the amount (lives: 0 to 3, health: 0 to 100)

class Card_BNS : public NormalCard
{
	// Card_BNS Inputs:
	bool addLives; // true: bonus lives, false: bonus health
	int amount;    // the number of lives or the health points to add

public:
	Card_BNS(const CellPosition& pos); // A Constructor takes card position

	bool SetAction(string action); // returns false if the action is rejected
	bool SetAmount(int amount);    // returns false if the amount is out of the range of the action
	// (so the action must be set first)

	virtual void ReadCardInputs(Grid* pGrid); // Reads the card inputs: the action and the amount (in "design-mode")

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Adds the bonus to the player

	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& InFile);

	virtual ~Card_BNS(); // A Virtual Destructor


};
