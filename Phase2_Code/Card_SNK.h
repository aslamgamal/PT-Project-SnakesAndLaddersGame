#pragma once
#include "CellPosition.h"
#include "NormalCard.h"


// [ Card_SNK ] Summary:
// Its Apply() Function: moves the player vertically down several rows.
// Its Card Inputs: The number of Rows (> 0) to move down

class Card_SNK : public NormalCard
{
	// Card_SNK Inputs:
	int rows; // the number of rows to move down

public:
	Card_SNK(const CellPosition& pos); // A Constructor takes card position

	virtual bool Canbeadded(Grid* pGrid);

	bool SetRows(int rows); // A setter for the number of rows for any validations

	virtual bool IsValidPlacement(Grid* pGrid) const; // The snake cannot be in the first grid row

	virtual void ReadCardInputs(Grid* pGrid); // Reads the card input: "rows" (in "design-mode")

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Moves the player down the number of "rows"

	Card* copy() const;

	virtual void save(ofstream& fout);
	virtual void load(istream& fin);

	virtual ~Card_SNK(); // A Virtual Destructor
};
