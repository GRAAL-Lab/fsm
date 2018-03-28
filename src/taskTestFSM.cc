/*
 * taskTestFSM.cc
 *
 *  Created on: May 12, 2016
 *      Author: wonder
 */


#include <chrono>
#include <thread>
#include <iostream>
#include <sstream>

#include "fsm.h"
#include "termcolor.h"

struct MyContext {
	int a;
	double b;

	void DebugPrint(std::string str) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::info, str.c_str(), "a=%d b=%lf", a, b);
		std::cout<<termcolor::cyan<<"MyContext::DebugPrint"<<" | "<<str.c_str()<<" a="<<a<<" b="<<b<<"\n"<<termcolor::reset;
	}
};

namespace MyDebug {
	enum log_level {
		info,
		verbose,
		warning,
		error
	};
	static void DebugConsole(log_level ll, std::string cl, std::string func, std::string str)
	{
		switch (ll) {
			case info:
			std::cout<<termcolor::cyan;
			break;
			case verbose:
			std::cout<<termcolor::green;
			break;
			case warning:
			std::cout<<termcolor::yellow;
			break;
			case error:
			std::cout<<termcolor::red;
			break;
		}
		std::cout<<cl<<"::"<<func<<" | "<<str<<termcolor::reset;
	}
}; // MyDebug

class MyFirstState : public fsm::BaseState {
public:
	MyFirstState();
	~MyFirstState() override;
	int32_t OnEntry() override;
	int32_t Begin() override;
	int32_t Execute() override;
	int32_t End() override;
	int32_t OnExit() override;

	virtual void SetContext(MyContext* context);
protected:
	std::string stateName_ = { "MyFirstState" };
	MyContext* context_ = { nullptr };
};

MyFirstState::MyFirstState() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "MyFirstState", "\n");
}

MyFirstState::~MyFirstState() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "~MyFirstState", "\n");
}

int32_t MyFirstState::OnEntry() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "OnEntry", "\n");

	return true;
}

int32_t MyFirstState::Begin() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "Begin", "\n");

	return true;
}

int32_t MyFirstState::Execute() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "Execute", ss.str());

	context_->a += 1;
	context_->DebugPrint(stateName_);

	if (fsm_->GetCurrentStateName() == "S1" ) {
		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "MyFirstState::Execute", "Before SetNextSTate S2");
		fsm_->SetNextState("S2");
	} else {
		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "MyFirstState::Execute", "Before SetNextSTate S3");
		fsm_->SetNextState("S3");
	}

	return true;
}

int32_t MyFirstState::End() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "End", ss.str());

	return true;
}

int32_t MyFirstState::OnExit() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "OnExit", ss.str());

	return true;
}

void MyFirstState::SetContext(MyContext* context) {
	context_ = context;
}

class MySecondState : public MyFirstState {
public:
	MySecondState();
	~MySecondState() override;
};

MySecondState::MySecondState() {
	stateName_ = "MySecondState";
	MyDebug::DebugConsole(MyDebug::info, "MySecondState", "MySecondState", "\n");
}

MySecondState::~MySecondState() {
	MyDebug::DebugConsole(MyDebug::info, "MySecondState", "~MySecondState", "\n");
}

class MyThirdState : public fsm::BaseState {
public:
	MyThirdState();
	~MyThirdState() override;
	int32_t OnEntry() override;
	int32_t Begin() override;
	int32_t Execute() override;
	int32_t End() override;
	int32_t OnExit() override;

	virtual void SetContext(MyContext* context);
protected:
	std::string stateName_ = { "MyThirdState" };
	MyContext* context_ = { nullptr };
};

MyThirdState::MyThirdState() {
	//stateName_ = "MyThirdState";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "MyThirdState", "\n");
}

MyThirdState::~MyThirdState() {
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "~MyThirdState", "\n");
}

int32_t MyThirdState::OnEntry() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "OnEntry", ss.str());

	return true;
}

int32_t MyThirdState::Begin() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "Begin", ss.str());

	return true;
}

int32_t MyThirdState::Execute() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "Execute", ss.str());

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

int32_t MyThirdState::End() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "End", ss.str());

	return true;
}

int32_t MyThirdState::OnExit() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "OnExit", ss.str());

	return true;
}

void MyThirdState::SetContext(MyContext* context) {
	context_ = context;
}

class MyFirstCommand : public fsm::BaseCommand {
public:
	MyFirstCommand();
	~MyFirstCommand() override;

	int32_t Execute() override;

	virtual void SetContext(MyContext* context);

protected:
	std::string commandName_ = { "MyFirstCommand" };
	MyContext* context_ = { nullptr };
};

MyFirstCommand::MyFirstCommand() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstCommand", "MyFirstCommand", "\n");
}

MyFirstCommand::~MyFirstCommand() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstCommand", "~MyFirstCommand", "\n");
}

int32_t MyFirstCommand::Execute() {
	std::stringstream ss;
	ss<<commandName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstCommand", "Execute", ss.str());

	context_->a = 0;
	context_->DebugPrint(commandName_);

	return true;
}

void MyFirstCommand::SetContext(MyContext* context) {
	context_ = context;
}

class MyFirstTransition : public fsm::BaseTransition {
public:
	MyFirstTransition();
	~MyFirstTransition() override;

	int32_t Execute() override;

	virtual void SetContext(MyContext* context);

protected:
	std::string transitionName_ = { "MyFirstTransition" };
	MyContext* context_ = { nullptr };
};

MyFirstTransition::MyFirstTransition() {
	std::stringstream ss;
	ss<<transitionName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstTransition", "MyFirstTransition", ss.str());
}

MyFirstTransition::~MyFirstTransition() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstTransition", "~MyFirstTransition", "\n");
}

int32_t MyFirstTransition::Execute() {
	std::stringstream ss;
	ss<<transitionName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstTransition", "Execute", ss.str());

	context_->a = 0;
	context_->DebugPrint(transitionName_);
	return true;
}

void MyFirstTransition::SetContext(MyContext* context) {
	context_ = context;
}

class MyFirstEvent : public fsm::BaseEvent {
public:
	MyFirstEvent();
	~MyFirstEvent() override;

	int32_t Execute() override;
	int32_t Propagate() override;

	virtual void SetContext(MyContext* context);

protected:
	std::string eventName_ = { "MyFirstEvent" };
	MyContext* context_ = { nullptr };
};

MyFirstEvent::MyFirstEvent() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstEvent", "MyFirstEvent", ss.str());
}

MyFirstEvent::~MyFirstEvent() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstEvent", "~MyFirstEvent", "\n");
}

int32_t MyFirstEvent::Execute() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstEvent", "Execute", ss.str());

	fsm_->SetNextState("S1");

	context_->DebugPrint(eventName_);

	return true;
}

int32_t MyFirstEvent::Propagate() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstEvent", "Propagate", ss.str());

	return true;
}

void MyFirstEvent::SetContext(MyContext* context) {
	context_ = context;
}

class MySecondEvent : public fsm::BaseEvent {
public:
	MySecondEvent();
	~MySecondEvent() override;

	int32_t Execute() override;
	int32_t Propagate() override;

	virtual void SetContext(MyContext* context);

protected:
	std::string eventName_ = { "MySecondEvent" };
	MyContext* context_ = { nullptr };
};

MySecondEvent::MySecondEvent() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MySecondEvent", "MySecondEvent", ss.str());
}

MySecondEvent::~MySecondEvent() {
	MyDebug::DebugConsole(MyDebug::info, "MySecondEvent", "~MySecondEvent", "\n");
}

int32_t MySecondEvent::Execute() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MySecondEvent", "Execute", ss.str());

	context_->a = 0;
	context_->DebugPrint(eventName_);
	return true;
}

int32_t MySecondEvent::Propagate() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MySecondEvent", "Propagate", ss.str());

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

	MyFirstState s1;
	MySecondState s2;
	MyThirdState s3;

	MyFirstCommand cmd1;

	MyFirstTransition tr1;

	MyFirstEvent e1;
	MyFirstEvent e2;
	MyFirstEvent e3;
	MySecondEvent e4;

	fsm::FSM fsm;
	MyContext context;

	s1.SetFSM(&fsm);
	s2.SetFSM(&fsm);
	s3.SetFSM(&fsm);

	e1.SetFSM(&fsm);
	e2.SetFSM(&fsm);
	e3.SetFSM(&fsm);
	e4.SetFSM(&fsm);

	tr1.SetFSM(&fsm);

	cmd1.SetFSM(&fsm);

	s1.SetContext(&context);
	s2.SetContext(&context);
	s3.SetContext(&context);

	e1.SetContext(&context);
	e2.SetContext(&context);
	e3.SetContext(&context);
	e4.SetContext(&context);

	tr1.SetContext(&context);

	cmd1.SetContext(&context);

	fsm.AddState("S1", &s1);
	fsm.AddState("S2", &s2);
	fsm.AddState("S3", &s3);

	fsm.AddCommand("CMD1", &cmd1);

	fsm.AddTransitionFunction("T1", &tr1);

	fsm.AddEvent("E1", &e1);
	fsm.AddEvent("E2", &e2);
	fsm.AddEvent("E3", &e3);
	fsm.AddEvent("E4", &e4);

	fsm.EnableTransition("S1", "S2", true);
	fsm.EnableTransition("S2", "S3", true);
	fsm.EnableTransition("S3", "S1", true);

	fsm.EnableTransition("S1", "S3", false);
	fsm.EnableTransition("S2", "S1", false);
	fsm.EnableTransition("S3", "S2", false);

	fsm.EnableCommandInState("S3", "CMD1", true);

	fsm.SetTransitionFunction("S3", "S1", "T1");

	fsm.SetInitState("S1");

	//ortos::xcom::XCOMInterface* xcom = //ortos::xcom::XCOMInterface::GetInstance();

	int loop = 1;

	while (/*task->Continue() && */ loop < 8) {
		//xcom->Synchronize();

		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "loop %d (%d)", loop, loop%4);

		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "Before execute command");

		fsm.ExecuteCommand("CMD1");

		//ortos::DebugConsole::Write(//ortos::LogLevel::notice, "task", "Before execute state");

		fsm.ExecuteState();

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

