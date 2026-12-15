#include "Card_LDR.h"
#include "CellPosition.h"
#include "Grid.h"
Card_LDR::Card_LDR(const CellPosition & pos) : NormalCard(pos) // set the cell position of the card
{
	cardCode = "LDR"; // set the inherited cardCode data member
	rows = 1;
}



bool Card_LDR::Canbeadded(Grid* pGrid)
{
	if (position.GetCellNum() == 1 || position.GetCellNum() == 99)
		return false;
	return position.IsValidCell() && position.VCell() != 0;
}

void Card_LDR::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << " "<<rows<<endl;
}
void Card_LDR::load(istream& fin)
{
	fin>>rows;
}
Card* Card_LDR::copy() const
{
	return  new Card_LDR(*this);
}

Card_LDR::~Card_LDR(void)
{
}

void Card_LDR::SetRows(int rows)
{
	///TOODO: Make any needed validations (if any)

	if (rows > 0)  // The number of rows must be positive
		this->rows = rows;
}
void Card_LDR::ReadCardInputs(Grid * pGrid)
{
<<<<<<< HEAD
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	int r;

	do
	{
		int maxRows = position.VCell();

		pOutput->PrintMessage(
			"New Card_LDR: Enter number of rows (1 to "
			+ to_string(maxRows) + ") ..."
		);

		r = pInput->GetInteger(pOutput);

	} while (!SetRows(r));

	SetRows(r);

=======

	// == Here are some guideline steps (numbered below) (numbered below) to implement this function ==
	
	// 1- Get a Pointer to the Input / Output Interfaces from the Grid
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	// 2- Read an Integer from the user using the Input class and set the "rows" data member with it
	//    Don't forget to first print to a descriptive message
	
	pOutput->PrintMessage("New Card_LDR: Enter its number of rows ...");
	int r = pInput->GetInteger(pOutput);
	rr = r;
	CellPosition pos = GetPosition();
	if (pos.VCell() >= r)
	{
		flag = false;
		return;
	}
	SetRows(r); // Use the setter to perform the validations
	flag = true;

	// [ Note ]:
	// In Card_LDR, the only card input of Card_LDR is the number of "rows" for the player to move up
	// Card inputs are the inputs you need to take from the user in the time of adding the Card in the grid in "design mode"
	// to be able to perform its Apply() action later

	// 3- Clear the status bar
>>>>>>> parent of 8e203b3 (Refactor SetRows and ReadCardInputs methods)

	pOutput->ClearStatusBar();
}




void Card_LDR::Apply(Grid* pGrid, Player* pPlayer)
{

	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- As written below the "Roll Dice" action in the document ==> Check the Project Document
	//    If he reaches a card, show “You have reached a card: <card type, card inputs>. Click to continue.”, wait for a click, then apply the card action.
	
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(rows) + ">" + ". Click to continue ...");


	// 2- Move the player up the number of "rows"
	CellPosition pos = pPlayer->GetCell()->GetCellPosition();

	///TODO: Complete the function as described in part 2
int newV = pos.VCell() - rows;
if (newV < 0)
	newV = 0;

CellPosition newPos(newV, pos.HCell());
pGrid->UpdatePlayerCell(pPlayer, newPos);

	newV = pos.VCell() - rows;
	if (newV < 0)
		newV = 0;
	pos.SetVCell(newV);
	pGrid->UpdatePlayerCell(pPlayer, newPos);

}

//Additional parts
