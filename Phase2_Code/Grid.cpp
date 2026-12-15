#include "Grid.h"

#include "Cell.h"
#include "Card.h"
#include "Player.h"

Grid::Grid(Input * pInput, Output * pOutput) : pInput(pInput), pOutput(pOutput) // Initializing pInput, pOutput
{
	// Allocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) // to allocate cells from bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // to allocate cells from left to right
		{
			cellList[i][j] = new Cell(i, j);
		}
	}

	// Allocate thePlayer Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		playerList[i] = new Player(cellList[NumVerticalCells-1][0], i); // first cell
		playerList[i]->Draw(pOutput); // initially draw players in the first cell
	}

	// Initialize currPlayerNumber with 0 (first player)
	currPlayerNumber = 0; // start with the first player
	ExistingPlayer = NULL;
	// Initialize clipboard with NULL
	clipboard = NULL;

	// Initialize endGame with false
	endGame = false;
	// initialize next card ID to 0, omar made this
	nextcardID = 0;
	// omar made this, set selected card to null
	selectedcard = NULL;
}

int Grid::getnextcardID()
{
	return nextcardID++;
}
bool Grid::setnextcardID(int nextID) // omar made it
{
	if (nextID < 0 || nextID == nextcardID)
	{
		return false;
	}
	nextcardID = nextID;
	return true;
	
}
// ========= Adding or Removing Cards to Cells =========


Player* Grid::GetExistingPlayer()
{
	return ExistingPlayer;
}

bool Grid::AddCardToCell(Card * pNewCard)  ///TODO: think if any validation is needed
{
	// Get the cell position of pNewCard
	if (pNewCard == NULL)
		return false;
	CellPosition pos = pNewCard->GetPosition();
	if (pos.IsValidCell()) // Check if valid position
	{
		// Get the previous Card of the Cell
		Card * pPrevCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if( pPrevCard)  // the cell already contains a card (if not null)
			return false; // do NOT add and return false

		// Set the card of the Cell with the new card
		cellList[pos.VCell()][pos.HCell()]->SetCard(pNewCard);
		return true; // indicating that addition is done
	}

	return false; // if not a valid position
}

void Grid::RemoveCardFromCell(const CellPosition & pos)
{
	if (pos.IsValidCell()) // Check if valid position
	{
		// Note: you can deallocate the object here before setting the pointer to null if it is needed
		Cell* checkingcell = cellList[pos.VCell()][pos.HCell()];
		Card* temp = checkingcell->GetCard();
		if (temp == selectedcard)
		{
			selectedcard = NULL;
			checkingcell->highlight(false);
		}
		cellList[pos.VCell()][pos.HCell()]->SetCard(NULL);
	}

}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
	// Clear the player's circle from the old cell position
	player->ClearDrawing(pOutput);

	// Set the player's CELL with the new position
	Cell * newCell = cellList[newPosition.VCell()][newPosition.HCell()];
	player->SetCell(newCell);	

	// Draw the player's circle on the new cell position
	player->Draw(pOutput);
}

void Grid::Killplayeratcell(CellPosition pos)
{
	for (int i = 0;i < MaxPlayerCount;i++) {
		if (playerList[i]->GetCell()->GetCellPosition().GetCellNum() == pos.GetCellNum()) {
			playerList[i]->Kill(this);
		}
	}
}

void Grid::Damageplayeratcell(CellPosition pos)
{
	for (int i = 0;i < MaxPlayerCount;i++) {
		if (playerList[i]->GetCell()->GetCellPosition().GetCellNum() == pos.GetCellNum()) {
			playerList[i]->TakeDamage(this, 25);
		}
	}
}

void Grid::SendPlayersToStartAtCell(const CellPosition& pos)
{
	for (int i = 0; i < MaxPlayerCount; i++)
		if (playerList[i]->GetCell()->GetCellPosition().GetCellNum() == pos.GetCellNum())
			playerList[i]->SendToStart(this);
}



// ========= Setters and Getters Functions =========


Input * Grid::GetInput() const
{
	return pInput;
}

Output * Grid::GetOutput() const
{
	return pOutput;
}

void Grid::SetClipboard(Card * pCard) // to be used in copy/cut
{
	// you may update slightly in implementation if you want (but without breaking responsibilities)
	delete clipboard;
	clipboard = pCard;
}

Card * Grid::GetClipboard() const // to be used in paste
{
	return clipboard;
}

void Grid::SetEndGame(bool endGame)
{
	this->endGame = endGame;
}

bool Grid::GetEndGame() const
{
	return endGame;
}

void Grid::AdvanceCurrentPlayer()
{
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount;
		Player* p = playerList[currPlayerNumber];
		if (p->GetLives() <= 0) 
			continue;                                   
		if (p->HasSkipNextRoll()) 
		{ 
			p->SetSkipNextRoll(false); 
			continue; 
		}  
		return;
	}
}

// ========= Other Getters =========


void Grid::SetSelectedCard(Card* c)
{
	selectedcard = c;
}

Card* Grid::GetSelectedCard()
{
	return selectedcard;
}

Player * Grid::GetCurrentPlayer() const
{
	return playerList[currPlayerNumber];
}

// ====== Added By Mostafa ======
Card* Grid::GetNextCard(const CellPosition & from) const
{
	for (int num = from.GetCellNum() + 1; num <= NumVerticalCells * NumHorizontalCells; num++)
	{
		CellPosition pos = CellPosition::GetCellPositionFromNum(num);
		Card * pCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if (pCard)
			return pCard;
	}
	return NULL;
}

Card* Grid::GetPreviousCard(const CellPosition & from) const
{
	for (int num = from.GetCellNum() - 1; num >= 1; num--)
	{
		CellPosition pos = CellPosition::GetCellPositionFromNum(num);
		Card * pCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if (pCard)
			return pCard;
	}
	return NULL;
}

// ====== Added By Mostafa ======

// ========= User Interface Functions =========


void Grid::SetCellHighlighted(CellPosition pos, bool highlighted)
{
	if (pos.IsValidCell()) {
		Cell* pCell = cellList[pos.VCell()][pos.HCell()];
		pCell->highlight(highlighted);
		pCell->Draw(pOutput);
	}
}

void Grid::ReDrawAllPlayers()
{
		for (int i = 0; i < MaxPlayerCount; i++)
			playerList[i]->Draw(pOutput);	
}

int Grid::Countcardswithcode(string code)
{
	int count = 0;
	for (int i = 0; i < NumVerticalCells; i++)
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			Card* pCard = cellList[i][j]->GetCard();
			if (pCard && pCard->GetCardCode() == code)
				count++;
		}
	return count;
}

bool Grid::Isplayeratcell(CellPosition pos)
{
	for (int i = 0;i < MaxPlayerCount;i++) {
		if (playerList[i]->GetCell()->GetCellPosition().GetCellNum() == pos.GetCellNum()) {
			return true;
		}
	}
	return false;
}

void Grid::Givebonus(CellPosition pos,bool extralife)
{
	for (int i = 0;i < MaxPlayerCount;i++) {
		if (playerList[i]->GetCell()->GetCellPosition().GetCellNum() == pos.GetCellNum()) {
			playerList[i]->Receivebonus(extralife);
		}
	}
}

void Grid::UpdateInterface() const
{
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		// 1- Draw cells with or without cards 
		for (int i = NumVerticalCells-1; i >= 0 ; i--) // bottom up
		{
			for (int j = 0; j < NumHorizontalCells; j++) // left to right
			{
				cellList[i][j]->Draw(pOutput);
			}
		}

		// 2- Draw players
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->Draw(pOutput);
		}
	}
	else // In PLAY Mode
	{
		// 1- Print Player's Info
		string playersInfo = "";
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->AppendPlayerInfo(playersInfo); // passed by reference
			if (i < MaxPlayerCount-1) // except the last player
				playersInfo += ", ";
		}
		playersInfo += " | Curr = " + to_string(currPlayerNumber);

		pOutput->PrintPlayersInfo(playersInfo);

		// Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
		//       so we do NOT need draw all players again in UpdateInterface() of the Play mode
		// In addition, cards do NOT change positions in Play Mode, so need to draw them here too
	}
}

void Grid::PrintErrorMessage(string msg)
{
	pOutput->PrintMessage(msg);
	int x, y;
	pInput->GetPointClicked(x, y);
	pOutput->ClearStatusBar();
}


bool Grid::isExistingPlayer(Cell* c)
{
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		if (i == currPlayerNumber)     
			continue;

		if (playerList[i]->GetCell() == c)
		{
			ExistingPlayer = playerList[i];
			return true;
		}
	}
	ExistingPlayer = NULL;
	return false;
}

void Grid::ResetGame()
{
	for (int i = 0; i < MaxPlayerCount; i++)
		playerList[i]->Reset(this);    
	currPlayerNumber = 0;            
	endGame = false;
}

void Grid::ClearHighlights()
{
	for (int i = 0; i < NumVerticalCells; i++)
		for (int j = 0; j < NumHorizontalCells; j++)
			cellList[i][j]->highlight(false);
}

bool Grid::selectcard(CellPosition& p)
{
	if (!p.IsValidCell())
	{
		return false;
	}
	Cell* pCell = cellList[p.VCell()][p.HCell()];
	Card* pCard = pCell->GetCard();
	if (!pCard)
		return false;
	if (selectedcard != NULL)
	{
		CellPosition oldP =  selectedcard->GetPosition();
		cellList[oldP.VCell()][oldP.HCell()]->highlight(false);
	}
	selectedcard = pCard;
	pCell->highlight(true);
	return true;
}

void Grid::NewGame()
{

}

void Grid::switchcells(CellPosition pos1, CellPosition pos2)
{
	if (!pos1.IsValidCell() || !pos2.IsValidCell())
	{
		PrintErrorMessage("Error: This is not a valid cell");
		return;
	}
	Card* pCard1 = cellList[pos1.VCell()][pos1.HCell()]->GetCard();
	Card* pCard2 = cellList[pos2.VCell()][pos2.HCell()]->GetCard();
	Cell* pCell1 = cellList[pos1.VCell()][pos1.HCell()];
	pCell1->SetCard(NULL);
	Cell* pCell2 = cellList[pos2.VCell()][pos2.HCell()];
	pCell2->SetCard(NULL);
	if (pCard1 != NULL)
	{
		pCell2->SetCard(pCard1);
		pCard1->SetPosition(pos2);
	}
	if (pCard2 != NULL)
	{
		pCell1->SetCard(pCard2);
		pCard2->SetPosition(pos1);
	}
}

void Grid::clear()
{
	if (selectedcard == NULL)
		return;
	CellPosition pos = selectedcard->GetPosition();
	Cell* pCell = cellList[pos.VCell()][pos.HCell()];
	pCell->highlight(false);
	selectedcard = NULL;
}

int Grid::countcells()
{
	int count = 0;
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			if (cellList[i][j]->GetCard() != NULL)
			{
				count++;
			}
		}
	}
	return count;
}

void Grid::saveall(ofstream& fout)
{
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			 Card* check = cellList[i][j]->GetCard();
			 if (check)
				 check->save(fout);
		}
	}
}

void Grid::removeall()
{
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{

			Card* removedcard = cellList[i][j]->GetCard();
			if (removedcard != NULL)
			{
				if (selectedcard != NULL)
				{
					CellPosition pos = selectedcard->GetPosition();
					cellList[pos.VCell()][pos.HCell()]->highlight(false);
					selectedcard = NULL;
				}
				CellPosition removedpos = removedcard->GetPosition();
				RemoveCardFromCell(removedpos);
			}
		}
	}
}
Grid::~Grid()
{
	delete pInput;
	delete pOutput;

	// Deallocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) 
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			delete cellList[i][j];
		}
	}

	// Deallocate the Player Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		delete playerList[i];
	}
	delete clipboard;
}
