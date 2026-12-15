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
	if (m < 0) //Validating the input
	{
		pGrid->PrintErrorMessage("Invalid dice value!");
		return;		
	}
	InVal = m;
	pOutput->ClearStatusBar();
}

void InputDiceValue::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pManager->GetGrid()->GetOutput();
	if (pGrid->GetEndGame())
		return;
	 ReadActionParameters();
	 if (InVal < 0)
		 return;
	Player* p = pGrid->GetCurrentPlayer(); 
	p->Move(pGrid, InVal);
	pGrid->AdvanceCurrentPlayer();
	if (pGrid->GetEndGame())
	{
		pOut->PrintMessage("Game Over! Winner is player: " + to_string(pGrid->GetCurrentPlayer()->GetPlayerNum()));
		return;
	}
	if (p->HasExtraRoll())
		p->SetExtraRoll(false); 
	else
		pGrid->AdvanceCurrentPlayer();
}

InputDiceValue::~InputDiceValue()
{
}
