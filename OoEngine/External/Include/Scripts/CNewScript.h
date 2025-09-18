#pragma once
#include <Engine\CScript.h>
class CNewScript :
    public CScript
{
public:
    virtual void tick() override;
    virtual void SaveToFile(FILE* _File);
    virtual void LoadFromFile(FILE* _File);

    CLONE(CNewScript)
public:
    CNewScript();
    ~CNewScript();
};

