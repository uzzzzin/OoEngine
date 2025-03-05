#pragma once

template<typename T>
class CSingleton //! Singleton 객체는 생성자, 소멸자 직접 선언 필수.
{
private:
	static T* m_This;

public:
	static T* GetInst()
	{
		if (nullptr == m_This)
		{
			m_This = new T;
		}

		return m_This;
	}

	static void Destroy()
	{
		if (nullptr != m_This)
		{
			delete m_This;
			m_This = nullptr;
		}
	}

public:
	CSingleton()
	{
		typedef void (*FUNC_TYPE)(void);
		atexit((FUNC_TYPE)(&CSingleton::Destroy));
	}
	CSingleton(const CSingleton& _other) = delete; // 복사 생성 막음
	~CSingleton()
	{

	}
};

template<typename T>
T* CSingleton<T>::m_This = nullptr;