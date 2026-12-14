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
	if (filename == "")
	{
		return;
	}
	ofstream fout;
	fout.open(filename);
	if (!fout.is_open())
	{
		pGrid->PrintErrorMessage("Error: The file is not open.");
		return;
	}
	fout << pGrid->countcells() << " "<<endl;
	pGrid->saveall(fout);
	fout.close();
}

SaveGridAction::~SaveGridAction()
{
}


