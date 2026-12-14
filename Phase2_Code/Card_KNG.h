#pragma once
#include "ChessCard.h"
class Card_KNG :
    public ChessCard
{
public:
    Card_KNG(const CellPosition& pos);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual void Range(Grid* pGrid, bool highlighted);
    void Killplayers(Grid* pGrid);
    ~Card_KNG();
};

