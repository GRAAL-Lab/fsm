/*
 * fsm.h
 *
 *  Created on: May 11, 2016
 *      Author: wonder
 */

#ifndef FSM_FSM_H
#define FSM_FSM_H

#include <map>
#include <queue>
#include <string>
#include <vector>

namespace fsm {
    enum retval : int {
        ok,
		fail,
		no_new
	};
} // namespace fsm


#include "basecommand.h"
#include "baseevent.h"
#include "basestate.h"
#include "basetransition.h"

namespace fsm
{

class FSM {
public:
	     FSM       ( )             = default;
	     ~FSM      ( )             = default;
	     FSM       ( const FSM & ) = default;
	     FSM       ( FSM && )      = default;
	FSM& operator= ( const FSM & ) = default;
	FSM& operator= ( FSM && )      = default;

	retval AddState           ( const std::string &stateName, BaseState* stateClassPtr );
	retval SetStateCodeNumber ( const std::string &stateName, uint32_t stateCodeNumber );
	retval SetInitState       ( const std::string &initStateName );
	retval SetNextState       ( const std::string &landingStateName );
	retval ExecuteState       ( );
	retval ExecuteCommand     ( const std::string &commandName );
	retval ExecuteTransition  ( const std::string &transitionName );

	bool   CommandExists  ( const std::string &commandName );
	bool   CommandAllowed ( const std::string &commandName );

	retval AddCommand                ( const std::string &commandName, BaseCommand* commandClassPtr );
	retval EnableCommandInState      ( const std::string &stateName, const std::string &commandName, bool allows );
	retval DisableAllCommandsInState ( const std::string &stateName );

	retval AddTransitionFunction ( const std::string &transitionFunctionName, BaseTransition* transitionFunctionClassPtr );

	retval EnableTransition      ( const std::string &startingStateName, const std::string &landingStateName, bool allows );
	retval SetTransitionFunction ( const std::string &startingStateName, const std::string &landingStateName, const std::string &transitionFunctionName );

	retval DisableAllTransitionFromState ( const std::string &startingStateName );
	retval DisableAllTransitionToState   ( const std::string &landingStateName );

	retval AddEvent       ( const std::string &eventName, BaseEvent* eventClassPtr );
	retval EmitEvent      ( const std::string &eventName, int16_t priority );
	retval ExecuteEvent   ( const std::string &eventName );
	retval PropagateEvent ( const std::string &eventName );

	retval ProcessEventQueue ( );

	retval ClearEventQueue   ( );
	retval GetEventFromQueue ( std::string *eventName, int16_t *priority );

	retval SwitchState                 ( );
	void   FillStateCommandsEnabledMap ( std::map<std::string, std::vector<std::string> > *stateCommandsEnabledMap );

	std::string GetPreviousStateName ( ) const;
	std::string GetCurrentStateName  ( ) const;
	std::string GetNextStateName     ( ) const;

	uint32_t GetCurrentStateCodeNumber ( ) const;

private:
	void SetHooks( );

	struct BaseCommandStateKey {
		std::string stateName = { "" };
		std::string commandName = { "" };

		bool operator<(const BaseCommandStateKey& rhs) const {
			return ((stateName < rhs.stateName) || ((stateName == rhs.stateName) && (commandName < rhs.commandName)));
		}
	};

	struct BaseStateInfo {
		BaseState*  stateClassPtr = { nullptr };
		std::string stateName = { "unknown" };
		uint32_t    stateCodeNumber = { 0 };

		BaseStateInfo ( ) = default;

		bool operator!=(const BaseStateInfo& rhs) const {
			return (stateName != rhs.stateName);
		}
	};

	struct BaseCommandInfo {
		BaseCommand* commandClassPtr = { nullptr };
		std::string  commandName = { "" };

		BaseCommandInfo ( ) = default;
	};

	struct BaseTransitionInfo {
		BaseTransition* transitionFunctionClassPtr = { nullptr };
		std::string     transitionFunctionName = { "" };

		BaseTransitionInfo ( ) = default;
	};

	struct BaseEventInfo {
		BaseEvent*  eventClassPtr = { nullptr };
		std::string eventName = { "" };

		BaseEventInfo ( ) = default;
	};

	struct BaseTransitionsMapKey {
		std::string startingStateName = { "" };
		std::string landingStateName = { "" };

		bool operator<(const BaseTransitionsMapKey& rhs) const {
			return ((startingStateName < rhs.startingStateName) || ((startingStateName == rhs.startingStateName) && (landingStateName < rhs.landingStateName)));
		}
	};

	struct BaseEventPriorityKey {
		std::string eventName = { "" };
		int16_t     priority = { 0 };

		bool operator<(const BaseEventPriorityKey& rhs) const {
			return (priority < rhs.priority);
		}
	};

	BaseStateInfo previousStateInfo_;
	BaseStateInfo runningStateInfo_;
	BaseStateInfo nextStateInfo_;
	BaseState*    stateToExecute_ = { nullptr };

	std::map<BaseCommandStateKey, bool>          stateCommandsMap_;
	std::map<std::string, BaseStateInfo>         stateFunctionsMap_;
	std::map<std::string, BaseCommandInfo>       commandFunctionsMap_;
	std::map<std::string, BaseTransitionInfo>    transitionFunctionsMap_;
	std::map<std::string, BaseEventInfo>         eventFunctionsMap_;
	std::map<BaseTransitionsMapKey, bool>        transitionsMap_;
	std::map<BaseTransitionsMapKey, std::string> transitionTransitionFunctionsMap_;
	std::map<std::string, std::string>           metastateStateMap_;
	std::priority_queue<BaseEventPriorityKey>    eventQueue_;
};

} // namespace fsm

#endif // FSM_FSM_H
