/*
 * fsm.cc
 *
 *  Created on: May 11, 2016
 *      Author: wonder
 */

#include "fsm.h"
#include "termcolor.h"

#include <iostream>

namespace fsm
{

retval FSM::AddState(const std::string &stateName, BaseState* stateClassPtr)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::AddState", "Adding state \"%s\" (state class pointer %p)", stateName.c_str(), (void*)stateClassPtr);
	//std::cout<<termcolor::green<<"FSM::AddState"<<" | "<<"Adding state "<<stateName.c_str()<<" (state class pointer "<<stateClassPtr<<")\n"<<termcolor::reset;

	if (stateClassPtr == nullptr) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddState", "State \"%s\" impossible to add: null state pointer)", stateName.c_str());
		return fail;
	}
	if (stateFunctionsMap_.count(stateName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddState", "The state \"%s\" already exists in the mapping", stateName.c_str());
		return fail;
	}
	if (metastateStateMap_.count(stateName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddState", "The metastate \"%s\" already exists in the mapping", stateName.c_str());
		return fail;
	}

	BaseStateInfo stateInfo;
	stateInfo.stateClassPtr = stateClassPtr;
	stateInfo.stateName = stateName;

	//stateFunctionsMap_[stateName] = stateInfo;
	stateFunctionsMap_.insert(std::pair<std::string, BaseStateInfo>(stateName, stateInfo));

	return ok;
}

retval FSM::SetStateCodeNumber(const std::string &stateName, uint32_t stateCodeNumber)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::SetStateCodeNumber", "Setting code number %u for state \"%s\"", stateCodeNumber, stateName.c_str());

	if (stateFunctionsMap_.count(stateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetStateCodeNumber", "State \"%s\" doesn't exists in the mapping", stateName.c_str());
		return fail;
	}
	if (stateFunctionsMap_[stateName].stateCodeNumber != 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetStateCodeNumber", "Changing code number for state \"%s\" from %u to %u", stateName.c_str(), stateFunctionsMap_[stateName].stateCodeNumber, stateCodeNumber);
	}

	stateFunctionsMap_[stateName].stateCodeNumber = stateCodeNumber;

	return ok;
}

retval FSM::SetInitState(const std::string &initStateName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::SetInitState", "Setting \"%s\" as init state", initStateName.c_str());

	if (stateFunctionsMap_.count(initStateName) > 0) {
		nextStateInfo_ = stateFunctionsMap_[initStateName];
		return SwitchState();
	}
	
	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::SetInitState", "Cannot set init state to \"%s\" because it's unknown", initStateName.c_str());

	return fail;
}

retval FSM::SetNextState(const std::string &landingStateName)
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
		return ok;
	}

	if (stateFunctionsMap_.count(convertedStateName) > 0) {
		BaseTransitionsMapKey key;
		key.startingStateName = runningStateInfo_.stateName;
		key.landingStateName = convertedStateName;

		if (transitionsMap_.count(key) > 0) {
			bool allowed = transitionsMap_[key];

			if (allowed) {
				if (nextStateInfo_ != runningStateInfo_ && nextStateInfo_.stateName != convertedStateName) {
					//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetNextState", "A transition from state \"%s\" to state \"%s\" already planned is going to be replaced by this new transition (from \"%s\" to \"%s\")", runningStateInfo_.stateName.c_str(), nextStateInfo_.stateName.c_str(), runningStateInfo_.stateName.c_str(), convertedStateName.c_str());
				}

				nextStateInfo_ = stateFunctionsMap_[convertedStateName];

				return ok;
			}
			//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetNextState", "Transition from state \"%s\" to state \"%s\" is forbidden", runningStateInfo_.stateName.c_str(), convertedStateName.c_str());

			return fail;
		}
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::SetNextState", "Cannot set next state to \"%s\" because the transition from state \"%s\" to state \"%s\" is unknown", convertedStateName.c_str(), runningStateInfo_.stateName.c_str(), convertedStateName.c_str());
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::SetNextState", "Cannot set next state to \"%s\" because it's unknown", convertedStateName.c_str());
	}

	return fail;
}

retval FSM::ExecuteState()
{
	if (stateToExecute_ == nullptr) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteState", "Current running state function hook is NULL! (that shouldn't be possible....maybe you forgot FSM::SetInitState call)");
		//std::cout<<termcolor::red<<"FSM::ExecuteState"<<" | "<<"Current running state function hook is NULL!\n"<<termcolor::reset;
		return fail;
	}

	stateToExecute_->Begin();
	stateToExecute_->Execute();
	stateToExecute_->End();

	return ok;
}

retval FSM::ExecuteCommand(const std::string &commandName)
{
	BaseCommandInfo commandInfo;

	if (commandFunctionsMap_.count(commandName) > 0) {
		commandInfo = commandFunctionsMap_[commandName];
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteCommand", "Command \"%s\" not found", commandName.c_str());
        std::cout<<termcolor::red<<"FSM::ExecuteCommand"<<" | "<<"Command "<<commandName.c_str()<<" not found\n"<<termcolor::reset;
		return fail;
	}

	BaseCommandStateKey key;
	key.stateName = runningStateInfo_.stateName;
	key.commandName = commandName;

	if (stateCommandsMap_.count(key) > 0) {
		bool allowed;
		// command exists and the mapping with the state as well
		allowed = stateCommandsMap_[key];
		if (allowed) {
			if (commandInfo.commandClassPtr == nullptr) {
				//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteCommand", "Command class hook is null! (that shouldn't be possible....)");
				return fail;
			}
			//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "FSM::ExecuteCommand", "Executing command \"%s\"", commandName.c_str());
			return (commandInfo.commandClassPtr->Execute());
		}

        std::cout<<termcolor::red<<"FSM::ExecuteCommand"<<" | "<<"Command "<<commandName.c_str()<<" cannot be used in state"<<runningStateInfo_.stateName.c_str()<<"\n"<<termcolor::reset;
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::ExecuteCommand", "Command \"%s\" cannot be used in state \"%s\"", commandName.c_str(), runningStateInfo_.stateName.c_str());

		return fail;
	}

    std::cout<<termcolor::red<<"FSM::ExecuteCommand"<<" | "<<"Command "<<commandName.c_str()<<" is not associated to state "<<runningStateInfo_.stateName.c_str()<<"\n"<<termcolor::reset;
	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteCommand", "Command \"%s\" is not associated to state \"%s\"", commandName.c_str(), runningStateInfo_.stateName.c_str());
	return fail;
}

retval FSM::ExecuteTransition(const std::string &transitionName)
{
	BaseTransitionInfo transitionInfo;

	if (transitionFunctionsMap_.count(transitionName) > 0) {
		transitionInfo = transitionFunctionsMap_[transitionName];
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::ExecuteTransition", "missing transition \"%s\" function class ptr (that shouldn't possible...) ", transitionName.c_str());
		return fail;
	}

	if (transitionInfo.transitionFunctionClassPtr == nullptr) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteTransition", "Transition class hook is null! (that shouldn't be possible....)");
		return fail;
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "FSM::ExecuteTransition", "Executing transition \"%s\"", transitionName.c_str());
	return (transitionInfo.transitionFunctionClassPtr->Execute());
}

bool FSM::CommandExists(const std::string &commandName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::CommandExists", "Checking command \"%s\"", commandName.c_str());
	bool ret = false;

	if (commandFunctionsMap_.count(commandName) > 0) {
		ret = true;
	}

	return ret;
}

bool FSM::CommandAllowed(const std::string &commandName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::CommandAllowed", "Checking command \"%s\"", commandName.c_str());

	BaseCommandStateKey key;
	key.stateName = runningStateInfo_.stateName;
	key.commandName = commandName;

	if (stateCommandsMap_.count(key) > 0) {
		//if (stateCommandsMap_[key]) {
		//	return true;
		//}
		return stateCommandsMap_[key];
	}

	return false;
}

retval FSM::AddCommand(const std::string &commandName, BaseCommand* commandClassPtr)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::AddCommand", "Adding command \"%s\" (function class pointer %p)", commandName.c_str(), (void*)commandClassPtr);

	if (commandFunctionsMap_.count(commandName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddCommand", "A command named \"%s\" already exists in the mapping", commandName.c_str());
        std::cout << "FSM::AddCommand | A command named \"" << commandName << "\" already exists in the mapping" << std::endl;
		return fail;
	}
	
	BaseCommandInfo commandInfo;
	commandInfo.commandClassPtr = commandClassPtr;
	commandInfo.commandName = commandName;
    commandFunctionsMap_[commandName] = commandInfo;

	return ok;
}

retval FSM::EnableCommandInState(const std::string &stateName, const std::string &commandName, bool allows)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::EnableCommandInState", "%s command \"%s\" in state \"%s\"", allows ? "Enabling" : "Disabling", commandName.c_str(), stateName.c_str());

	if (commandFunctionsMap_.count(commandName) == 0) {
        //ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::EnableCommandInState", "Command \"%s\" doesn't exists in the mapping", commandName.c_str());
        std::cout << "FSM::EnableCommandInState | Command \"" << commandName <<  "\" doesn't exists in the mapping" << std::endl;
        return fail;
	}
	if (stateFunctionsMap_.count(stateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::EnableCommandInState", "State \"%s\" doesn't exists in the mapping", stateName.c_str());
        std::cout << "FSM::EnableCommandInState | State " << stateName << " doesn't exists in the mapping" << std::endl;
		return fail;
	}

	BaseCommandStateKey key;
	key.stateName = stateName;
	key.commandName = commandName;
	stateCommandsMap_[key] = allows;

	return ok;
}

retval FSM::DisableAllCommandsInState(const std::string &stateName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::DisableAllCommandsInState", "Disabling all commands in state \"%s\"", stateName.c_str());

	if (stateFunctionsMap_.count(stateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::DisableAllCommandsInState", "State \"%s\" doesn't exists in the mapping", stateName.c_str());
		return fail;
	}

	BaseCommandStateKey key;
	key.stateName = stateName;

	std::map<std::string, BaseCommandInfo>::iterator command;
	for (command = commandFunctionsMap_.begin(); command != commandFunctionsMap_.end(); ++command) {
		key.commandName = command->first;
		stateCommandsMap_[key] = false;
	}

	return ok;
}

retval FSM::AddTransitionFunction(const std::string &transitionFunctionName, BaseTransition* transitionFunctionClassPtr)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::AddTransitionFunction", "Adding transition function \"%s\" (transition class pointer %p)", transitionFunctionName.c_str(), (void*)transitionFunctionClassPtr);

	if (transitionFunctionsMap_.count(transitionFunctionName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddTransitionFunction", "A transition named \"%s\" already exists in the mapping", transitionFunctionName.c_str());
		return fail;
	}

	BaseTransitionInfo transitionInfo;
	transitionInfo.transitionFunctionClassPtr = transitionFunctionClassPtr;
	transitionInfo.transitionFunctionName = transitionFunctionName;
	transitionFunctionsMap_[transitionFunctionName] = transitionInfo;

	return ok;
}

retval FSM::EnableTransition(const std::string &startingStateName, const std::string &landingStateName, bool allows)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::EnableTransition", "%s transition from \"%s\" to \"%s\"", allows ? "Enabling" : "Disabling", startingStateName.c_str(), landingStateName.c_str());

	if (stateFunctionsMap_.count(startingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::EnableTransition", "Starting state \"%s\" doesn't exists in the mapping", startingStateName.c_str());
		return fail;
	}
	if (stateFunctionsMap_.count(landingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::EnableTransition", "Landing state \"%s\" doesn't exists in the mapping", landingStateName.c_str());
		return fail;
	}

	BaseTransitionsMapKey key;
	key.startingStateName = startingStateName;
	key.landingStateName = landingStateName;
	transitionsMap_[key] = allows;

	return ok;
}

retval FSM::SetTransitionFunction(const std::string &startingStateName, const std::string &landingStateName, const std::string &transitionFunctionName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::SetTransitionFunction", "Setting transition \"%s\" from state \"%s\" to state \"%s\"", transitionFunctionName.c_str(), startingStateName.c_str(), landingStateName.c_str());

	if (stateFunctionsMap_.count(startingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetTransitionFunction", "Starting state \"%s\" doesn't exists in the mapping", startingStateName.c_str());
		return fail;
	}
	if (stateFunctionsMap_.count(landingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetTransitionFunction", "Landing state \"%s\" doesn't exists in the mapping", landingStateName.c_str());
		return fail;
	}
	if (transitionFunctionsMap_.count(transitionFunctionName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetTransitionFunction", "Transition function \"%s\" doesn't exists in the mapping", transitionFunctionName.c_str());
		return fail;
	}
	BaseTransitionsMapKey key;
	key.startingStateName = startingStateName;
	key.landingStateName = landingStateName;

	if (transitionsMap_.count(key) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SetTransitionFunction", "Cannot set \"%s\" as transition function because the transition from state \"%s\" to state \"%s\" is unknown", transitionFunctionName.c_str(), startingStateName.c_str(), landingStateName.c_str());
		return fail;
	}

	transitionTransitionFunctionsMap_[key] = transitionFunctionName;

	return ok;
}

retval FSM::DisableAllTransitionFromState(const std::string &startingStateName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::DisableAllTransitionFromState", "Disabling all transitions from state \"%s\"", startingStateName.c_str());

	if (stateFunctionsMap_.count(startingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::DisableAllTransitionFromState", "Starting state \"%s\" doesn't exists in the mapping", startingStateName.c_str());
		return fail;
	}

	BaseTransitionsMapKey key;
	key.startingStateName = startingStateName;

	std::map<std::string, BaseStateInfo>::iterator state;
	for (state = stateFunctionsMap_.begin(); state != stateFunctionsMap_.end(); ++state) {
		key.landingStateName = state->first;
		transitionsMap_[key] = false;
	}

	return ok;
}

retval FSM::DisableAllTransitionToState(const std::string &landingStateName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::DisableAllTransitionToState", "Disabling all transitions to state \"%s\"", landingStateName.c_str());

	if (stateFunctionsMap_.count(landingStateName) == 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::DisableAllTransitionToState", "Landing state \"%s\" doesn't exists in the mapping", landingStateName.c_str());
		return fail;
	}

	BaseTransitionsMapKey key;
	key.landingStateName = landingStateName;

	std::map<std::string, BaseStateInfo>::iterator state;
	for (state = stateFunctionsMap_.begin(); state != stateFunctionsMap_.end(); ++state) {
		key.startingStateName = state->first;
		transitionsMap_[key] = false;
	}

	return ok;
}

retval FSM::AddEvent(const std::string &eventName, BaseEvent* eventClassPtr)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::AddEvent", "Adding event \"%s\" (function class pointer %p)", eventName.c_str(), (void*)eventClassPtr);

	if (eventFunctionsMap_.count(eventName) > 0) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::AddEvent", "An event named \"%s\" already exists in the mapping", eventName.c_str());
		return fail;
	}

	BaseEventInfo eventInfo;
	eventInfo.eventClassPtr = eventClassPtr;
	eventInfo.eventName = eventName;
	eventFunctionsMap_[eventName] = eventInfo;

	return ok;
}

retval FSM::EmitEvent(const std::string &eventName, int16_t priority)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::EmitEvent", "Emitting event \"%s\"", eventName.c_str());

	BaseEventPriorityKey eventPriorityKey;

	if (eventFunctionsMap_.count(eventName) > 0) {
		eventPriorityKey.eventName = eventName;
		eventPriorityKey.priority = priority;
		eventQueue_.push(eventPriorityKey);
		return ok;
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::EmitEvent", "Event \"%s\" not found", eventName.c_str());
	return fail;
}

retval FSM::ExecuteEvent(const std::string &eventName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ExecuteEvent", "Executing event \"%s\" code", eventName.c_str());

	BaseEventInfo eventInfo;

	if (eventFunctionsMap_.count(eventName) > 0) {
		eventInfo = eventFunctionsMap_[eventName];

		return eventInfo.eventClassPtr->Execute();
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::ExecuteEvent", "Event \"%s\" not found", eventName.c_str());
	return fail;
}

retval FSM::PropagateEvent(const std::string &eventName)
{
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::PropagateEvent", "Executing event \"%s\" Propagate code", eventName.c_str());

	BaseEventInfo eventInfo;

	if (eventFunctionsMap_.count(eventName) > 0) {
		eventInfo = eventFunctionsMap_[eventName];

		return eventInfo.eventClassPtr->Propagate();
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::PropagateEvent", "Event \"%s\" not found", eventName.c_str());
	return fail;
}

retval FSM::ProcessEventQueue()
{
	std::string eventName;
	int16_t priority;
	int16_t servedPriority;
	bool firstEvent = true;
	bool discardingLowPriorityEvents = false;

	//if (eventQueue_.size() > 0) {
	if (!eventQueue_.empty()) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ProcessEventQueue", "Processing %d events", eventQueue_.size());
	}

	while (GetEventFromQueue(&eventName, &priority) == ok) {

		//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ProcessEventQueue", "event \"%s\" prio %d", eventName.c_str(), priority);

		if (firstEvent) {
			servedPriority = priority;
			firstEvent = false;
		}

		if (!discardingLowPriorityEvents) {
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

	return ok;
}

retval FSM::ClearEventQueue()
{
	while (!eventQueue_.empty()) {
		BaseEventPriorityKey eventPriorityKey = eventQueue_.top();
		//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, "FSM::ClearEventQueue", "Discarding event \"%s\"(priority %d)", eventPriorityKey.eventName.c_str(), eventPriorityKey.priority);
		eventQueue_.pop();
	}

	return ok;
}

retval FSM::GetEventFromQueue(std::string *eventName, int16_t *priority)
{
	if (!eventQueue_.empty()) {
		BaseEventPriorityKey eventPriorityKey = eventQueue_.top();
		*eventName = eventPriorityKey.eventName;
		*priority = eventPriorityKey.priority;
		eventQueue_.pop();
		return ok;
	}

	return no_new;
}

retval FSM::SwitchState()
{
	retval ret;

	// If we have to switch, we have to call the onExitFunction of the state we are leaving
	if (nextStateInfo_ != runningStateInfo_) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "FSM::SwitchState", "%s->%s",runningStateInfo_.stateName.c_str(), nextStateInfo_.stateName.c_str());

		if (runningStateInfo_.stateClassPtr != nullptr) {
			ret = (runningStateInfo_.stateClassPtr->OnExit());

			if (ret != ok) { ///TODO
				//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SwitchState", "onExit function of state \"%s\" returned %d", runningStateInfo_.stateName.c_str(), ret);
			}
		}

		BaseTransitionsMapKey key;
		key.startingStateName = runningStateInfo_.stateName;
		key.landingStateName = nextStateInfo_.stateName;

		if (transitionTransitionFunctionsMap_.count(key) > 0) {
			std::string transitionFunctionName = transitionTransitionFunctionsMap_[key];

			ret = ExecuteTransition(transitionFunctionName);

			if (ret != ok) {
				//TODO(wonder) in caso di fallimento effettuare cmq lo switch o abortire tutto?
			}
		}

		//TODO(wonder) in caso di fallimento effettuare cmq lo switch o abortire tutto?
		//and the onEntryFunction of the new state
		if (nextStateInfo_.stateClassPtr == nullptr) {
			//ortos::DebugConsole::Write(//ortos::LogLevel::error, "FSM::SwitchState", "Next state user class pointer is NULL! ");
			return fail;
		}

		ret = (nextStateInfo_.stateClassPtr->OnEntry());

		if (ret != ok) {
			//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "FSM::SwitchState", "onEntry function of state \"%s\" returned %d", nextStateInfo_.stateName.c_str(), ret);
		}

		//TODO(wonder) in caso di fallimento effettuare cmq lo switch o abortire tutto?
		previousStateInfo_ = runningStateInfo_;
		runningStateInfo_ = nextStateInfo_;
		SetHooks();
	}

	return ok;
}

void FSM::FillStateCommandsEnabledMap(std::map<std::string, std::vector<std::string> > *stateCommandsEnabledMap)
{
	stateCommandsEnabledMap->clear();
	std::vector<std::string> enabledCommands;
	std::map<BaseCommandStateKey, bool>::iterator sc;

	for (sc = stateCommandsMap_.begin(); sc != stateCommandsMap_.end(); ++sc) {
		if (sc->second) {
			if (stateCommandsEnabledMap->count(sc->first.stateName) > 0) {
				enabledCommands = (*stateCommandsEnabledMap)[sc->first.stateName];
			} else {
				enabledCommands.clear();
			}
			enabledCommands.push_back(sc->first.commandName);
			(*stateCommandsEnabledMap)[sc->first.stateName] = enabledCommands;
		}
	}
}

std::string FSM::GetPreviousStateName() const
{
	return previousStateInfo_.stateName;
}

std::string FSM::GetCurrentStateName() const
{
	return runningStateInfo_.stateName;
}

std::string FSM::GetNextStateName() const
{
	return nextStateInfo_.stateName;
}

uint32_t FSM::GetCurrentStateCodeNumber() const
{
	return runningStateInfo_.stateCodeNumber;
}

void FSM::SetHooks()
{
	stateToExecute_ = runningStateInfo_.stateClassPtr;
}

} // namespace fsm

