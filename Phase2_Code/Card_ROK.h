#pragma once
#include "ChessCard.h"
class Card_ROK :
    public ChessCard
{
public:
    Card_ROK(const CellPosition& pos);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual void Range(Grid* pGrid, bool highlighted);
    ~Card_ROK();
};

