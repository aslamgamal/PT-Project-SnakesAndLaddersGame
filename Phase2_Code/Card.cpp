#include "Card.h"
#include <fstream>

Card::Card(const CellPosition & pos) // sets the cell position of the Card
{
	position = pos; // Sets Position
	ID = 0;
}
CellPosition Card::GetPosition() const
{
	return position;
}

int Card::getID() const
{
	return ID;
}

bool Card::GetFlag()
{
	return flag;
}


bool Card::setID(int id)
{
	if (id > 0)
	{
		ID = id;
		return true;
	}
	else
		return false;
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

bool Card::Canbeadded(Grid* pGrid)
{
	if(position.GetCellNum() == 1 || position.GetCellNum() == 99)
		return false;
	
	return true;
}
void Card::changerows()
{
}
bool Card::SetPosition(CellPosition& pos)
{
	if(!pos.IsValidCell())
		return false;
	position = pos;
	return true;
}

bool Card::IsValidPlacement(Grid* pGrid) const // Mostafa Added This
{
	// Base rule: the position must be a valid cell
	return position.IsValidCell();
}

 void Card::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << endl;
}

 void Card::load(istream& fin)
 {
	
 }

Card::~Card()
{
}
