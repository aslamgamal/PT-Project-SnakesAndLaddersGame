#include "Card_CEL.h"
#include "CellPosition.h"
#include "NormalCard.h"

Card_CEL::Card_CEL(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "CEL";
	// "destination" starts as an invalid cell (-1, -1) until it is read
}

Card_CEL::~Card_CEL()
{
}

bool Card_CEL::SetDestination(const CellPosition& dest)
{
	// The destination must be inside the grid and cannot be the card's own cell
	if (!dest.IsValidCell())
		return false;
	if (dest.GetCellNum() == position.GetCellNum())
		return false;

	destination = dest;
	return true;
}

void Card_CEL::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	// Keep asking for a click until a valid destination is clicked
	CellPosition dest;
	do
	{
		pOutput->PrintMessage("New Card_CEL: Click on its destination cell (not the card's own cell) ...");
		dest = pInput->GetCellClicked();
	} while (!SetDestination(dest));

	pOutput->ClearStatusBar();
}

void Card_CEL::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Destination=" + to_string(destination.GetCellNum()) + ">" + ". Click to continue ...");

	// A card loaded from a bad file may have no valid destination: do nothing
	if (!destination.IsValidCell())
		return;

	pGrid->UpdatePlayerCell(pPlayer, destination);
}

Card* Card_CEL::copy() const
{
	return new Card_CEL(*this);
}

void Card_CEL::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << " " << destination.GetCellNum() << endl;
}

void Card_CEL::load(istream& fin)
{
	int x;
	fin >> x;
	destination = CellPosition(x);
}
