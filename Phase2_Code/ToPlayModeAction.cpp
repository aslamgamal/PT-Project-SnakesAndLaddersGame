#include "ToPlayModeAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"
ToPlayModeAction::ToPlayModeAction(ApplicationManager* pApp):Action(pApp)
{
}
void ToPlayModeAction::ReadActionParameters()
{
}
void ToPlayModeAction::Execute()
{
    Grid* pGrid = pManager->GetGrid();

    pGrid->ClearHighlights();      
    pGrid->ResetGame();            
    pGrid->UpdateInterface();      
    pGrid->GetOutput()->CreatePlayModeToolBar();   
    pGrid->GetOutput()->ClearStatusBar();
}
ToPlayModeAction::~ToPlayModeAction()
{
}