#pragma once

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

	bool			m_ObjectEvent; // Outliner에서 GO 업데이트를 위해 주시하고 있음.

public:
	bool IsObjectEvent() { return m_ObjectEvent; }

	void ClearEvent() { m_ObjectEvent = false; }

	void tick();

	void AddTask(const FTask& _Task) { m_vecTask.push_back(_Task); }

};

