#include "PasteCardAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"
PasteCardAction::PasteCardAction(ApplicationManager* pApp): Action(pApp) // entire class created by omar 
{
}

void PasteCardAction::ReadActionParameters()
{
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	pOutput->PrintMessage("Click on the position you would like to paste the card in:  ");
	pastePosition = pInput->GetCellClicked();
	pOutput->ClearStatusBar();
}

void PasteCardAction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	Card* pCard = pGrid->GetClipboard();
	if (pCard == NULL)
	{
		pGrid->PrintErrorMessage("Error: There is no Card to Paste.");
		return;

	}
	if (!pastePosition.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: The position clicked is invalid.");
		return;
	}

	if(pCard->GetCardCode() == "KNG" && !pCard->Canbeadded(pGrid))
	{
		pGrid->PrintErrorMessage("Error: Cannot paste KNG!");
		return;
	}

	if (pCard->GetCardCode() == "LDR" && !pCard->Canbeadded(pGrid))
	{
		pGrid->PrintErrorMessage("Error: Cannot paste LDR in last row!");
		return;
	}

	if (pCard->GetCardCode() == "SNK" && !pCard->Canbeadded(pGrid))
	{
		pGrid->PrintErrorMessage("Error: Cannot paste SNK in first row!");
		return;
	}

	Card* pCopiedCard = pCard->copy();
	pCopiedCard->setID(pGrid->getnextcardID());
	pCopiedCard->SetPosition(pastePosition);
	
	if (pastePosition.VCell() < pCard->rr)
	{
		pGrid->PrintErrorMessage("Error");
		return;
	}
	bool added = pGrid->AddCardToCell(pCopiedCard);
	if (!added)
	{
		pGrid->PrintErrorMessage("Card cannot be pasted.");
		delete pCopiedCard;
	}
}

PasteCardAction::~PasteCardAction()
{
}