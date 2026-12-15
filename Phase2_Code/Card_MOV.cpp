#include "Card_MOV.h"


Card_MOV::Card_MOV(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "MOV";
	forward = true; // a valid default
}

Card_MOV::~Card_MOV()
{
}

bool Card_MOV::SetDirection(string direction)
{
	if (direction == "forward" || direction == "f")
	{
		forward = true;
		return true;
	}
	if (direction == "backward" || direction == "b")
	{
		forward = false;
		return true;
	}
	return false; // not a valid direction
}

void Card_MOV::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	string direction;
	do
	{
		pOutput->PrintMessage("New Card_MOV: Enter the direction (forward or backward) ...");
		direction = pInput->GetString(pOutput);
	} while (!SetDirection(direction));

	pOutput->ClearStatusBar();
}

void Card_MOV::Apply(Grid* pGrid, Player* pPlayer)
{
	string directionText = forward ? "forward" : "backward";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + directionText + ">" + ". Click to continue ...");

	int dice = pPlayer->GetJustRolledDiceNum();
	if (dice <= 0)
		return; // no valid roll: nothing to repeat (also prevents applying this same card again forever)

	int currNum = pPlayer->GetCell()->GetCellPosition().GetCellNum();
	int lastCellNum = NumVerticalCells * NumHorizontalCells;

	if (forward)
	{
		int newNum = currNum + dice;

		if (newNum > lastCellNum + 1)
			return; // the move would exceed the end: it is discarded

		if (newNum == lastCellNum + 1)
		{
			pGrid->SetEndGame(true); // reached exactly the end (one step after the last cell): the game ends
			return;
		}

		pGrid->UpdatePlayerCell(pPlayer, CellPosition::GetCellPositionFromNum(newNum));

		// A card reached when moving forward is applied
		Card* pReached = pPlayer->GetCell()->GetCard();
		if (pReached)
			pReached->Apply(pGrid, pPlayer);
	}
	else
	{
		int newNum = currNum - dice;
		if (newNum < 1)
			newNum = 1; // do not go before the first cell

		pGrid->UpdatePlayerCell(pPlayer, CellPosition::GetCellPositionFromNum(newNum));

		// A card reached when moving backward is NOT applied (to avoid cycles)
	}
}

Card* Card_MOV::copy() const
{
	return new Card_MOV(*this);
}

void Card_MOV::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << " " << forward << endl;
}

void Card_MOV::load(istream& fin)
{
	fin >> forward;
}
