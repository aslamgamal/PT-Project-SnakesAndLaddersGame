#include "NormalCard.h"


NormalCard::NormalCard(const CellPosition & pos) : Card(pos)
{
}


NormalCard::~NormalCard()
{
}


Card* NormalCard::copy() const
{
	return nullptr;
}

color NormalCard::GetCellColor()
{
	return UI.CellColor_HasNormCard;
}