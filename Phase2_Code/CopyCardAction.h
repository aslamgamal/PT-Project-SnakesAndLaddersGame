#pragma once
#include "Action.h"
class CopyCardAction:public Action //entire class created by omar
{
public:
	CopyCardAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~CopyCardAction();
};

