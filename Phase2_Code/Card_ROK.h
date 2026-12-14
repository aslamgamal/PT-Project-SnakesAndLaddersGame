#pragma once
#include "ChessCard.h"
class Card_ROK :
    public ChessCard
{
public:
    Card_ROK(const CellPosition& pos);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    bool IsInRange(const CellPosition& target) const;
    virtual void Range(Grid* pGrid, bool highlighted);
    Card* copy() const;
    void save(ofstream& fout);
    void load(istream& fin);
    ~Card_ROK();
};

