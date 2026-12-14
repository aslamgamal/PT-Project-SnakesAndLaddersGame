#include "Card_QUN.h"

Card_QUN::Card_QUN(const CellPosition& pos):ChessCard(pos)
{
	cardCode = "QUN";
}

void Card_QUN::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ">. Click to continue ...");
	Range(pGrid, true);
	pGrid->PrintErrorMessage("Click to damage all players in range by 25");
	Damageplayer(pGrid);
	Range(pGrid, false);
}

void Card_QUN::Damageplayer(Grid* pGrid)
{
	CellPosition pos = GetPosition();
	int v = pos.VCell();
	int h = pos.HCell();
	for (int i = 0;i < 11;i++) {
		CellPosition row(v, i);
		if (i != h) {
			pGrid->Damageplayeratcell(row);
		}
	}

	for (int i = 0;i < 9;i++) {
		CellPosition col(i, h);
		if (i != v) {
			pGrid->Damageplayeratcell(col);
		}
	}
	for (int i = 1;i < 10;i++) {
		CellPosition diag_d_r(v + i, h + i);
		if (diag_d_r.IsValidCell()) {
			pGrid->Damageplayeratcell(diag_d_r);
		}

		CellPosition diag_d_l(v + i, h - i);
		if (diag_d_l.IsValidCell()) {
			pGrid->Damageplayeratcell(diag_d_l);
		}

		CellPosition diag_u_r(v - i, h + i);
		if (diag_u_r.IsValidCell()) {
			pGrid->Damageplayeratcell(diag_u_r);
		}

		CellPosition diag_u_l(v - i, h - i);
		if (diag_u_l.IsValidCell()) {
			pGrid->Damageplayeratcell(diag_u_l);
		}

	}
}

void Card_QUN::Range(Grid* pGrid, bool highlighted)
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
	for (int i = 1;i < 10;i++) {
		CellPosition diag_d_r(v + i, h + i);
		if (diag_d_r.IsValidCell()) {
			pGrid->SetCellHighlighted(diag_d_r, highlighted);
		}

		CellPosition diag_d_l(v + i, h - i);
		if (diag_d_l.IsValidCell()) {
			pGrid->SetCellHighlighted(diag_d_l, highlighted);
		}

		CellPosition diag_u_r(v - i, h + i);
		if (diag_u_r.IsValidCell()) {
			pGrid->SetCellHighlighted(diag_u_r, highlighted);
		}

		CellPosition diag_u_l(v - i, h - i);
		if (diag_u_l.IsValidCell()) {
			pGrid->SetCellHighlighted(diag_u_l, highlighted);
		}
	}
	pGrid->ReDrawAllPlayers();
}

Card* Card_QUN::copy() const
{
	return new Card_QUN(*this);

}

void Card_QUN::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << endl;
}

void Card_QUN::load(istream& fin)
{
}

Card_QUN::~Card_QUN()
{
}
