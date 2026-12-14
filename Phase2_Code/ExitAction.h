#pragma once
#include "Action.h"
#include"ApplicationManager.h"
class ExitAction :
    public Action
{

public:
    ExitAction(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    ~ExitAction();
};

