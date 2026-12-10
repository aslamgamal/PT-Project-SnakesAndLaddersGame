#pragma once
#include "Action.h"
#include "CellPosition.h"
class SelectCardAction: public Action
{
	CellPosition cardPosition;
public: 
	SelectCardAction(ApplicationManager* pApp);
	virtual void ReadActionParameters(); 
	virtual void Execute(); 
	virtual ~SelectCardAction();

};

