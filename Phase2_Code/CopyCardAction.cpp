#include "CopyCardAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"
CopyCardAction::CopyCardAction(ApplicationManager* pApp):Action(pApp) //entire class created by omar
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
		pGrid->PrintErrorMessage("Error: no card in this cell.");
    return;
  }
	pGrid->SetClipboard(pSelectedCard->copy());
}

CopyCardAction::~CopyCardAction()
{
}
