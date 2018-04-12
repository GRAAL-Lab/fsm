/*
 * taskTestFSM.cc
 *
 *  Created on: May 12, 2016
 *      Author: wonder
 */


#include <chrono>
#include <iostream>
#include <sstream>
#include <thread>

#include "fsm.h"
#include "termcolor.h"

struct MyContext {
	int a    { };
	double b { };

	void DebugPrint(const std::string &str) {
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
	static void DebugConsole(const log_level &ll, const std::string &cl, const std::string &func, const std::string &str)
	{
		/*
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
		//std::cout<<cl<<"::"<<
		//	func<<" | "<<
		//	str<<
		//	termcolor::reset;
		std::cout<<termcolor::reset;
		*/
	}
}; // namespace MyDebug

class MyFirstState : public fsm::BaseState {
public:
	MyFirstState();
	~MyFirstState() override;
	MyFirstState(const MyFirstState &) = default;
	MyFirstState(MyFirstState &&) = default;
	MyFirstState &operator=(const MyFirstState &) = default;
	MyFirstState &operator=(MyFirstState &&) = default;

	fsm::retval OnEntry() override;
	fsm::retval Begin() override;
	fsm::retval Execute() override;
	fsm::retval End() override;
	fsm::retval OnExit() override;

	virtual void SetContext(MyContext* context);
protected:
	std::string stateName_ = { "MyFirstState" };
	MyContext* context_ = { nullptr };
};

MyFirstState::MyFirstState() {
	//MyDebug::DebugConsole(
	//	MyDebug::info,
	//	std::string("MyFirstState"),
	//	std::string("MyFirstState"),
	//	std::string("\n")
	//	);
}

MyFirstState::~MyFirstState() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "~MyFirstState", "\n");
}

fsm::retval MyFirstState::OnEntry() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "OnEntry", "\n");

	return fsm::ok;
}

fsm::retval MyFirstState::Begin() {
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "Begin", "\n");

	return fsm::ok;
}

fsm::retval MyFirstState::Execute() {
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

	return fsm::ok;
}

fsm::retval MyFirstState::End() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "End", ss.str());

	return fsm::ok;
}

fsm::retval MyFirstState::OnExit() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstState", "OnExit", ss.str());

	return fsm::ok;
}

void MyFirstState::SetContext(MyContext* context) {
	context_ = context;
}

class MySecondState : public MyFirstState {
public:
	MySecondState();
	~MySecondState() override;
	MySecondState(const MySecondState &) = default;
	MySecondState(MySecondState &&) = default;
	MySecondState &operator=(const MySecondState &) = default;
	MySecondState &operator=(MySecondState &&) = default;
};

MySecondState::MySecondState() {
	stateName_ = "MySecondState";
	//MyDebug::DebugConsole(MyDebug::info, "MySecondState", "MySecondState", "\n");
}

MySecondState::~MySecondState() {
	MyDebug::DebugConsole(MyDebug::info, "MySecondState", "~MySecondState", "\n");
}

class MyThirdState : public fsm::BaseState {
public:
	MyThirdState();
	~MyThirdState() override;
	MyThirdState(const MyThirdState &) = default;
	MyThirdState(MyThirdState &&) = default;
	MyThirdState &operator=(const MyThirdState &) = default;
	MyThirdState &operator=(MyThirdState &&) = default;

	fsm::retval OnEntry() override;
	fsm::retval Begin() override;
	fsm::retval Execute() override;
	fsm::retval End() override;
	fsm::retval OnExit() override;

	virtual void SetContext(MyContext* context);
protected:
	std::string stateName_ = { "MyThirdState" };
	MyContext* context_ = { nullptr };
};

MyThirdState::MyThirdState() {
	//stateName_ = "MyThirdState";
	//MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "MyThirdState", "\n");
}

MyThirdState::~MyThirdState() {
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "~MyThirdState", "\n");
}

fsm::retval MyThirdState::OnEntry() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "OnEntry", ss.str());

	return fsm::ok;
}

fsm::retval MyThirdState::Begin() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "Begin", ss.str());

	return fsm::ok;
}

fsm::retval MyThirdState::Execute() {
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

	return fsm::ok;
}

fsm::retval MyThirdState::End() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "End", ss.str());

	return fsm::ok;
}

fsm::retval MyThirdState::OnExit() {
	std::stringstream ss;
	ss<<stateName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyThirdState", "OnExit", ss.str());

	return fsm::ok;
}

void MyThirdState::SetContext(MyContext* context) {
	context_ = context;
}

class MyFirstCommand : public fsm::BaseCommand {
public:
	MyFirstCommand();
	~MyFirstCommand() override;
	MyFirstCommand(const MyFirstCommand &) = default;
	MyFirstCommand(MyFirstCommand &&) = default;
	MyFirstCommand &operator=(const MyFirstCommand &) = default;
	MyFirstCommand &operator=(MyFirstCommand &&) = default;

	fsm::retval Execute() override;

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

fsm::retval MyFirstCommand::Execute() {
	std::stringstream ss;
	ss<<commandName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstCommand", "Execute", ss.str());

	context_->a = 0;
	context_->DebugPrint(commandName_);

	return fsm::ok;
}

void MyFirstCommand::SetContext(MyContext* context) {
	context_ = context;
}

class MyFirstTransition : public fsm::BaseTransition {
public:
	MyFirstTransition();
	~MyFirstTransition() override;
	MyFirstTransition(const MyFirstTransition &) = default;
	MyFirstTransition(MyFirstTransition &&) = default;
	MyFirstTransition &operator=(const MyFirstTransition &) = default;
	MyFirstTransition &operator=(MyFirstTransition &&) = default;

	fsm::retval Execute() override;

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

fsm::retval MyFirstTransition::Execute() {
	std::stringstream ss;
	ss<<transitionName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstTransition", "Execute", ss.str());

	context_->a = 0;
	context_->DebugPrint(transitionName_);

	return fsm::ok;
}

void MyFirstTransition::SetContext(MyContext* context) {
	context_ = context;
}

class MyFirstEvent : public fsm::BaseEvent {
public:
	MyFirstEvent();
	~MyFirstEvent() override;
	MyFirstEvent(const MyFirstEvent &) = default;
	MyFirstEvent(MyFirstEvent &&) = default;
	MyFirstEvent &operator=(const MyFirstEvent &) = default;
	MyFirstEvent &operator=(MyFirstEvent &&) = default;

	fsm::retval Execute() override;
	fsm::retval Propagate() override;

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

fsm::retval MyFirstEvent::Execute() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstEvent", "Execute", ss.str());

	fsm_->SetNextState("S1");

	context_->DebugPrint(eventName_);

	return fsm::ok;
}

fsm::retval MyFirstEvent::Propagate() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MyFirstEvent", "Propagate", ss.str());

	return fsm::ok;
}

void MyFirstEvent::SetContext(MyContext* context) {
	context_ = context;
}

class MySecondEvent : public fsm::BaseEvent {
public:
	MySecondEvent();
	~MySecondEvent() override;
	MySecondEvent(const MySecondEvent &) = default;
	MySecondEvent(MySecondEvent &&) = default;
	MySecondEvent &operator=(const MySecondEvent &) = default;
	MySecondEvent &operator=(MySecondEvent &&) = default;

	fsm::retval Execute() override;
	fsm::retval Propagate() override;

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

fsm::retval MySecondEvent::Execute() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MySecondEvent", "Execute", ss.str());

	context_->a = 0;
	context_->DebugPrint(eventName_);

	return fsm::ok;
}

fsm::retval MySecondEvent::Propagate() {
	std::stringstream ss;
	ss<<eventName_<<"\n";
	MyDebug::DebugConsole(MyDebug::info, "MySecondEvent", "Propagate", ss.str());

	return fsm::ok;
}

void MySecondEvent::SetContext(MyContext* context) {
	context_ = context;
}

static const int32_t TIME_TO_WAIT = 1000L;
static const int32_t LOOPS = 8L;

int main (/* int argc, char *argv[] */) {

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

	int loop = 1;

	while (loop < LOOPS) {

		fsm.ExecuteCommand("CMD1");

		fsm.ExecuteState();

		fsm.ProcessEventQueue();

		fsm.SwitchState();

		++loop;

		std::this_thread::sleep_for(std::chrono::milliseconds(TIME_TO_WAIT));
	}
}
