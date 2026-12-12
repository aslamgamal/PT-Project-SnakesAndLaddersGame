#include "Card_BNS.h"

static const int MaxBonusLives = 3;    // lives bonus range: 0 to 3
static const int MaxBonusHealth = 100; // health bonus range: 0 to 100

Card_BNS::Card_BNS(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "BNS";
	addLives = true; // valid defaults
	amount = 1;
}

Card_BNS::~Card_BNS()
{
}

bool Card_BNS::SetAction(string action)
{
	if (action == "lives" || action == "l")
	{
		addLives = true;
		return true;
	}
	if (action == "health" || action == "h")
	{
		addLives = false;
		return true;
	}
	return false; // not a valid action
}

bool Card_BNS::SetAmount(int amount)
{
	int maxAmount = addLives ? MaxBonusLives : MaxBonusHealth;
	if (amount < 0 || amount > maxAmount)
		return false;

	this->amount = amount;
	return true;
}

void Card_BNS::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	// 1- The action
	string action;
	do
	{
		pOutput->PrintMessage("New Card_BNS: Enter the bonus type (lives or health) ...");
		action = pInput->GetString(pOutput);
	} while (!SetAction(action));

	// 2- The amount (its range depends on the action)
	int value;
	do
	{
		if (addLives)
			pOutput->PrintMessage("New Card_BNS: Enter the number of bonus lives (0 to 3) ...");
		else
			pOutput->PrintMessage("New Card_BNS: Enter the bonus health (0 to 100) ...");
		value = pInput->GetInteger(pOutput);
	} while (!SetAmount(value));

	pOutput->ClearStatusBar();
}

void Card_BNS::Apply(Grid* pGrid, Player* pPlayer)
{
	string actionText = addLives ? "lives" : "health";
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", " + actionText + "=" + to_string(amount) + ">" + ". Click to continue ...");

	// The Player setters keep lives between 0 and 3 and health between 0 and 100
	if (addLives)
		pPlayer->SetLives(pPlayer->GetLives() + amount); // health is not changed
	else
		pPlayer->SetHealth(pPlayer->GetHealth() + amount);
}

void Card_BNS::Save(ofstream& OutFile)
{
	SaveCommon(OutFile);
	OutFile << " " << (addLives ? "lives" : "health") << " " << amount << endl;
}

void Card_BNS::Load(ifstream& InFile)
{
	string action;
	int value;
	InFile >> action >> value;
	SetAction(action); // the action first, because the valid amount range depends on it
	SetAmount(value);
}
