#pragma once
#include "NormalCard.h"

// [ Card_CEL ] Summary:
// Its Apply() Function: moves the player to a specific cell.
// Its Card Inputs: The destination cell (selected by a cell click in design mode)

class Card_CEL : public NormalCard
{
	// Card_CEL Inputs:
	CellPosition destination; // the cell the player jumps to

public:
	Card_CEL(const CellPosition& pos); // A Constructor takes card position

	bool SetDestination(const CellPosition& dest); // A setter with validations, returns false if the destination is rejected

	virtual void ReadCardInputs(Grid* pGrid); // Reads the card input: the destination cell (in "design-mode")

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Moves the player to the destination cell

	Card* copy() const;

	virtual void save(ofstream& fout);
	virtual void load(istream& fin);

	virtual ~Card_CEL(); // A Virtual Destructor


};
