#include "Card.h"


Card::Card(const CellPosition & pos) // sets the cell position of the Card
{
	position = pos; // Sets Position
	ID = 0;
}

bool Card::setID(int id)
{
	if (id > 0)
	{
		ID = id;
		return true;
	}
	return false;

}

int Card::GetID()
{
	return ID;
}

CellPosition Card::GetPosition() const
{
	return position;
}

void Card::SetCardCode(string ccode)
{
	///TOODO: Make any needed validations (if any)

	cardCode = ccode; 
}

string Card::GetCardCode()
{
	return cardCode;
}


void Card::Draw(Output* pOutput, bool highlighted) const
{
	pOutput->DrawCell(position, cardCode, highlighted);
}


void Card::ReadCardInputs(Grid * pGrid)
{
	// we should not make it pure virtual because some Cards doesn't have parameters
	// and if we make it pure virtual, that will make those Cards abstract classes
}


Card::~Card()
{
}
