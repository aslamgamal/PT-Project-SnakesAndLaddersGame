#pragma once
#include "ChessCard.h"
class Card_KNG :
    public ChessCard
{
    int count;
public:
    Card_KNG(const CellPosition& pos);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    virtual void Range(Grid* pGrid, bool highlighted);
    void Killplayers(Grid* pGrid);
    void increasecount();
    int getcount();
    Card* copy() const;
    void save(ofstream& fout);
    void load(istream& fin);
    ~Card_KNG();
};

