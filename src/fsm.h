/*
 * fsm.h
 *
 *  Created on: May 11, 2016
 *      Author: wonder
 */

#ifndef SRC_ORTOS_FSM_FSM_H_
#define SRC_ORTOS_FSM_FSM_H_

#include <string>
#include <map>
#include <vector>
#include <queue>

#include "basecommand.h"
#include "basestate.h"
#include "basetransition.h"
#include "baseevent.h"

namespace fsm
{

class FSM {
public:
	FSM(void);
	~FSM(void);

	int32_t AddState(std::string stateName, BaseState* stateClassPtr);
	int32_t SetStateCodeNumber(std::string stateName, uint32_t stateCodeNumber);
	int32_t SetInitState(std::string initStateName);
	int32_t SetNextState(std::string landingStateName);
	int32_t ExecuteState(void);
	int32_t ExecuteCommand(std::string commandName);
	int32_t ExecuteTransition(std::string transitionName);

	bool CommandExists(std::string commandName);
	bool CommandAllowed(std::string commandName);

	int32_t AddCommand(std::string commandName, BaseCommand* commandClassPtr);
	int32_t EnableCommandInState(std::string stateName, std::string commandName, bool allows);
	int32_t DisableAllCommandsInState(std::string stateName);

	int32_t AddTransitionFunction(std::string transitionFunctionName, BaseTransition* transitionFunctionClassPtr);

	int32_t EnableTransition(std::string startingStateName, std::string landingStateName, bool allows);
	int32_t SetTransitionFunction(std::string startingStateName, std::string landingStateName, std::string transitionFunctionName);

	int32_t DisableAllTransitionFromState(std::string startingStateName);
	int32_t DisableAllTransitionToState(std::string landingStateName);

	int32_t AddEvent(std::string eventName, BaseEvent* eventClassPtr);
	int32_t EmitEvent(std::string eventName, int16_t priority);
	int32_t ExecuteEvent(std::string eventName);
	int32_t PropagateEvent(std::string eventName);

	int32_t ProcessEventQueue();

	int32_t ClearEventQueue();
	int32_t GetEventFromQueue(std::string& eventName, int16_t& priority);

	int32_t SwitchState(void);
	void FillStateCommandsEnabledMap(std::map<std::string, std::vector<std::string> > &stateCommandsEnabledMap);

	std::string GetPreviousStateName(void);
	std::string GetCurrentStateName(void);
	std::string GetNextStateName(void);
	uint32_t GetCurrentStateCodeNumber(void);

private:
	void SetHooks(void);

	struct BaseCommandStateKey {
		std::string stateName;
		std::string commandName;

		bool operator<(const BaseCommandStateKey& rhs) const {
			return ((stateName < rhs.stateName) || ((stateName == rhs.stateName) && (commandName < rhs.commandName)));
		}
	};

	struct BaseStateInfo {
		BaseState* stateClassPtr;
		std::string stateName;
		uint32_t stateCodeNumber;

		BaseStateInfo(void) {
			stateClassPtr = NULL;
			stateCodeNumber = 0;
			stateName = "unknown";
		}

		bool operator!=(const BaseStateInfo& rhs) const {
			return (stateName != rhs.stateName);
		}
	};

	struct BaseCommandInfo {
		BaseCommand* commandClassPtr;
		std::string commandName;

		BaseCommandInfo(void) {
			commandClassPtr = NULL;
		}
	};

	struct BaseTransitionInfo {
		BaseTransition* transitionFunctionClassPtr;
		std::string transitionFunctionName;

		BaseTransitionInfo(void) {
			transitionFunctionClassPtr = NULL;
		}
	};

	struct BaseEventInfo {
		BaseEvent* eventClassPtr;
		std::string eventName;

		BaseEventInfo(void) {
			eventClassPtr = NULL;
		}
	};

	struct BaseTransitionsMapKey {
		std::string startingStateName;
		std::string landingStateName;

		bool operator<(const BaseTransitionsMapKey& rhs) const {
			return ((startingStateName < rhs.startingStateName) || ((startingStateName == rhs.startingStateName) && (landingStateName < rhs.landingStateName)));
		}
	};

	struct BaseEventPriorityKey {
		std::string eventName;
		int16_t priority;

		bool operator<(const BaseEventPriorityKey& rhs) const {
			return (priority < rhs.priority);
		}
	};

	BaseStateInfo previousStateInfo_;
	BaseStateInfo runningStateInfo_;
	BaseStateInfo nextStateInfo_;
	BaseState*    stateToExecute_;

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

#endif /* SRC_ORTOS_FSM_FSM_H_ */
