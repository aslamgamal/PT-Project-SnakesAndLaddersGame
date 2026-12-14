#pragma once
#include "Action.h"
#include"ApplicationManager.h"
class NewGameAction :
    public Action
{
public:
    NewGameAction(ApplicationManager* pApp);
    void ReadActionParameters();
    void Execute();
    ~NewGameAction();


};

