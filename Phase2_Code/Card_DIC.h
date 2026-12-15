#pragma once
#include "NormalCard.h"
#include "CellPosition.h"
#include "string"

class Grid;
class Player;

// [ Card_DIC ] Summary:
// Its Apply() Function: gives the player one extra dice roll now, or makes him skip his next roll.
// Its Card Inputs: The action (extra roll or skip next roll)

class Card_DIC : public NormalCard
{
	// Card_DIC Inputs:
	bool giveExtraRoll; // true: extra roll now, false: skip the next roll

public:
	Card_DIC(const CellPosition& pos); // A Constructor takes card position

	bool SetAction(string action); // A setter with validations, returns false if the action is rejected

	virtual void ReadCardInputs(Grid* pGrid); // Reads the card input: the action (in "design-mode")

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Gives an extra roll or makes the player skip his next roll

	Card* copy() const;

	virtual void save(ofstream& fout);
	virtual void load(istream& fin);

	virtual ~Card_DIC(); // A Virtual Destructor
};
