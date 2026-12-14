#include "Card_CRD.h"
#include "CellPosition.h"
#include "NormalCard.h"

Card_CRD::Card_CRD(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "CRD";
	goNext = true; // a valid default
}

Card_CRD::~Card_CRD()
{
}

bool Card_CRD::SetDirection(string direction)
{
	if (direction == "next" || direction == "n")
	{
		goNext = true;
		return true;
	}
	if (direction == "previous" || direction == "p")
	{
		goNext = false;
		return true;
	}
	return false; // not a valid direction
}

void Card_CRD::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	// Keep asking until a valid direction is typed
	string direction;
	do
	{
		pOutput->PrintMessage("New Card_CRD: Enter the direction (next or previous) ...");
		direction = pInput->GetString(pOutput);
	} while (!SetDirection(direction));

	pOutput->ClearStatusBar();
}

void Card_CRD::Apply(Grid* pGrid, Player* pPlayer)
{
	string directionText = goNext ? "next" : "previous";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + directionText + ">" + ". Click to continue ...");

	// Ask the Grid for the nearest card in the chosen direction (starting from this card's cell)
	Card* pTarget;
	if (goNext)
		pTarget = pGrid->GetNextCard(position);
	else
		pTarget = pGrid->GetPreviousCard(position);

	if (pTarget == NULL)
		return; // no card in that direction: nothing happens

	pGrid->UpdatePlayerCell(pPlayer, pTarget->GetPosition());

	// A card reached when moving to the next card is applied,
	// a card reached when moving to the previous card is NOT applied (to avoid cycles)
	if (goNext)
		pTarget->Apply(pGrid, pPlayer);
}

void Card_CRD::Save(ofstream& OutFile)
{
	SaveCommon(OutFile);
	OutFile << " " << (goNext ? "next" : "previous") << endl;
}

void Card_CRD::Load(ifstream& InFile)
{
	string direction;
	InFile >> direction;
	SetDirection(direction);
}
