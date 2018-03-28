/*
 * taskTestFSM.cc
 *
 *  Created on: May 12, 2016
 *      Author: wonder
 */


#include <chrono>
#include <thread>
#include <iostream>

#include "fsm.h"

struct MyContext {
	int a;
	double b;

	void DebugPrint(std::string str) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::info, str.c_str(), "a=%d b=%lf", a, b);
	}
};

class MyFirstState : public fsm::BaseState {
public:
	MyFirstState(void);
	virtual ~MyFirstState(void);
	virtual int32_t OnEntry(void);
	virtual int32_t Begin(void);
	virtual int32_t Execute(void);
	virtual int32_t End(void);
	virtual int32_t OnExit(void);

	virtual void SetContext(MyContext* context);
protected:
	std::string stateName_;
	MyContext* context_;
};

MyFirstState::MyFirstState() : context_(NULL) {
	stateName_ = "MyFirstState";
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::MyFirstState");
}

MyFirstState::~MyFirstState() {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::~MyFirstState");
}

int32_t MyFirstState::OnEntry(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::OnEntry");

	return true;
}

int32_t MyFirstState::Begin(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::Begin");

	return true;
}

int32_t MyFirstState::Execute(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::Execute");
	std::cout<<"S1-1\n";
	context_->a += 1;
	context_->DebugPrint(stateName_);
	std::cout<<"S1-2\n";

	if (fsm_ == nullptr) {
		std::cout<<"S1-2-1\n";
	}
	if (fsm_->GetCurrentStateName() == "S1" ) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "MyFirstState::Execute", "Before SetNextSTate S2");
		std::cout<<"S1-3\n";
		fsm_->SetNextState("S2");
	} else {
		std::cout<<"S1-4\n";
		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "MyFirstState::Execute", "Before SetNextSTate S3");
		fsm_->SetNextState("S3");
	}

	return true;
}

int32_t MyFirstState::End(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::End");

	return true;
}

int32_t MyFirstState::OnExit(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::OnExit");

	return true;
}

void MyFirstState::SetContext(MyContext* context) {
	context_ = context;
}

class MySecondState : public MyFirstState {
public:
	MySecondState(void);
	virtual ~MySecondState(void);
};

MySecondState::MySecondState(void) {
	stateName_ = "MySecondState";
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::MySecondState");
}

MySecondState::~MySecondState(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::~MySecondState");
}

class MyThirdState : public fsm::BaseState {
public:
	MyThirdState(void);
	virtual ~MyThirdState(void);
	virtual int32_t OnEntry(void);
	virtual int32_t Begin(void);
	virtual int32_t Execute(void);
	virtual int32_t End(void);
	virtual int32_t OnExit(void);

	virtual void SetContext(MyContext* context);
protected:
	std::string stateName_;
	MyContext* context_;
};

MyThirdState::MyThirdState(void) : context_(NULL) {
	stateName_ = "MyThirdState";
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::MyThirdState");
}

MyThirdState::~MyThirdState(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::~MyThirdState");
}

int32_t MyThirdState::OnEntry(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::OnEntry");

	return true;
}

int32_t MyThirdState::Begin(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::Begin");

	return true;
}

int32_t MyThirdState::Execute(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::Execute");
	context_->b = context_->a / 2.0;
	context_->DebugPrint(stateName_);

	//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "MyThirdState::Execute", "Before SetNextSTate S1");
	fsm_->EmitEvent("E1", 1);
	fsm_->EmitEvent("E2", 2);
	fsm_->EmitEvent("E3", 3);
	fsm_->EmitEvent("E4", 3);
	fsm_->EmitEvent("E5", 4);

	return true;
}

int32_t MyThirdState::End(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::End");

	return true;
}

int32_t MyThirdState::OnExit(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, stateName_.c_str(), "::OnExit");

	return true;
}

void MyThirdState::SetContext(MyContext* context) {
	context_ = context;
}

class MyFirstCommand : public fsm::BaseCommand {
public:
	MyFirstCommand(void);
	virtual ~MyFirstCommand(void);

	virtual int32_t Execute(void);

	virtual void SetContext(MyContext* context);

protected:
	std::string commandName_;
	MyContext* context_;
};

MyFirstCommand::MyFirstCommand(void) : context_(NULL) {
	commandName_ = "MyFirstCommand";
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, commandName_.c_str(), "::MyFirstCommand");
}

MyFirstCommand::~MyFirstCommand(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, commandName_.c_str(), "::~MyFirstCommand");
}

int32_t MyFirstCommand::Execute(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, commandName_.c_str(), "::Execute");
	context_->a = 0;
	context_->DebugPrint(commandName_);
	return true;
}

void MyFirstCommand::SetContext(MyContext* context) {
	context_ = context;
}

class MyFirstTransition : public fsm::BaseTransition {
public:
	MyFirstTransition(void);
	virtual ~MyFirstTransition(void);

	virtual int32_t Execute(void);

	virtual void SetContext(MyContext* context);

protected:
	std::string transitionName_;
	MyContext* context_;
};

MyFirstTransition::MyFirstTransition(void) : context_(NULL) {
	transitionName_ = "MyFirstTransition";
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, transitionName_.c_str(), "::MyFirstTransition");
}

MyFirstTransition::~MyFirstTransition(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, transitionName_.c_str(), "::~MyFirstTransition");
}

int32_t MyFirstTransition::Execute(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, transitionName_.c_str(), "::Execute");
	context_->a = 0;
	context_->DebugPrint(transitionName_);
	return true;
}

void MyFirstTransition::SetContext(MyContext* context) {
	context_ = context;
}

class MyFirstEvent : public fsm::BaseEvent {
public:
	MyFirstEvent(void);
	virtual ~MyFirstEvent(void);

	virtual int32_t Execute(void);
	virtual int32_t Propagate(void);

	virtual void SetContext(MyContext* context);

protected:
	std::string eventName_;
	MyContext* context_;
};

MyFirstEvent::MyFirstEvent(void) : context_(NULL) {
	eventName_ = "MyFirstEvent";
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, eventName_.c_str(), "::MyFirstEvent");
}

MyFirstEvent::~MyFirstEvent(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, eventName_.c_str(), "::~MyFirstEvent");
}

int32_t MyFirstEvent::Execute(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, eventName_.c_str(), "::Execute");

	fsm_->SetNextState("S1");

	context_->DebugPrint(eventName_);
	return true;
}

int32_t MyFirstEvent::Propagate(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, eventName_.c_str(), "::Propagate");

	return true;
}

void MyFirstEvent::SetContext(MyContext* context) {
	context_ = context;
}

class MySecondEvent : public fsm::BaseEvent {
public:
	MySecondEvent(void);
	virtual ~MySecondEvent(void);

	virtual int32_t Execute(void);
	virtual int32_t Propagate(void);

	virtual void SetContext(MyContext* context);

protected:
	std::string eventName_;
	MyContext* context_;
};

MySecondEvent::MySecondEvent(void) : context_(NULL) {
	eventName_ = "MySecondEvent";
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, eventName_.c_str(), "::MySecondEvent");
}

MySecondEvent::~MySecondEvent(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, eventName_.c_str(), "::~MySecondEvent");
}

int32_t MySecondEvent::Execute(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, eventName_.c_str(), "::Execute");
	context_->a = 0;
	context_->DebugPrint(eventName_);
	return true;
}

int32_t MySecondEvent::Propagate(void) {
	//ortos::DebugConsole::Write(//ortos::LogLevel::verbose, eventName_.c_str(), "::Propagate");

	return true;
}

void MySecondEvent::SetContext(MyContext* context) {
	context_ = context;
}

static const int32_t TIME_TO_WAIT = 1000L;

int main (int argc, char *argv[]) {
	int ret;
	//ortos::Task* task = //ortos::Task::GetInstance();
	//task->SetType(//ortos::TaskType::user);
	//task->SetSampleTime(//ortos::constants::oneMillisecond * 500);
	//ret = task->CreateSync("FSMTester");
	//if (ret != true) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::error, "task", "Error creating the task!");
		//task->Exit();
	//}

	std::cout<<"1\n";

	MyFirstState s1;
	MySecondState s2;
	MyThirdState s3;
	std::cout<<"2\n";

	MyFirstCommand cmd1;
	std::cout<<"3\n";

	MyFirstTransition tr1;

	MyFirstEvent e1;
	MyFirstEvent e2;
	MyFirstEvent e3;
	MySecondEvent e4;
	std::cout<<"4\n";

	fsm::FSM fsm;
	MyContext context;
	std::cout<<"5\n";

	s1.SetFSM(&fsm);
	s2.SetFSM(&fsm);
	s3.SetFSM(&fsm);
	std::cout<<"6\n";

	e1.SetFSM(&fsm);
	e2.SetFSM(&fsm);
	e3.SetFSM(&fsm);
	e4.SetFSM(&fsm);
	std::cout<<"7\n";

	tr1.SetFSM(&fsm);
	std::cout<<"8\n";

	cmd1.SetFSM(&fsm);
	std::cout<<"9\n";

	s1.SetContext(&context);
	s2.SetContext(&context);
	s3.SetContext(&context);
	std::cout<<"10\n";

	e1.SetContext(&context);
	e2.SetContext(&context);
	e3.SetContext(&context);
	e4.SetContext(&context);
	std::cout<<"11\n";

	tr1.SetContext(&context);
	std::cout<<"12\n";

	cmd1.SetContext(&context);
	std::cout<<"13\n";

	fsm.AddState("S1", &s1);
	fsm.AddState("S2", &s2);
	fsm.AddState("S3", &s3);
	std::cout<<"14\n";

	fsm.AddCommand("CMD1", &cmd1);
	std::cout<<"15\n";

	fsm.AddTransitionFunction("T1", &tr1);
	std::cout<<"16\n";

	fsm.AddEvent("E1", &e1);
	fsm.AddEvent("E2", &e2);
	fsm.AddEvent("E3", &e3);
	fsm.AddEvent("E4", &e4);
	std::cout<<"17\n";

	fsm.EnableTransition("S1", "S2", true);
	fsm.EnableTransition("S2", "S3", true);
	fsm.EnableTransition("S3", "S1", true);
	std::cout<<"18\n";

	fsm.EnableTransition("S1", "S3", false);
	fsm.EnableTransition("S2", "S1", false);
	fsm.EnableTransition("S3", "S2", false);
	std::cout<<"19\n";

	fsm.EnableCommandInState("S3", "CMD1", true);
	std::cout<<"20\n";

	fsm.SetTransitionFunction("S3", "S1", "T1");
	std::cout<<"21\n";

	fsm.SetInitState("S1");
	std::cout<<"22\n";

	//ortos::xcom::XCOMInterface* xcom = //ortos::xcom::XCOMInterface::GetInstance();

	int loop = 1;

	while (/*task->Continue() && */ loop < 8) {
		//xcom->Synchronize();

		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "loop %d (%d)", loop, loop%4);

		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "Before execute command");
	std::cout<<"23\n";

		fsm.ExecuteCommand("CMD1");
	std::cout<<"24\n";

		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "Before execute state");

		fsm.ExecuteState();
	std::cout<<"25\n";

		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "Before Process Event Queue");

		fsm.ProcessEventQueue();

		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "Before switch state");

		fsm.SwitchState();

		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "Before wait period");

		++loop;

		std::this_thread::sleep_for(std::chrono::milliseconds(TIME_TO_WAIT));
		//task->WaitPeriod();
	}
	//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "end");
	//xcom->Release();
	//xcom->ReleaseInstance();

	//task->Exit();
}

