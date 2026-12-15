#include "Card_NYT.h"

Card_NYT::Card_NYT(const CellPosition& pos):ChessCard(pos)
{
	cardCode = "NYT";
}

void Card_NYT::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ">. Click to continue ...");
	Range(pGrid, true);
	bool playerInRange = AnyPlayerInRange(pGrid);
	for (int click = 0; click < 2; click++)
	{
		pGrid->GetOutput()->PrintMessage("Click a highlighted cell to give a bonus ...");
		CellPosition clicked;
		bool valid = false;
		while (!valid)
		{
			clicked = pGrid->GetInput()->GetCellClicked();

			if (IsInRange(clicked)) {
				if (!playerInRange || pGrid->Isplayeratcell(clicked)) {
					valid = true;
				}
			}
		}
		if (pGrid->Isplayeratcell(clicked))     // an empty cell does nothing
		{
			int type = Readbonustype(pGrid);
			bool extralife;
			if (type == 1) {
				extralife = true;
			}
			else
				extralife = false;
			pGrid->Givebonus(clicked, extralife);
		}
	}
	pGrid->GetOutput()->ClearStatusBar();
	Range(pGrid, false);
}

void Card_NYT::SetRangearr(CellPosition range[8])
{
	CellPosition pos = GetPosition();
	int v = pos.VCell();
	int h = pos.HCell();
	const int r = 8;
	int longstep = 2;
	int shortstep = 1;
	CellPosition right_u(v - longstep, h + shortstep);
	CellPosition right_d(v + longstep, h + shortstep);
	CellPosition left_u(v - longstep, h - shortstep);
	CellPosition left_d(v + longstep, h - shortstep);
	CellPosition upper_r(v - shortstep, h + longstep);
	CellPosition upper_l(v - shortstep, h - longstep);
	CellPosition down_r(v + shortstep, h + longstep);
	CellPosition down_l(v + shortstep, h - longstep);
	range[0] = right_u;
	range[1] = right_d;
	range[2] = left_u;
	range[3] = left_d;
	range[4] = upper_r;
	range[5] = upper_l;
	range[6] = down_r;
	range[7] = down_l;
}

void Card_NYT::Range(Grid* pGrid, bool highlighted)
{
	CellPosition range[8];
	SetRangearr(range);
	for (int i = 0;i < 8;i++) {
		if (range[i].IsValidCell()) {
			pGrid->SetCellHighlighted(range[i], highlighted);
		}
	}
	pGrid->ReDrawAllPlayers();
}

bool Card_NYT::IsInRange(CellPosition target)
{
	if (!target.IsValidCell()) {
		return false;
	}
	CellPosition range[8];
	SetRangearr(range);
	for (int i = 0;i < 8;i++) {
		if (range[i].IsValidCell() && range[i].VCell() == target.VCell() && range[i].HCell() == target.HCell()) {
			return true;
		}
	}
	return false;
}

bool Card_NYT::AnyPlayerInRange(Grid* pGrid)
{
	CellPosition range[8];
	SetRangearr(range);

	for (int i = 0; i < 8; i++)
		if (range[i].IsValidCell() && pGrid->Isplayeratcell(range[i])) {
			return true;
		}

	return false;
}

int Card_NYT::Readbonustype(Grid* pGrid)
{
	int type = 0;
	while (type != 1 && type != 2) 
	{
		pGrid->GetOutput()->PrintMessage("Enter 1 for an extra life or 2 for +25% health");
		type = pGrid->GetInput()->GetInteger(pGrid->GetOutput());
	}
	return type;
}

Card* Card_NYT::copy() const
{
	return new Card_NYT(*this);

}

void Card_NYT::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << endl;
}

void Card_NYT::load(istream& fin)
{
}

Card_NYT::~Card_NYT()
{
}
