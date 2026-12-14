#pragma once
#include "ChessCard.h"
class Card_QUN :
    public ChessCard
{
public:
    Card_QUN(const CellPosition& pos);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    void Damageplayer(Grid* pGrid);
    virtual void Range(Grid* pGrid, bool highlighted);
    Card* copy() const;
    void save(ofstream& fout);
    void load(istream& fin);
    ~Card_QUN();
};

