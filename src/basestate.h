/*
 * basestate.h
 *
 *  Created on: May 11, 2016
 *      Author: wonder
 */

#ifndef SRC_ORTOS_FSM_BASESTATE_H_
#define SRC_ORTOS_FSM_BASESTATE_H_

#include <cstdint>

namespace fsm
{

class FSM;

class BaseState {
public:
	                BaseState  ( void )     { };
	virtual         ~BaseState ( void )     { };
	virtual int32_t OnEntry    ( void )     { return true;};
	virtual int32_t Begin      ( void )     { return true;};
	virtual int32_t Execute    ( void )     = 0;
	virtual int32_t End        ( void )     { return true;};
	virtual int32_t OnExit     ( void )     { return true;};

	virtual int32_t SetFSM     ( FSM* fsm );

protected:
	FSM* fsm_ = { nullptr };
};

} // namespace fsm

#endif /* SRC_ORTOS_FSM_BASESTATE_H_ */
