/*
 * basetransition.cc
 *
 *  Created on: Jul 15, 2016
 *      Author: wonder
 */

#include "basetransition.h"
#include "fsm.h"

namespace fsm
{

int32_t BaseTransition::SetFSM(FSM* fsm) {
	if (fsm != nullptr) {
		//if (fsm_ != nullptr) {
		//	ortos::DebugConsole::Write(//ortos::LogLevel::warning, "BaseTransition::SetFSM", "Overwriting existing fsm! (%p => %p)", fsm, fsm_);
		//}
		fsm_ = fsm;
		return true;
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "BaseTransition::SetFSM", "fsm argument is NULL");
	return false;
}

} // namespace fsm


