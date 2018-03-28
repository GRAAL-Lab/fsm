/*
 * basestate.cc
 *
 *  Created on: Jul 15, 2016
 *      Author: wonder
 */

#include "basestate.h"
#include "fsm.h"

namespace fsm
{

int32_t BaseState::SetFSM(FSM* fsm) {
	if (fsm != nullptr) {
		//if (fsm_ != NULL) {
		//	ortos::DebugConsole::Write(//ortos::LogLevel::warning, "BaseState::SetFSM", "Overwriting existing fsm! (%p => %p)", fsm, fsm_);
		//}
		fsm_ = fsm;
		
		return true;
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "BaseState::SetFSM", "fsm argument is NULL");
	return false;
}

} // namespace fsm


