#pragma once

enum class TASK_TYPE
{
	CREATE_OBJECT,		// Param1 : Layer Number, Param2 : Object Adress
	DELETE_OBJECT,		// Param1 : Object Adress
	LEVEL_CHANGE,		// Param1 : LEVEL_TYPE
	ADD_CHILD,			// Param1 : Parent Object, Param2 : Child Object
	DISCONNECT_PARENT,  // Param1 : Parent Object, Param2 : Child Object
};

struct FTask
{
	TASK_TYPE Type;
	UINT_PTR  Param_1;
	UINT_PTR  Param_2;
};

class CTaskMgr
	: public CSingleton<CTaskMgr>
{
	SINGLETON(CTaskMgr)

private:
	vector<FTask>	m_vecTask;

public:
	void tick();

	void AddTask(const FTask& _Task) { m_vecTask.push_back(_Task); }

};

