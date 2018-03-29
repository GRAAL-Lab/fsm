/*
 * basetransition.cc
 *
 *  Created on: Jul 15, 2016
 *      Author: wonder
 */

#include "fsm.h"
#include "basetransition.h"

namespace fsm
{

retval BaseTransition::SetFSM(FSM* fsm) {
	if (fsm != nullptr) {
		//if (fsm_ != nullptr) {
		//	ortos::DebugConsole::Write(//ortos::LogLevel::warning, "BaseTransition::SetFSM", "Overwriting existing fsm! (%p => %p)", fsm, fsm_);
		//}
		fsm_ = fsm;
		return ok;
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "BaseTransition::SetFSM", "fsm argument is NULL");
	return fail;
}

} // namespace fsm


