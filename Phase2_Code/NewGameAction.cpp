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
	Output* pOut = pManager->GetGrid()->GetOutput();
	Input* pIn = pManager->GetGrid()->GetInput();
	Grid* pGrid = pManager->GetGrid();
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		pGrid->
	}
}

NewGameAction::~NewGameAction()
{
}
