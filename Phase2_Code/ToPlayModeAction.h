#pragma once
#include "Action.h"
#include"ApplicationManager.h"
class ToPlayModeAction :
    public Action
{
public:

    ToPlayModeAction(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    ~ToPlayModeAction();
};

