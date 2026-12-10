#include "CopyCardAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"
CopyCardAction::CopyCardAction(ApplicationManager* pApp):Action(pApp)
{
}

void CopyCardAction::ReadActionParameters()
{

}

void CopyCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Card* pSelectedCard = pGrid->GetSelectedCard();
	if (pSelectedCard == NULL)
	{
		pGrid->PrintErrorMessage("Error: Please select a valid card");
		return;
	}
	pGrid->SetClipboard(pSelectedCard->copy());
}

CopyCardAction::~CopyCardAction()
{
}
