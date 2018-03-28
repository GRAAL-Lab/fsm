/*
 * baseevent.h
 *
 *  Created on: Jul 13, 2016
 *      Author: wonder
 */

#ifndef SRC_ORTOS_FSM_BASEEVENT_H_
#define SRC_ORTOS_FSM_BASEEVENT_H_

#include <cstdint>

namespace fsm
{

class FSM;

class BaseEvent {
public:
	BaseEvent() = default;
	virtual ~BaseEvent() = default;
	virtual int32_t Execute() = 0;
	virtual int32_t Propagate() = 0;

	virtual int32_t SetFSM(FSM* fsm);

protected:
	FSM* fsm_ = { nullptr };
};

} // namespace fsm

#endif /* SRC_ORTOS_FSM_BASEEVENT_H_ */
