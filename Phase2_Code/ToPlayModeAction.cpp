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
	Output* pOut = pManager->GetGrid()->GetOutput();
	Input* pIn = pManager->GetGrid()->GetInput();
	Grid* pGrid = pManager->GetGrid();
	Player* p();
	// 1- Update Toolbar
	pOut->CreatePlayModeToolBar();
	// 2- Update Statusbar
	pOut->ClearStatusBar();
	// 3- Remove Selected Cards
	pGrid->clear();
	// 4- Draw Players 
	
}
ToPlayModeAction::~ToPlayModeAction()
{
}