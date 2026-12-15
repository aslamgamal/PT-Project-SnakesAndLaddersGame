#pragma once

#include "CellPosition.h"
#include "NormalCard.h"

// [ Card_MOV ] Summary:
// Its Apply() Function: moves the player forward or backward by the number he just rolled.
// Its Card Inputs: The direction (forward or backward)

class Card_MOV : public NormalCard
{
	// Card_MOV Inputs:
	bool forward; // true: move forward, false: move backward

public:
	Card_MOV(const CellPosition& pos); // A Constructor takes card position

	bool SetDirection(string direction); // A setter with validations, returns false if the direction is rejected

	virtual void ReadCardInputs(Grid* pGrid); // Reads the card input: the direction (in "design-mode")

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Moves the player by the number he just rolled

	Card* copy() const;

	virtual void save(ofstream& fout);
	virtual void load(istream& fin);

	virtual ~Card_MOV(); // A Virtual Destructor
};
