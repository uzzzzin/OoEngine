#pragma once
#include <Engine/CScript.h>
class CBackgroundScript :
    public CScript
{
private:
    float m_fRatio;     // 0.0 ~ 1.0 (에디터나 생성자에서 설정)
    float m_fStartX;    // 맨 처음 배치된 위치 (기준점)
public:
    virtual void begin() override;
    virtual void tick() override;

    virtual void SaveToFile(FILE* _File) override;
    virtual void LoadFromFile(FILE* _File) override;

    CLONE(CBackgroundScript);
public:
    CBackgroundScript();
    ~CBackgroundScript();
};

