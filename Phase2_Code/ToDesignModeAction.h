#pragma once
#include "Action.h"
#include"ApplicationManager.h"
class ToDesignModeAction :
    public Action
{
    
public:
    ToDesignModeAction(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    ~ToDesignModeAction();
};

