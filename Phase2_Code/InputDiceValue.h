#pragma once
#include "Action.h"
#include"ApplicationManager.h"
class InputDiceValue :
    public Action
{
    int InVal = 0;
public:
    InputDiceValue(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    ~InputDiceValue();
};

