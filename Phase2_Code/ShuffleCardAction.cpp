#include "ShuffleCardAction.h"
#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"
#include <cstdlib>
ShuffleCardAction::ShuffleCardAction(ApplicationManager* pApp):Action(pApp)
{
}

void ShuffleCardAction::ReadActionParameters()
{
}

void ShuffleCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	int totalnumofcells = NumHorizontalCells * NumVerticalCells;
	pGrid->clear();
	for (int i = totalnumofcells;i >= 2;i--)
	{
		int j = 1 + rand() % (i - 1);
		pGrid->switchcells(CellPosition(i), CellPosition(j));
	}
}

ShuffleCardAction::~ShuffleCardAction()
{
}


