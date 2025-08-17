#pragma once
class EditorUI
{
private:
	string			m_Title;
	const string    m_ID;

public:
	void SetTitle(string _Title) { m_Title = _Title; }
	string GetTitle() { return m_Title; }

public:
	virtual void tick();
	virtual void render_tick() = 0; // 자식 ImGui에서 채울 tick 부분

public:
	EditorUI(const string& _Title, const string& _ID);
	virtual ~EditorUI();

};

