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

Card* Card_NYT::copy() const
{
	return new Card_NYT(*this);

}

void Card_NYT::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << endl;
}

void Card_NYT::load(istream& fin)
{
}

Card_NYT::~Card_NYT()
{
}
