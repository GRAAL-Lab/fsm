/*
 * basecommand.h
 *
 *  Created on: May 11, 2016
 *      Author: wonder
 */

#ifndef SRC_ORTOS_FSM_BASECOMMAND_H_
#define SRC_ORTOS_FSM_BASECOMMAND_H_

#include <cstdint>

namespace fsm
{

class FSM;

class BaseCommand {
public:
	BaseCommand(void) : fsm_(nullptr) {};
	virtual ~BaseCommand(void) {};
	virtual int32_t Execute(void) = 0;

	virtual int32_t SetFSM(FSM* fsm);

protected:
	FSM* fsm_;
};

} // namespace fsm

#endif /* SRC_ORTOS_FSM_BASECOMMAND_H_ */
