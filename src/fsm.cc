/*
 * //ortos_fsm.cc
 *
 *  Created on: May 11, 2016
 *      Author: wonder
 */

#include <iostream>
#include "fsm.h"
#include "termcolor.h"

namespace fsm
{

FSM::FSM(void)
{
	stateToExecute_ = NULL;
}

FSM::~FSM(void)
{

}

int32_t FSM::AddState(std::string stateName, BaseState* stateClassPtr)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::AddState", "Adding state \"%s\" (state class pointer %p)", stateName.c_str(), (void*)stateClassPtr);
	std::cout<<termcolor::green<<"FSM::AddState"<<" | "<<"Adding state "<<stateName.c_str()<<" (state class pointer "<<stateClassPtr<<")\n"<<termcolor::reset;

	if (stateClassPtr == NULL) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddState", "State \"%s\" impossible to add: null state pointer)", stateName.c_str());
		return false;
	}

	if (stateFunctionsMap_.count(stateName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddState", "The state \"%s\" already exists in the mapping", stateName.c_str());
		return false;
	} else if (metastateStateMap_.count(stateName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddState", "The metastate \"%s\" already exists in the mapping", stateName.c_str());
		return false;
	} else {
		BaseStateInfo stateInfo;
		stateInfo.stateClassPtr = stateClassPtr;
		stateInfo.stateName = stateName;

		stateFunctionsMap_[stateName] = stateInfo;
	}

	return true;
}

int32_t FSM::SetStateCodeNumber(std::string stateName, uint32_t stateCodeNumber)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::SetStateCodeNumber", "Setting code number %u for state \"%s\"", stateCodeNumber, stateName.c_str());

	if (stateFunctionsMap_.count(stateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetStateCodeNumber", "State \"%s\" doesn't exists in the mapping", stateName.c_str());
		return false;
	} else {
		if (stateFunctionsMap_[stateName].stateCodeNumber != 0)
			//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetStateCodeNumber", "Changing code number for state \"%s\" from %u to %u", stateName.c_str(), stateFunctionsMap_[stateName].stateCodeNumber, stateCodeNumber);

			stateFunctionsMap_[stateName].stateCodeNumber = stateCodeNumber;

		return true;
	}
}

int32_t FSM::SetInitState(std::string initStateName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::SetInitState", "Setting \"%s\" as init state", initStateName.c_str());

	if (stateFunctionsMap_.count(initStateName) > 0) {
		nextStateInfo_ = stateFunctionsMap_[initStateName];
		return SwitchState();
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::SetInitState", "Cannot set init state to \"%s\" because it's unknown", initStateName.c_str());
	}

	return false;
}

int32_t FSM::SetNextState(std::string landingStateName)
{
	std::string convertedStateName;

	if (metastateStateMap_.count(landingStateName) > 0) {
		convertedStateName = metastateStateMap_[landingStateName];
		//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::SetNextState", "Metastate \"%s\" found -> using associated state \"%s\"", landingStateName.c_str(), convertedStateName.c_str());
	} else {
		convertedStateName = landingStateName;
	}

	if (convertedStateName == runningStateInfo_.stateName) {
		// silently accept the self-transition
		return true;
	}

	if (stateFunctionsMap_.count(convertedStateName) > 0) {
		BaseTransitionsMapKey key;
		key.startingStateName = runningStateInfo_.stateName;
		key.landingStateName = convertedStateName;

		if (transitionsMap_.count(key) > 0) {
			bool allowed = transitionsMap_[key];

			if (allowed == true) {
				if (nextStateInfo_ != runningStateInfo_ && nextStateInfo_.stateName != convertedStateName) {
					//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetNextState", "A transition from state \"%s\" to state \"%s\" already planned is going to be replaced by this new transition (from \"%s\" to \"%s\")", runningStateInfo_.stateName.c_str(), nextStateInfo_.stateName.c_str(), runningStateInfo_.stateName.c_str(), convertedStateName.c_str());
				}

				nextStateInfo_ = stateFunctionsMap_[convertedStateName];

				return true;
			} else {
				//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetNextState", "Transition from state \"%s\" to state \"%s\" is forbidden", runningStateInfo_.stateName.c_str(), convertedStateName.c_str());
				return false;
			}
		} else {
			//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::SetNextState", "Cannot set next state to \"%s\" because the transition from state \"%s\" to state \"%s\" is unknown", convertedStateName.c_str(), runningStateInfo_.stateName.c_str(), convertedStateName.c_str());
		}
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::SetNextState", "Cannot set next state to \"%s\" because it's unknown", convertedStateName.c_str());
	}

	return false;
}

int32_t FSM::ExecuteState(void)
{
	if (stateToExecute_ == NULL) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteState", "Current running state function hook is NULL! (that shouldn't be possible....maybe you forgot FSM::SetInitState call)");
		std::cout<<termcolor::red<<"FSM::ExecuteState"<<" | "<<"Current running state function hook is NULL!\n"<<termcolor::reset;
		return false;
	}

	std::cout<<"24-1\n";
	stateToExecute_->Begin();
	std::cout<<"24-2\n";
	stateToExecute_->Execute();
	std::cout<<"24-3\n";
	stateToExecute_->End();
	std::cout<<"24-4\n";

	return true;
}

int32_t FSM::ExecuteCommand(std::string commandName)
{
	BaseCommandInfo commandInfo;

	if (commandFunctionsMap_.count(commandName) > 0) {
		commandInfo = commandFunctionsMap_[commandName];
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteCommand", "Command \"%s\" not found", commandName.c_str());
		std::cout<<termcolor::red<<"FSM::ExecuteCommand"<<" | "<<"Command "<<commandName.c_str()<<" not found\n"<<termcolor::reset;
		return false;
	}

	BaseCommandStateKey key;
	key.stateName = runningStateInfo_.stateName;
	key.commandName = commandName;
	bool allowed;

	if (stateCommandsMap_.count(key) > 0) {
		// command exists and the mapping with the state as well
		allowed = stateCommandsMap_[key];
		if (allowed == true) {
			if (commandInfo.commandClassPtr == NULL) {
				//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteCommand", "Command class hook is null! (that shouldn't be possible....)");
				return false;
			}
			//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "FSM::ExecuteCommand", "Executing command \"%s\"", commandName.c_str());
			return (commandInfo.commandClassPtr->Execute());
		} else {
			std::cout<<termcolor::red<<"FSM::ExecuteCommand"<<" | "<<"Command "<<commandName.c_str()<<" cannot be used in state"<<runningStateInfo_.stateName.c_str()<<"\n"<<termcolor::reset;
			//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::ExecuteCommand", "Command \"%s\" cannot be used in state \"%s\"", commandName.c_str(), runningStateInfo_.stateName.c_str());
			return false;
		}
	} else {
		std::cout<<termcolor::red<<"FSM::ExecuteCommand"<<" | "<<"Command "<<commandName.c_str()<<" is not associated to state "<<runningStateInfo_.stateName.c_str()<<"\n"<<termcolor::reset;
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteCommand", "Command \"%s\" is not associated to state \"%s\"", commandName.c_str(), runningStateInfo_.stateName.c_str());
		return false;
	}
}

int32_t FSM::ExecuteTransition(std::string transitionName)
{
	BaseTransitionInfo transitionInfo;

	if (transitionFunctionsMap_.count(transitionName) > 0) {
		transitionInfo = transitionFunctionsMap_[transitionName];
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::ExecuteTransition", "missing transition \"%s\" function class ptr (that shouldn't possible...) ", transitionName.c_str());
		return false;
	}

	if (transitionInfo.transitionFunctionClassPtr == NULL) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteTransition", "Transition class hook is null! (that shouldn't be possible....)");
		return false;
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "FSM::ExecuteTransition", "Executing transition \"%s\"", transitionName.c_str());
	return (transitionInfo.transitionFunctionClassPtr->Execute());
}

bool FSM::CommandExists(std::string commandName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::CommandExists", "Checking command \"%s\"", commandName.c_str());

	if (commandFunctionsMap_.count(commandName) > 0) {
		return true;
	}

	return false;
}

bool FSM::CommandAllowed(std::string commandName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::CommandAllowed", "Checking command \"%s\"", commandName.c_str());

	BaseCommandStateKey key;
	key.stateName = runningStateInfo_.stateName;
	key.commandName = commandName;

	if (stateCommandsMap_.count(key) > 0) {
		if (stateCommandsMap_[key] == true) {
			return true;
		}
	}

	return false;
}

int32_t FSM::AddCommand(std::string commandName, BaseCommand* commandClassPtr)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::AddCommand", "Adding command \"%s\" (function class pointer %p)", commandName.c_str(), (void*)commandClassPtr);

	if (commandFunctionsMap_.count(commandName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddCommand", "A command named \"%s\" already exists in the mapping", commandName.c_str());
		return false;
	} else {
		BaseCommandInfo commandInfo;
		commandInfo.commandClassPtr = commandClassPtr;
		commandInfo.commandName = commandName;
		commandFunctionsMap_[commandName] = commandInfo;
	}

	return true;
}

int32_t FSM::EnableCommandInState(std::string stateName, std::string commandName, bool allows)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::EnableCommandInState", "%s command \"%s\" in state \"%s\"", allows ? "Enabling" : "Disabling", commandName.c_str(), stateName.c_str());

	if (commandFunctionsMap_.count(commandName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::EnableCommandInState", "Command \"%s\" doesn't exists in the mapping", commandName.c_str());
		return false;
	} else if (stateFunctionsMap_.count(stateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::EnableCommandInState", "State \"%s\" doesn't exists in the mapping", stateName.c_str());
		return false;
	}

	BaseCommandStateKey key;
	key.stateName = stateName;
	key.commandName = commandName;
	stateCommandsMap_[key] = allows;

	return true;
}

int32_t FSM::DisableAllCommandsInState(std::string stateName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::DisableAllCommandsInState", "Disabling all commands in state \"%s\"", stateName.c_str());

	if (stateFunctionsMap_.count(stateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::DisableAllCommandsInState", "State \"%s\" doesn't exists in the mapping", stateName.c_str());
		return false;
	}

	BaseCommandStateKey key;
	key.stateName = stateName;

	std::map<std::string, BaseCommandInfo>::iterator command;
	for (command = commandFunctionsMap_.begin(); command != commandFunctionsMap_.end(); ++command) {
		key.commandName = command->first;
		stateCommandsMap_[key] = false;
	}

	return true;
}

int32_t FSM::AddTransitionFunction(std::string transitionFunctionName, BaseTransition* transitionFunctionClassPtr)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::AddTransitionFunction", "Adding transition function \"%s\" (transition class pointer %p)", transitionFunctionName.c_str(), (void*)transitionFunctionClassPtr);

	if (transitionFunctionsMap_.count(transitionFunctionName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddTransitionFunction", "A transition named \"%s\" already exists in the mapping", transitionFunctionName.c_str());
		return false;
	} else {
		BaseTransitionInfo transitionInfo;
		transitionInfo.transitionFunctionClassPtr = transitionFunctionClassPtr;
		transitionInfo.transitionFunctionName = transitionFunctionName;
		transitionFunctionsMap_[transitionFunctionName] = transitionInfo;
	}

	return true;
}

int32_t FSM::EnableTransition(std::string startingStateName, std::string landingStateName, bool allows)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::EnableTransition", "%s transition from \"%s\" to \"%s\"", allows ? "Enabling" : "Disabling", startingStateName.c_str(), landingStateName.c_str());

	if (stateFunctionsMap_.count(startingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::EnableTransition", "Starting state \"%s\" doesn't exists in the mapping", startingStateName.c_str());
		return false;
	} else if (stateFunctionsMap_.count(landingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::EnableTransition", "Landing state \"%s\" doesn't exists in the mapping", landingStateName.c_str());
		return false;
	}

	BaseTransitionsMapKey key;
	key.startingStateName = startingStateName;
	key.landingStateName = landingStateName;
	transitionsMap_[key] = allows;

	return true;
}

int32_t FSM::SetTransitionFunction(std::string startingStateName, std::string landingStateName,
		std::string transitionFunctionName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::SetTransitionFunction", "Setting transition \"%s\" from state \"%s\" to state \"%s\"", transitionFunctionName.c_str(), startingStateName.c_str(), landingStateName.c_str());

	if (stateFunctionsMap_.count(startingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetTransitionFunction", "Starting state \"%s\" doesn't exists in the mapping", startingStateName.c_str());
		return false;
	} else if (stateFunctionsMap_.count(landingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetTransitionFunction", "Landing state \"%s\" doesn't exists in the mapping", landingStateName.c_str());
		return false;
	} else if (transitionFunctionsMap_.count(transitionFunctionName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetTransitionFunction", "Transition function \"%s\" doesn't exists in the mapping", transitionFunctionName.c_str());
		return false;
	} else {
		BaseTransitionsMapKey key;
		key.startingStateName = startingStateName;
		key.landingStateName = landingStateName;

		if (transitionsMap_.count(key) == 0) {
			//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetTransitionFunction", "Cannot set \"%s\" as transition function because the transition from state \"%s\" to state \"%s\" is unknown", transitionFunctionName.c_str(), startingStateName.c_str(), landingStateName.c_str());
			return false;
		} else {
			transitionTransitionFunctionsMap_[key] = transitionFunctionName;
			return true;
		}
	}
}

int32_t FSM::DisableAllTransitionFromState(std::string startingStateName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::DisableAllTransitionFromState", "Disabling all transitions from state \"%s\"", startingStateName.c_str());

	if (stateFunctionsMap_.count(startingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::DisableAllTransitionFromState", "Starting state \"%s\" doesn't exists in the mapping", startingStateName.c_str());
		return false;
	}

	BaseTransitionsMapKey key;
	key.startingStateName = startingStateName;

	std::map<std::string, BaseStateInfo>::iterator state;
	for (state = stateFunctionsMap_.begin(); state != stateFunctionsMap_.end(); ++state) {
		key.landingStateName = state->first;
		transitionsMap_[key] = false;
	}

	return true;
}

int32_t FSM::DisableAllTransitionToState(std::string landingStateName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::DisableAllTransitionToState", "Disabling all transitions to state \"%s\"", landingStateName.c_str());

	if (stateFunctionsMap_.count(landingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::DisableAllTransitionToState", "Landing state \"%s\" doesn't exists in the mapping", landingStateName.c_str());
		return false;
	}

	BaseTransitionsMapKey key;
	key.landingStateName = landingStateName;

	std::map<std::string, BaseStateInfo>::iterator state;
	for (state = stateFunctionsMap_.begin(); state != stateFunctionsMap_.end(); ++state) {
		key.startingStateName = state->first;
		transitionsMap_[key] = false;
	}

	return true;
}

int32_t FSM::AddEvent(std::string eventName, BaseEvent* eventClassPtr)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::AddEvent", "Adding event \"%s\" (function class pointer %p)", eventName.c_str(), (void*)eventClassPtr);

	if (eventFunctionsMap_.count(eventName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddEvent", "An event named \"%s\" already exists in the mapping", eventName.c_str());
		return false;
	} else {
		BaseEventInfo eventInfo;
		eventInfo.eventClassPtr = eventClassPtr;
		eventInfo.eventName = eventName;
		eventFunctionsMap_[eventName] = eventInfo;
	}

	return true;
}

int32_t FSM::EmitEvent(std::string eventName, int16_t priority)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::EmitEvent", "Emitting event \"%s\"", eventName.c_str());

	BaseEventPriorityKey eventPriorityKey;

	if (eventFunctionsMap_.count(eventName) > 0) {
		eventPriorityKey.eventName = eventName;
		eventPriorityKey.priority = priority;
		eventQueue_.push(eventPriorityKey);
		return true;
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::EmitEvent", "Event \"%s\" not found", eventName.c_str());
		return false;
	}
}

int32_t FSM::ExecuteEvent(std::string eventName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ExecuteEvent", "Executing event \"%s\" code", eventName.c_str());

	BaseEventInfo eventInfo;

	if (eventFunctionsMap_.count(eventName) > 0) {
		eventInfo = eventFunctionsMap_[eventName];

		return eventInfo.eventClassPtr->Execute();
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteEvent", "Event \"%s\" not found", eventName.c_str());
		return false;
	}
}

int32_t FSM::PropagateEvent(std::string eventName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::PropagateEvent", "Executing event \"%s\" Propagate code", eventName.c_str());

	BaseEventInfo eventInfo;

	if (eventFunctionsMap_.count(eventName) > 0) {
		eventInfo = eventFunctionsMap_[eventName];

		return eventInfo.eventClassPtr->Propagate();
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::PropagateEvent", "Event \"%s\" not found", eventName.c_str());
		return false;
	}
}

int32_t FSM::ProcessEventQueue()
{
	std::string eventName;
	int16_t priority;
	int16_t servedPriority;
	bool firstEvent = true;
	bool discardingLowPriorityEvents = false;

	if (eventQueue_.size() > 0)
		//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ProcessEventQueue", "Processing %d events", eventQueue_.size());

		while (GetEventFromQueue(eventName, priority) == true) {

			//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ProcessEventQueue", "event \"%s\" prio %d", eventName.c_str(), priority);

			if (firstEvent) {
				servedPriority = priority;
				firstEvent = false;
			}

			if (discardingLowPriorityEvents == false) {
				if (servedPriority == priority) {
					ExecuteEvent(eventName);
				} else {
					discardingLowPriorityEvents = true;
					//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ProcessEventQueue", "All maximum priority event served. Discarding lower priority events");
					//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ClearEventQueue", "Discarding event \"%s\" (priority %d)", eventName.c_str(), priority);
				}
			}
			PropagateEvent(eventName);
		}

	return true;
}

int32_t FSM::ClearEventQueue()
{
	while (eventQueue_.empty() == false) {
		BaseEventPriorityKey eventPriorityKey = eventQueue_.top();
		//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ClearEventQueue", "Discarding event \"%s\"(priority %d)", eventPriorityKey.eventName.c_str(), eventPriorityKey.priority);
		eventQueue_.pop();
	}
	return true;
}

int32_t FSM::GetEventFromQueue(std::string& eventName, int16_t& priority)
{
	if (eventQueue_.empty() == false) {
		BaseEventPriorityKey eventPriorityKey = eventQueue_.top();
		eventName = eventPriorityKey.eventName;
		priority = eventPriorityKey.priority;
		eventQueue_.pop();
		return true; // TODO: RV_OK
	} else {
		return false; // TODO: RV_ERROR_NO_NEW_VALUE
	}
}

int32_t FSM::SwitchState(void)
{
	int32_t ret;

	// If we have to switch, we have to call the onExitFunction of the state we are leaving
	if (nextStateInfo_ != runningStateInfo_) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "FSM::SwitchState", "%s->%s",runningStateInfo_.stateName.c_str(), nextStateInfo_.stateName.c_str());

		if (runningStateInfo_.stateClassPtr != NULL) {
			ret = (runningStateInfo_.stateClassPtr->OnExit());

			if (ret != true) { ///TODO
				//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SwitchState", "onExit function of state \"%s\" returned %d", runningStateInfo_.stateName.c_str(), ret);
			}
		}

		BaseTransitionsMapKey key;
		key.startingStateName = runningStateInfo_.stateName;
		key.landingStateName = nextStateInfo_.stateName;

		if (transitionTransitionFunctionsMap_.count(key) > 0) {
			std::string transitionFunctionName = transitionTransitionFunctionsMap_[key];

			//TODO in caso di fallimento effettuare cmq lo switch o abortire tutto?
			ret = ExecuteTransition(transitionFunctionName);
		}

		//TODO in caso di fallimento effettuare cmq lo switch o abortire tutto?
		//and the onEntryFunction of the new state
		if (nextStateInfo_.stateClassPtr == NULL) {
			//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::SwitchState", "Next state user class pointer is NULL! ");
			return false;
		}

		ret = (nextStateInfo_.stateClassPtr->OnEntry());

		if (ret != true) {
			//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SwitchState", "onEntry function of state \"%s\" returned %d", nextStateInfo_.stateName.c_str(), ret);
		}

		//TODO in caso di fallimento effettuare cmq lo switch o abortire tutto?
		previousStateInfo_ = runningStateInfo_;
		runningStateInfo_ = nextStateInfo_;
		SetHooks();
	}

	return true;
}

void FSM::FillStateCommandsEnabledMap(std::map<std::string, std::vector<std::string> > &stateCommandsEnabledMap)
{
	stateCommandsEnabledMap.clear();
	std::vector<std::string> enabledCommands;
	std::map<BaseCommandStateKey, bool>::iterator sc;
	for (sc = stateCommandsMap_.begin(); sc != stateCommandsMap_.end(); ++sc) {
		if (sc->second == true) {
			if (stateCommandsEnabledMap.count(sc->first.stateName) > 0) {
				enabledCommands = stateCommandsEnabledMap[sc->first.stateName];
			} else {
				enabledCommands.clear();
			}
			enabledCommands.push_back(sc->first.commandName);
			stateCommandsEnabledMap[sc->first.stateName] = enabledCommands;
		}
	}
}

std::string FSM::GetPreviousStateName(void)
{
	return previousStateInfo_.stateName;

}

std::string FSM::GetCurrentStateName(void)
{
	return runningStateInfo_.stateName;

}

std::string FSM::GetNextStateName(void)
{
	return nextStateInfo_.stateName;

}

uint32_t FSM::GetCurrentStateCodeNumber(void)
{
	return runningStateInfo_.stateCodeNumber;
}

void FSM::SetHooks(void)
{
	stateToExecute_ = runningStateInfo_.stateClassPtr;
}

}

