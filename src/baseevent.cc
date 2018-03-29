/*
 * baseevent.cc
 *
 *  Created on: Jul 15, 2016
 *      Author: wonder
 */

#include "fsm.h"
#include "baseevent.h"

namespace fsm
{

retval BaseEvent::SetFSM(FSM* fsm) {
	if (fsm != nullptr) {
		//if (fsm_ != nullptr) {
			//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "BaseEvent::SetFSM", "Overwriting existing fsm! (%p => %p)", fsm, fsm_);
		//}
		fsm_ = fsm;
		return ok;
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "BaseEvent::SetFSM", "fsm argument is NULL");
	return fail;
}

} // namespace fsm


