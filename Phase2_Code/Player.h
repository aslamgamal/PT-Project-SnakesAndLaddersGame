#pragma once
#include "Grid.h"
#include "Cell.h"

class Player
{
	Cell * pCell;		   // pointer to the current Cell of the player

	const int playerNum;   // the player number (from 0 to MaxPlayerCount-1)
	                       // player number does NOT change after construction (const.)

	int lives;	     	   // current number of player lives
	int health;		       // current value of player's health
	int justRolledDiceNum; // the current dice number which is just rolled by the player


	// Mostafa Added the Following with their declaration <---
	bool extraRoll;      // true if the player has one extra dice roll to play now (Card_DIC)
	bool skipNextRoll;   // true if the player must skip his next turn (Card_DIC)

public:

	Player(Cell * pCell, int playerNum); // Constructor making any needed initializations
	Player();
	// ====== Setters and Getters ======

	void SetCell(Cell * cell);		// A setter for the pCell
	Cell* GetCell() const;			// A getter for the pCell
	void SetLives(int lives);		// A setter for the lives
	int GetLives() const;			// a getter for the lives
	int GetPlayerNum();
	void TakeDamage(Grid*pGrid,int d);
	void SendToStart(Grid* pGrid);
	void Receivebonus(bool extralife);
	///TODO: You can add setters and getters for data members here (if needed)


	// Mostafa Added the Following <---
	void SetHealth(int health);        // A setter for the health (kept between 0 and 100)
	int GetHealth() const;             // A getter for the health

	int GetJustRolledDiceNum() const;  // The dice number the player rolled in his last move

	void SetExtraRoll(bool extra);
	bool HasExtraRoll() const;
	void SetSkipNextRoll(bool skip);
	bool HasSkipNextRoll() const;
	// Mostafa Added the Previous <---

	// ====== Drawing Functions ======

	void Draw(Output* pOutput) const;			// Draws the Player's Circle on its current cell

	void ClearDrawing(Output* pOutput) const;	// Clears the Player's Circle from its current cell

	// ====== Game Functions ======
	bool Kill(Player* p); // Helper Kill (ASLAM)
	void Kill(Grid* pGrid); // (ASLAM)
	void Move(Grid * pGrid, int diceNumber);	// Moves the Player with the passed diceNumber 
	                                            // and Applies the card's effect (if any) of the destination cell 
	void Reset(Grid* pGrid);
	void AppendPlayerInfo(string & playersInfo) const; // Appends player's info to the input string, 
	                                                   // for example: P0(health, lives)




};

