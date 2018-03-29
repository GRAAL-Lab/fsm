/*
 * baseevent.h
 *
 *  Created on: Jul 13, 2016
 *      Author: wonder
 */

#ifndef FSM_BASEEVENT_H
#define FSM_BASEEVENT_H

#include <cstdint>

#include "fsm.h"

namespace fsm
{

class FSM;

class BaseEvent {
public:
	BaseEvent() = default;
	virtual ~BaseEvent() = default;
	BaseEvent(const BaseEvent &) = default;
	BaseEvent(BaseEvent &&) = default;
	BaseEvent &operator=(const BaseEvent &) = default;
	BaseEvent &operator=(BaseEvent &&) = default;

	virtual retval Execute() = 0;
	virtual retval Propagate() = 0;

	virtual retval SetFSM(FSM* fsm);

protected:
	FSM* fsm_ = { nullptr };
};

} // namespace fsm

#endif // FSM_BASEEVENT_H
