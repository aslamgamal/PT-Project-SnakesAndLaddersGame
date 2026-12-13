#include "SaveGridAction.h"
#include "Grid.h"
#include <fstream>
SaveGridAction::SaveGridAction(ApplicationManager* pApp):Action(pApp)
{
 filename = "";
}

void SaveGridAction::ReadActionParameters()
{
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	pOutput->PrintMessage("Enter the file name you would like to save in.");
	filename = pInput->GetString(pOutput);
	pOutput->ClearStatusBar();
}

void SaveGridAction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	ofstream fout;
	if (!fout.is_open())
		return;
	fout.open(filename);
	pGrid->saveall(fout);
	fout.close();
}

SaveGridAction::~SaveGridAction()
{
}


