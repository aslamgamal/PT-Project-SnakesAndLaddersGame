#include "ToDesignModeAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"
ToDesignModeAction::ToDesignModeAction(ApplicationManager* pApp):Action(pApp)
{
}

void ToDesignModeAction::ReadActionParameters()
{
}

void ToDesignModeAction::Execute()
{
    Grid* pGrid = pManager->GetGrid();

    pGrid->ResetGame();          // 1) players back on cell 1 (design mode shows them there)
    pGrid->ClearHighlights();    // 2) no leftover highlight
    pGrid->GetOutput()->CreateDesignModeToolBar();  // 3) sets MODE_DESIGN and draws the design toolbar
    pGrid->GetOutput()->ClearStatusBar();
}

ToDesignModeAction::~ToDesignModeAction()
{
}
