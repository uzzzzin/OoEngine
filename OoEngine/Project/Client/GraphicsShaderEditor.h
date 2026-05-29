#pragma once
#include "EditorUI.h"
class GraphicsShaderEditor :
    public EditorUI
{
private:
    class CGraphicsShader* m_targetGS; // 타켓팅 GS

    int startOffset; // 해당 라인의 처음부터 얼마나 오프셋 떨어진 곳에 그릴 건지
    int nextItemWidth;

    int WindowFullSizeX; // Full UI X 길이

public:
    // 기존 Graphics Shader를 가져오는
    void DragDropGraphicsShader();
    void LoadGraphicsShader();

    void CreateGraphicsShaderUI(); // // 새로운 GS 를 세팅하는
    void EditGraphicsShaderUI(); // 기존의 GS를 수정 세팅하는

public:
    virtual void render_tick();
    virtual void DeActivate() override;

public:
    GraphicsShaderEditor();
    ~GraphicsShaderEditor();
};