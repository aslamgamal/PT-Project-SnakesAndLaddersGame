#include "OpenGridAction.h"
#include "Grid.h"
#include "Card.h"
#include "Card_LDR.h"
#include "Card_KNG.h"
#include "Card_QUN.h"
#include "Card_ROK.h"
#include "Card_NYT.h"
#include "Card_BNS.h"
#include "Card_CEL.h"
#include "Card_CRD.h"
#include "Card_DIC.h"
#include "Card_MOV.h"
#include "Card_SNK.h"
#include <istream>
OpenGridAction::OpenGridAction(ApplicationManager* pApp):Action(pApp)
{
}

void OpenGridAction::ReadActionParameters()
{
	Input* pInput = pManager->GetGrid()->GetInput();
	Output* pOutput = pManager->GetGrid()->GetOutput();
	pOutput->PrintMessage("Enter the file name you would like to open.");
	filename = pInput->GetString(pOutput);
	pOutput->ClearStatusBar();
}

void OpenGridAction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	if (filename == "")
		return;
	ifstream fin;
	fin.open(filename);
	if (!fin.is_open())
	{
		pGrid->PrintErrorMessage("Error: this file is not open or has an incorrect name, **MAKE SURE TO INCLUDE '.txt' IN THE END**.");
		return;
	}
	int count, id, cellnum;
	int nextid = -1;
	string cardcode;
	fin >> count;
	if (!fin)
	{
		pGrid->PrintErrorMessage("Error: the file data is incorrect.");
		return;
	}
	pGrid->removeall();
	for (int i = 0;i < count;i++)
	{
		fin >> id >> cardcode >> cellnum;
		if (!fin)
		{
			pGrid->PrintErrorMessage("Error: the file data is incorrect.");
			return;
		}
		if (cardcode == "LDR")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_LDR(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
		else if (cardcode == "KNG")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_KNG(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
		else if (cardcode == "QUN")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_QUN(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
		else if (cardcode == "ROK")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_ROK(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
			else if (cardcode == "NYT")
			{
				if (id > nextid)
					nextid = id;
				CellPosition pos(cellnum);
				Card* openedcard = new Card_NYT(pos);
				openedcard->setID(id);
				openedcard->load(fin);
				pGrid->setnextcardID(nextid + 1);
				bool added = pGrid->AddCardToCell(openedcard);
				if (!added)
				{
					pGrid->PrintErrorMessage("Error: the cards can not be added.");
					delete openedcard;
					return;
				}
			}
			else if (cardcode == "CRD")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_CRD(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}

			else if (cardcode == "BNS")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_BNS(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
			else if (cardcode == "SNK")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_SNK(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
			else if (cardcode == "MOV")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_MOV(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
			else if (cardcode == "CRD")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_KNG(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
			else if (cardcode == "CEL")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_CEL(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
			else if (cardcode == "DIC")
		{
			if (id > nextid)
				nextid = id;
			CellPosition pos(cellnum);
			Card* openedcard = new Card_DIC(pos);
			openedcard->setID(id);
			openedcard->load(fin);
			pGrid->setnextcardID(nextid + 1);
			bool added = pGrid->AddCardToCell(openedcard);
			if (!added)
			{
				pGrid->PrintErrorMessage("Error: the cards can not be added.");
				delete openedcard;
				return;
			}
		}
	}
	fin.close();
}

OpenGridAction::~OpenGridAction()
{
}
