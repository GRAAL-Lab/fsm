/*
 * basecommand.h
 *
 *  Created on: May 11, 2016
 *      Author: wonder
 */

#ifndef FSM_BASECOMMAND_H
#define FSM_BASECOMMAND_H

#include <cstdint>

#include "fsm.h"

namespace fsm
{

class FSM;

class BaseCommand {
public:
	BaseCommand() = default;
	virtual ~BaseCommand() = default;
	BaseCommand(const BaseCommand &) = default;
	BaseCommand(BaseCommand &&) = default;
	BaseCommand &operator=(const BaseCommand &) = default;
	BaseCommand &operator=(BaseCommand &&) = default;

	virtual retval Execute() = 0;

	virtual retval SetFSM(FSM* fsm);

protected:
	FSM* fsm_ = { nullptr };
};

} // namespace fsm

#endif // FSM_BASECOMMAND_H
