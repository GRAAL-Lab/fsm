/*
 * basestate.h
 *
 *  Created on: May 11, 2016
 *      Author: wonder
 */

#ifndef FSM_BASESTATE_H
#define FSM_BASESTATE_H

#include <cstdint>

#include "fsm.h"

namespace fsm
{

class FSM;

class BaseState {
public:
	               BaseState  ( )     = default;
	virtual        ~BaseState ( )     = default;
	BaseState(const BaseState &) = default;
	BaseState(BaseState &&) = default;
	BaseState &operator=(const BaseState &) = default;
	BaseState &operator=(BaseState &&) = default;

	virtual retval OnEntry    ( )     { return ok;};
	virtual retval Begin      ( )     { return ok;};
	virtual retval Execute    ( )     = 0;
	virtual retval End        ( )     { return ok;};
	virtual retval OnExit     ( )     { return ok;};

	virtual retval SetFSM     ( FSM* fsm );

protected:
	FSM* fsm_ = { nullptr };
};

} // namespace fsm

#endif // FSM_BASESTATE_H
