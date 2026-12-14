#include "Card_KNG.h"

Card_KNG::Card_KNG(const CellPosition& pos):ChessCard(pos)
{
	cardCode = "KNG";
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
