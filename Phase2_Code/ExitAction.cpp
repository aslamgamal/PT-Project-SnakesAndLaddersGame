#include "ExitAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"

ExitAction::ExitAction(ApplicationManager* pApp): Action(pApp)
{
}

void ExitAction::ReadActionParameters()
{
}

void ExitAction::Execute()
{
	pManager->GetGrid()->GetOutput()->PrintMessage("Closing the game ...");
}

ExitAction::~ExitAction()
{
}

