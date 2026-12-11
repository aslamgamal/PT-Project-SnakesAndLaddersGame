#pragma once
#include "Action.h"
#include "CellPosition.h"
class PasteCardAction: public Action // entire class created by omar
{
	CellPosition pastePosition;
public: 
	PasteCardAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~PasteCardAction();

};

