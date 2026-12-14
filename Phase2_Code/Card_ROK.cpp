#include "Card_ROK.h"

Card_ROK::Card_ROK(const CellPosition& pos):ChessCard(pos)
{
	cardCode = "ROK";
}

void Card_ROK::Apply(Grid* pGrid, Player* pPlayer)
{
}

void Card_ROK::Range(Grid* pGrid, bool highlighted)
{
	CellPosition pos = GetPosition();
	int v = pos.VCell();
	int h = pos.HCell();
	for (int i = 0;i < NumHorizontalCells;i++) {
		CellPosition row(v, i);
		if (i != h) {
			pGrid->SetCellHighlighted(row, highlighted);
		}
	}

	for (int i = 0;i < NumVerticalCells;i++) {
		CellPosition col(i, h);
		if (i != v) {
			pGrid->SetCellHighlighted(col, highlighted);
		}
	}
	pGrid->ReDrawAllPlayers();
}

Card* Card_ROK::copy() const
{
	return new Card_ROK(*this);
}

void Card_ROK::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << endl;
}

void Card_ROK::load(istream& fin)
{
}

Card_ROK::~Card_ROK()
{
}
