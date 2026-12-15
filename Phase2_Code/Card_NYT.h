#pragma once
#include "ChessCard.h"
class Card_NYT :
    public ChessCard
{
public:
    Card_NYT(const CellPosition& pos);
    virtual void Apply(Grid* pGrid, Player* pPlayer);
    void SetRangearr(CellPosition range[8]);
    virtual void Range(Grid* pGrid, bool highlighted);
    bool IsInRange(CellPosition target) ;
    bool AnyPlayerInRange(Grid* pGrid) ;
    int Readbonustype(Grid* pGrid);
   
   
    Card* copy() const;
    void save(ofstream& fout);
    void load(istream& fin);
    ~Card_NYT();
};

