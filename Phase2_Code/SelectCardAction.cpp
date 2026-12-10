#include "SelectCardAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
SelectCardAction::SelectCardAction(ApplicationManager* pApp):Action(pApp)
{
}

void SelectCardAction::ReadActionParameters()
{
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	pOutput->PrintMessage("Click on the card you would like to select:  ");
	cardPosition = pInput->GetCellClicked();
	pOutput->ClearStatusBar();
	


}

void SelectCardAction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	if (!pGrid->selectcard(cardPosition))
	{
		pGrid->PrintErrorMessage("Error: This is not a valid card");
	}
	pGrid->selectcard(cardPosition);

	
}

SelectCardAction::~SelectCardAction()
{
}

