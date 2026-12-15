#pragma once

#include "Player.h"
#include "CellPosition.h"
#include <string>
using namespace std;

// Base Class of All Types of Cards
// Note: We will make each type of Card in a separate class because:
// it may have additional data members, in addition, functions like: Apply(), ...etc. have different implementation depending on card type
class Card
{
protected:
	CellPosition position; // The current cell position of the card
	int ID;  //omar made it
	string cardCode; // A string representing the card code
public:
	Card(const CellPosition & pos);   // A Constructor for card that takes the cell position of it
	CellPosition GetPosition() const; // The getter of position
	int getID() const;
	bool GetFlag();
	bool setID(int id);
	void SetCardCode(string ccode);   // The setter of card number
	string GetCardCode();             // The getter of card number
	void Draw(Output* pOutput, bool highlighted) const;  // Draws a cell containing the "cardCode" in cell "position" with the correct color
	                                                  // It is not a virtual function, because same implementation for any Card Type
	int rr;
	bool flag;
	// ============ Virtual Functions ============

	///TODO: For each of the following virtual functions, decide if it should be [ pure ] virtual or not

	virtual void ReadCardInputs(Grid * pGrid);   // It reads the "design-mode" parameters specific for each Card Type
	                                             // It is a virtual function (implementation depends on Card Type)
	virtual bool Canbeadded(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer) = 0;  // Applys the effect/action of the card on the passed Player in "play-mode"
	virtual void changerows();                                              // For example, applying a ladder card is by moving player up, and so on
														   // It is a virtual function (implementation depends on Card Type)

	// The following functions are examples of what should be supported by the Card class
	// They should be overridden appropriately by each inherited class

	///TODO: Decide the parameters that you should pass to each function ====	
	
	//virtual void Save(ofstream &OutFile) = 0;	// Saves the GameObject parameters to the file
	//virtual void Load(ifstream &Infile) = 0;	// Loads and Reads the GameObject parameters from the file

	virtual	color GetCellColor() = 0; // Returns the cell background color of the card type
	virtual Card* copy() const = 0;     //omar made it
	bool SetPosition(CellPosition& pos); //Omar made it
	bool IsValidPlacement(Grid* pGrid) const;
	virtual void save(ofstream& fout);
	virtual void load(istream& fin);
	virtual ~Card(); // A Virtual Destructor
};