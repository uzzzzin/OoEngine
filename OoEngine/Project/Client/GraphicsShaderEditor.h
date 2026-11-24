#pragma once
#include "EditorUI.h"

enum class GraphicsShaderEditorMode
{
    EDIT,
    CREATE,
    NONE,
};


class GraphicsShaderEditor :
    public EditorUI
{
private:
    GraphicsShaderEditorMode m_EditorMode; // 에디터의 모드 (편집모드, 새 GS 생성 모드)
    
    int startOffset; // 해당 라인의 처음부터 얼마나 오프셋 떨어진 곳에 그릴 건지
    int nextItemWidth;
    int WindowFullSizeX; // Full UI X 길이

    class CGraphicsShader* m_targetGS; // 타켓팅 GS

    char m_Editor_KeyBuffer[256] = {};

    string m_Editor_Key;
    string m_Editor_ShaderDataPath;

    string m_Editor_VSFileName;
    string m_Editor_VSFunc;

    string m_Editor_HSFileName;
    string m_Editor_HSFunc;

    string m_Editor_DSFileName;
    string m_Editor_DSFunc;

    string m_Editor_GSFileName;
    string m_Editor_GSFunc;

    string m_Editor_PSFileName;
    string m_Editor_PSFunc;

    RS_TYPE m_Editor_RSType;
    DS_TYPE m_Editor_DSType;
    BS_TYPE m_Editor_BSType;
    SHADER_DOMAIN m_Editor_Domain;

public:
    // 기존 Graphics Shader를 가져오는
    void DragDropGraphicsShader();
    void LoadGraphicsShader();

    void CreateGraphicsShaderUI(); // // 새로운 GS 를 세팅하는
    void EditGraphicsShaderUI(); // 기존의 GS를 수정 세팅하는

    void RenderUI(); //TODO 새로운 GS를 세팅하거나, 기존의 GS를 수정하는 UI가 같기 때문에 여기로 빼세용

    void SetTarget(CGraphicsShader* _gs);

    void ReCompile();       // EDIT 모드 전용
    void CreateAndSave();   // CREATE 모드 전용

public:
    virtual void render_tick();
    virtual void DeActivate() override;

public:
    GraphicsShaderEditor();
    ~GraphicsShaderEditor();
};