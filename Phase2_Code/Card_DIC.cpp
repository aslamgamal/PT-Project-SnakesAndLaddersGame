#include "Card_DIC.h"
#include "Card_DIC.h"
#include "CellPosition.h"
#include "NormalCard.h"

Card_DIC::Card_DIC(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "DIC";
	giveExtraRoll = true; // a valid default
}

Card_DIC::~Card_DIC()
{
}

bool Card_DIC::SetAction(string action)
{
	if (action == "extra" || action == "e")
	{
		giveExtraRoll = true;
		return true;
	}
	if (action == "skip" || action == "s")
	{
		giveExtraRoll = false;
		return true;
	}
	return false; // not a valid action
}

void Card_DIC::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	string action;
	do
	{
		pOutput->PrintMessage("New Card_DIC: Enter the action (extra roll or skip next roll) by typing extra or skip ...");
		action = pInput->GetString(pOutput);
	} while (!SetAction(action));

	pOutput->ClearStatusBar();
}

void Card_DIC::Apply(Grid* pGrid, Player* pPlayer)
{
	string actionText = giveExtraRoll ? "extra roll" : "skip next roll";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Action=" + actionText + ">" + ". Click to continue ...");

	// The player only stores the effect, the turn logic of the game reads these flags
	if (giveExtraRoll)
		pPlayer->SetExtraRoll(true);
	else
		pPlayer->SetSkipNextRoll(true);
}

Card* Card_DIC::copy() const
{
	return new Card_DIC(*this);
}

void Card_DIC::save(ofstream& fout)
{
	fout << ID << " " << cardCode << " " << position.GetCellNum() << " " <<giveExtraRoll << endl;
}

void Card_DIC::load(istream& fin)
{
	fin >> giveExtraRoll;
}

