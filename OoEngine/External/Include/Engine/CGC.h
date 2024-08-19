#pragma once
#include "singleton.h"

class CEntity;

class CGC
    : public CSingleton<CGC>
{
    SINGLETON(CGC)
private:
    vector<CEntity*>    m_vecEntity;

public:
    void Add(CEntity* _Entity) { m_vecEntity.push_back(_Entity); }
    void tick();

};

