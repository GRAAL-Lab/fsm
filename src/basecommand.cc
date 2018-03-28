/*
 * basecommand.cc
 *
 *  Created on: Jul 15, 2016
 *      Author: wonder
 */

#include "basecommand.h"
#include "fsm.h"

namespace fsm
{

int32_t BaseCommand::SetFSM(FSM* fsm) {
	if (fsm != nullptr) {
		//if (fsm_ != nullptr) {
			//ortos::DebugConsole::Write(//ortos::LogLevel::warning, "BaseCommand::SetFSM", "Overwriting existing fsm! (%p => %p)", fsm, fsm_);
		//}
		fsm_ = fsm;
		return true;
	}

	//ortos::DebugConsole::Write(//ortos::LogLevel::error, "BaseCommand::SetFSM", "fsm argument is NULL");
	return false;
}

} // namespace fsm


