#include "NewGameAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"
NewGameAction::NewGameAction(ApplicationManager* pApp): Action(pApp)
{
}

void NewGameAction::ReadActionParameters()
{
}

void NewGameAction::Execute()
{
    Grid* pGrid = pManager->GetGrid();

    pGrid->ResetGame();   

    pGrid->GetOutput()->PrintMessage("New game started!");
}

NewGameAction::~NewGameAction()
{
}
