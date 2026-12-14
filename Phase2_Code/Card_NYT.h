#pragma once
#include "ChessCard.h"
class Card_NYT :
    public ChessCard
{
public:
    Card_NYT(const CellPosition& pos);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual void Range(Grid* pGrid, bool highlighted);
    Card* copy() const;
    void save(ofstream& fout);
    void load(istream& fin);
    ~Card_NYT();
};

