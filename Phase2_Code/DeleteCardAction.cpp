#include "DeleteCardAction.h"
#include "Grid.h"
#include "Card.h"

DeleteCardAction::DeleteCardAction(ApplicationManager* pApp) : Action(pApp)
{
}

void DeleteCardAction::ReadActionParameters()
{
    // nothing to read from the user
}

void DeleteCardAction::Execute()
{
    Grid* pGrid = pManager->GetGrid();

    // 1) get the selected card (NULL if nothing is selected)
    Card* pCard = pGrid->GetSelectedCard();
    if (pCard == NULL)
    {
        pGrid->PrintErrorMessage("Error: no card is selected. Click to continue ...");
        return;
    }

    // 2) take the card out of its cell
    CellPosition pos = pCard->GetPosition();
    pGrid->RemoveCardFromCell(pos);     // the cell now points to NULL

    // 3) free the card itself
    delete pCard;

    // 4) nothing is selected any more, and the cell is no longer highlighted
    pGrid->SetSelectedCard(NULL);
    pGrid->SetCellHighlighted(pos, false);

    pGrid->GetOutput()->PrintMessage("The selected card was deleted.");
}

DeleteCardAction::~DeleteCardAction()
{
}