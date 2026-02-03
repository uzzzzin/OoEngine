#pragma once
#include <Engine/CScript.h>
class CBackgroundScript :
    public CScript
{
private:
    float m_fRatio;     // 0.0 ~ 1.0, 0에 가까울수록 움직이지 않음. 멀수록 1에 가까워야 함
    float m_fStartX;    // 맨 처음 배치된 위치 (기준점이 됨)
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

