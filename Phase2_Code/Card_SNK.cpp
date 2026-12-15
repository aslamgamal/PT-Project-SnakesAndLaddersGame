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
    int maxRows = NumVerticalCells - 1 - position.VCell();

    if (rows <= 0 || rows > maxRows)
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
        int maxRows = NumVerticalCells - 1 - position.VCell();

        pOutput->PrintMessage(
            "New Card_SNK: Enter number of rows (1 to "
            + to_string(maxRows) + ") ..."
        );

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

void Card_SNK::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << " " << rows << endl;
}

void Card_SNK::load(istream& fin)
{
	fin >> rows;
}
