#include "InputDiceValue.h"
#include"ApplicationManager.h"
#include"Input.h"
#include"Output.h"
#include"Grid.h"
#include"Player.h"
#include"RollDiceAction.h"
InputDiceValue::InputDiceValue(ApplicationManager* pApp ): Action(pApp)
{

}

void InputDiceValue::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	pOutput->PrintMessage("Input a dice roll value: ");
	int m = pInput->GetInteger(pOutput); // THE INPUT VALUE FOR THE DISCUSSION TESTING!!!!!!!!!!
	if (m < 1 || m > 6) //Validating the input
	{
		pGrid->PrintErrorMessage("Invalid dice value! (Interval between 1 and 6)");
		return;		
	}
	InVal = m;
	pOutput->ClearStatusBar();
}

void InputDiceValue::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	 ReadActionParameters();
	 if (pGrid->GetEndGame())
		 return;
	 Player* p = pGrid->GetCurrentPlayer();
	 if (InVal < 1 || InVal>6)
		 return;
	p->Move(pGrid, InVal);
	pGrid->AdvanceCurrentPlayer();
	Player* pp = pGrid->GetCurrentPlayer();
	if (pp->HasExtraRoll())
		pp->SetExtraRoll(pp->GetJustRolledDiceNum());
	if (pp->HasSkipNextRoll())
		pp->SetSkipNextRoll(pGrid->GetCurrentPlayer());
}

InputDiceValue::~InputDiceValue()
{
}
