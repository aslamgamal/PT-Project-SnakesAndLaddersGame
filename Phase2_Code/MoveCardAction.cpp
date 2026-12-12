#include "MoveCardAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"
MoveCardAction::MoveCardAction(ApplicationManager* pApp):Action(pApp)
{
}

void MoveCardAction::ReadActionParameters()
{
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	pOutput->PrintMessage("Click on the cell you would like to move the card to: ");
	movePosition = pInput->GetCellClicked();
	pOutput->ClearStatusBar();

}

void MoveCardAction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	if (!movePosition.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: the cell choosen is not valid.");
		return;
	}
	Card* pMoveCard = pGrid->GetSelectedCard();
	if (pMoveCard == NULL)
	{
		pGrid->PrintErrorMessage("Error: There is no selected card.");
		return;
	}
	Card* pCopiedCard = pMoveCard->copy();
	pCopiedCard->SetPosition(movePosition);
	bool added = pGrid->AddCardToCell(pCopiedCard);
	if (!added)
	{
		pGrid->PrintErrorMessage("Error: The card can not be moved to this cell");
		delete pCopiedCard;
		return;
	}
	pGrid->RemoveCardFromCell(pMoveCard->GetPosition());
	delete pMoveCard;
}

MoveCardAction::~MoveCardAction()
{
}


