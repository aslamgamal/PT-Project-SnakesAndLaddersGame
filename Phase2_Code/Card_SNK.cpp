#include "Card_SNK.h"
#include "CellPosition.h"
#include "NormalCard.h"

Card_SNK::Card_SNK(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "SNK";
	rows = 1; // a valid default, in case the entered value is rejected
}

bool Card_SNK::Canbeadded(Grid* pGrid)
{
	// A snake goes down, so it cannot start on the bottom row
	return position.IsValidCell() && position.VCell() != NumVerticalCells - 1;
}

Card_SNK::~Card_SNK()
{
}

bool Card_SNK::SetRows(int rows)
{
	if (rows <= 0)
		return false;
	this->rows = rows;
	return true;
}

bool Card_SNK::IsValidPlacement(Grid* pGrid) const
{
	// vCell (NumVerticalCells - 1) is the bottom row = the first grid row (a snake there has nowhere to go)
	return Card::IsValidPlacement(pGrid) && position.VCell() != NumVerticalCells - 1;
}

void Card_SNK::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	int r;
	do
	{
		pOutput->PrintMessage("New Card_SNK: Enter its number of rows (> 0) ...");
		r = pInput->GetInteger(pOutput);
	} while (!SetRows(r));

	pOutput->ClearStatusBar();
}

void Card_SNK::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(rows) + ">" + ". Click to continue ...");

	CellPosition pos = pPlayer->GetCell()->GetCellPosition(); // where the player stands now

	// vCell counts from the top, so moving DOWN means adding rows
	int newV = pos.VCell() + rows;
	if (newV > NumVerticalCells - 1)
		newV = NumVerticalCells - 1; // the rows exceed the grid: stop at the first grid row

	CellPosition newPos(newV, pos.HCell()); // same column, new row
	pGrid->UpdatePlayerCell(pPlayer, newPos);
}

Card* Card_SNK::copy() const
{
	return new Card_SNK(*this);
}

void Card_SNK::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << " " << rows << endl;
}

void Card_SNK::load(istream& fin)
{
	fin >> rows;
}