#include "Card_NYT.h"

Card_NYT::Card_NYT(const CellPosition& pos):ChessCard(pos)
{
	cardCode = "NYT";
}

void Card_NYT::Apply(Grid* pGrid, Player* pPlayer)
{
}

void Card_NYT::Range(Grid* pGrid, bool highlighted)
{

}

Card_NYT::~Card_NYT()
{
}
