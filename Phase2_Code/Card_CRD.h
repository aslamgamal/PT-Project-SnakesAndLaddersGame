#pragma once
#include <iostream>
#include "string"
#include "NormalCard.h"

// [ Card_CRD ] Summary:
// Its Apply() Function: moves the player to the next or previous existing card.
// Its Card Inputs: The direction (next or previous)

class Card_CRD : public NormalCard
{
	// Card_CRD Inputs:
	bool goNext; // true: jump to the next card, false: jump to the previous card

public:
	Card_CRD(const CellPosition& pos); // A Constructor takes card position

	bool SetDirection(string direction); // A setter with validations, returns false if the direction is rejected

	virtual void ReadCardInputs(Grid* pGrid); // Reads the card input: the direction (in "design-mode")

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Moves the player to the next/previous card

	Card* copy() const;

	virtual void save(ofstream& fout);
	virtual void load(istream& fin);

	virtual ~Card_CRD(); // A Virtual Destructor


};
