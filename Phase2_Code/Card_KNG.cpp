#include "Card_KNG.h"

Card_KNG::Card_KNG(const CellPosition& pos):ChessCard(pos)
{
	cardCode = "KNG";
	count = 0;
}

void Card_KNG::Range(Grid*pGrid,bool highlighted)
{
	CellPosition pos =GetPosition();
	int v = pos.VCell();
	int h = pos.HCell();
	for (int i = v - 1;i <= v + 1;i++) {
		for (int j = h - 1;j <= h + 1;j++) {
			CellPosition adj(i, j);
			if (adj.IsValidCell()&&(i!=v||j!=h)) {
				pGrid->SetCellHighlighted(adj, highlighted);
			}
		}
	}
	pGrid->ReDrawAllPlayers();
}

void Card_KNG::Killplayers(Grid* pGrid)
{
	CellPosition pos = GetPosition();
	int v = pos.VCell();
	int h = pos.HCell();
	for (int i = v - 1;i <= v + 1;i++) {
		for (int j = h - 1;j <= h + 1;j++) {
			CellPosition adj(i, j);
			if (adj.IsValidCell() && (i != v || j != h)) {
				pGrid->Killplayeratcell(adj);
			}
		}
	}
}

bool Card_KNG::Canbeadded(Grid* pGrid)
{
	if (position.GetCellNum() == 1 || position.GetCellNum() == 99)
		return false;
	
	return pGrid->Countcardswithcode("KNG") < 2;
}

int Card_KNG::getcount()
{
	return count;
}
Card* Card_KNG::copy() const
{
	return new Card_KNG(*this);
}
void Card_KNG::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum()<< endl;
}
void Card_KNG::load(istream& fin)
{
}
void Card_KNG::Apply(Grid* pGrid, Player* pPlayer) {
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ">. Click to continue ...");
	Range(pGrid, true);
	pGrid->PrintErrorMessage("Click to kill all players in range");
	Killplayers(pGrid);
	Range(pGrid, false);
}

Card_KNG::~Card_KNG()
{
}
