#include "ApplicationManager.h"

#include "Grid.h"
#include "AddCardAction.h"
#include "RollDiceAction.h"
#include "SelectCardAction.h"
#include "CopyCardAction.h"
#include "PasteCardAction.h"
#include "MoveCardAction.h"
#include "ShuffleCardAction.h"
#include "DeleteCardAction.h"
#include "SaveGridAction.h"
#include "OpenGridAction.h"
#include "InputDiceValue.h"
#include "ToDesignModeAction.h"
#include "ToPlayModeAction.h"
#include "NewGameAction.h"
#include "ExitAction.h"


///TODO: Add #include for all action types

ApplicationManager::ApplicationManager()
{
	// Create Input, output and Grid
	pOutput = new Output();
	pInput = pOutput->CreateInput();
	pGrid = new Grid(pInput, pOutput);
}

////////////////////////////////////////////////////////////////////////////////////

ApplicationManager::~ApplicationManager()
{
	delete pGrid;
}

//==================================================================================//
//								Interface Management Functions						//
//==================================================================================//

Grid * ApplicationManager::GetGrid() const
{
	return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
	pGrid->UpdateInterface();
}

//==================================================================================//
//								Actions Related Functions							//
//==================================================================================//

ActionType ApplicationManager::GetUserAction() const
{
	// Ask the input to get the action from the user.
	return pInput->GetUserAction();
}

////////////////////////////////////////////////////////////////////////////////////

// Creates an action and executes it
void ApplicationManager::ExecuteAction(ActionType ActType) 
{
	Action* pAct = NULL;

	// According to Action Type, create the corresponding action object
	switch (ActType)
	{

	case ADD_CARD:
		// create an object of AddCardAction here
		pAct = new AddCardAction(this);
		break;
	case SELECT_CARD:
		pAct = new SelectCardAction(this);
		break;
	case COPY_CARD:
		pAct = new CopyCardAction(this);
		break;
	case PASTE_CARD:
		pAct = new PasteCardAction(this);
		break;
	case MOVE_CARD:
		pAct = new MoveCardAction(this);
		break;
	case SHUFFLE_CARD:
		pAct = new ShuffleCardAction(this);
		break;
	case DELETE_CARD:
		pAct = new DeleteCardAction(this);
		break;
	case SAVE_GRID:
		pAct = new SaveGridAction(this);
		break;
	case OPEN_GRID:
		pAct = new OpenGridAction(this);
		break;
	case EXIT:
		pAct = new ExitAction(this);
		break;

	case TO_PLAY_MODE:
		pAct = new ToPlayModeAction(this); // temporary till you made its action class (CHANGE THIS LATTER)
		break;

	case ROLL_DICE:
		// create an object of RollDiceAction here
		pAct = new RollDiceAction(this);
		break;

	case TO_DESIGN_MODE:
		pAct = new ToDesignModeAction(this); // temporary till you made its action class (CHANGE THIS LATTER)
		break;


	case INPUT_DICE:
		pAct = new InputDiceValue(this);
		break;
	case NEW_GAME: 
		pAct = new NewGameAction(this);
		break;
		///TODO: Add a case for EACH Action type in the Design mode or Play mode

	case STATUS:	// a click on the status bar ==> no action
		return;
	}

	// Execute the created action
	if(pAct != NULL)
	{
		pAct->Execute(); // Execute
		delete pAct;	 // Action is not needed any more after executing ==> delete it
		pAct = NULL;
	}
}
