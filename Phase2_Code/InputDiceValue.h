#pragma once
#include "Action.h"
#include"ApplicationManager.h"
class InputDiceValue :
    public Action
{
    int InVal;
public:
    InputDiceValue(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    ~InputDiceValue();
};

