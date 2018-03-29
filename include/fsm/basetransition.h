/*
 * basetransition.h
 *
 *  Created on: May 11, 2016
 *      Author: wonder
 */

#ifndef FSM_BASETRANSITION_H
#define FSM_BASETRANSITION_H

#include <cstdint>

#include "fsm.h"

namespace fsm
{

class FSM;

class BaseTransition {
public:
	BaseTransition() = default;
	virtual ~BaseTransition() = default;
	BaseTransition(const BaseTransition &) = default;
	BaseTransition(BaseTransition &&) = default;
	BaseTransition &operator=(const BaseTransition &) = default;
	BaseTransition &operator=(BaseTransition &&) = default;

	virtual retval Execute() = 0;

	virtual retval SetFSM(FSM* fsm);

protected:
	FSM* fsm_ = { nullptr };
};

} // namespace fsm

#endif // FSM_BASETRANSITION_H
