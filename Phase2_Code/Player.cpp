#include "Player.h"
#include"Output.h"
#include"Input.h"
#include "NormalCard.h"
#include "ChessCard.h"
#include "ApplicationManager.h"

Player::Player(Cell * pCell, int playerNum) : lives(3), health(100), playerNum(playerNum), justRolledDiceNum(0), extraRoll(false), skipNextRoll(false)
{
	this->pCell = pCell;
		// Make all the needed initialization or validations

} // Constructor Edited by Mostafa


// ====== Setters and Getters ======

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

// ======  Mostafa Edited SetLives and Add the other things below =========
void Player::SetLives(int lives)
{
	// lives are always between 0 and 3
	if (lives > 3)
		lives = 3;
	if (lives < 0)
		lives = 0;
	this->lives = lives;
	// Make any needed validations
}
int Player::GetLives() const
{
	return lives;
}

int Player::GetPlayerNum()
{
	return playerNum;
}

void Player::TakeDamage(Grid*pGrid,int d)
{
	if (lives == 0) {
		return;
	}
	health -= d;
	if (health <= 0) {
		Kill(pGrid);
	}
}

void Player::SendToStart(Grid* pGrid)
{
	pGrid->UpdatePlayerCell(this, CellPosition(1));
}

void Player::Receivebonus(bool extralife)
{
	if (lives <= 0) {
		return;
	}
	if (extralife) {
		lives++;
		if (lives > 3) {
			lives = 3;
		}
	}
	else {
		health = health + health * 25 / 100;
		if (health > 100) {
			health = 100;
		}
	}
	
}

void Player::SetHealth(int health)
{
	// health is always between 0 and 100
	if (health > 100)
		health = 100;
	if (health < 0)
		health = 0;
	this->health = health;
}

int Player::GetHealth() const
{
	return health;
}

int Player::GetJustRolledDiceNum() const
{
	return justRolledDiceNum;
}

void Player::SetExtraRoll(bool extra)
{
	extraRoll = extra;
}

bool Player::HasExtraRoll() const
{
	return extraRoll;
}

void Player::SetSkipNextRoll(bool skip)
{
	skipNextRoll = skip;
}

bool Player::HasSkipNextRoll() const
{
	return skipNextRoll;
}

// ======== Mostafa Added the Previous =========

// ====== Drawing Functions ======

void Player::Draw(Output* pOutput) const
{
	color playerColor = UI.PlayerColors[playerNum];
	
	///TODO: use the appropriate output function to draw the player with "playerColor"
	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
}

void Player::ClearDrawing(Output* pOutput) const
{
	// To remove the player from cell, draw the player circle with the cell background color
	Card* pCard = pCell->GetCard();
	color cellColor;
	if(pCard)
	{
		 cellColor = pCell->GetCard()->GetCellColor();
	}
	else
	{
		cellColor = UI.CellColor_NoCard;
	}
	

	///TODO: Use UI.CellColor_NoCard, UI.CellColor_HasNormCard, UI.CellColor_HasChessCard 
	//       appropriately to set the cellColor variable.
	
	//       You will use pCell->GetCard() of class Cell and GetCellColor() of class Card
	//       (Note: NO need for the dynamic_cast here to know the color, 
	//              the virtual GetCellColor() performs the operation)
	
	
	///TODO: use the appropriate output function to draw the player with "cellColor" (to clear it)
	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);

}

// ====== Game Functions ======

void Player::Kill(Grid* pGrid)
{
	if (lives <= 0)
		return;
	this->lives--;
	this->health = 100;
	pGrid->UpdatePlayerCell(this, CellPosition(1));
}
void Player::Move(Grid * pGrid, int diceNumber)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==
	if (lives <= 0)
		return;
	// 1- Set the justRolledDiceNum with the passed diceNumber, this data is used in some cards
	justRolledDiceNum = diceNumber;
	// 2- Get the player current cell position, say "position", and add to it the diceNumber to update it with the new position
	//    Using the appropriate function of CellPosition class
	CellPosition position = pCell->GetCellPosition(); 
	int m = position.GetCellNumFromPosition(position) + diceNumber;
	if (m > 100)
		return;
	if (m == 100)
	{
		pGrid->SetEndGame(true);
		return;
	}
	CellPosition next = position.GetCellPositionFromNum(m);
	
	Player* pp = pGrid->GetExistingPlayer();

	// 3- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed "position" (the updated one)
	//    the importance of this function is that it Updates the pCell pointer of the player and Draws it in the new position
	pGrid->UpdatePlayerCell(this, next);
	// 4- If the destination cell of the move contains another existing player, kill the existing player (Collision Rule)
	if (pGrid->isExistingPlayer(pCell))
	{
		Player* pp = pGrid->GetExistingPlayer();
		pp->Kill(pGrid);
	}
	// 5- Apply() the card of the reached destination cell (if any)
	Card* DestCard = pCell->GetCard();
	if (DestCard != NULL)
	{
		DestCard->Apply(pGrid, this);
	}
	// 6- Check if the player reached the end cell of the whole game, and if yes, Set end game with true: pGrid->SetEndGame(true)
	
	// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).

}

void Player::Reset(Grid* pGrid)
{
	pGrid->UpdatePlayerCell(this, CellPosition(1));  
	lives = 3;                  
	health = 100;
	justRolledDiceNum = 0;
	extraRoll = false;
	skipNextRoll = false;
}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(health) + ", ";
	playersInfo += to_string(lives) + ")";
}
