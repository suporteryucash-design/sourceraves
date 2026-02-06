#pragma once
#include <vector>
#include <algorithm>
struct smCHAR; // forward

class cBOSSTARGET
{
public:
    void Init();
    void DrawTop();              // Desenha no topo se houver boss vivo
    void Reset();
    bool IsBossChar(const smCHAR* c) const;

private:
    // Texturas
    enum MAT {
        BOSS_HP_FILL = 0,  // bosshp_.png (barra amarela)
        BOSS_HP_BG = 1,    // bosshp.png (moldura)
        MAX_MAT
    };
    int Mat[MAX_MAT] = { 0, 0 };

    // Estado do boss atual
    DWORD CurrentBossSerial = 0;
    smCHAR* CurrentBoss = nullptr;

    // === Layout da MOLDURA ===
    int BarX = 0;
    int BarY = 13;        // Posição Y da moldura
    int BarW = 600;       // Largura da moldura
    int BarH = 38;        // Altura da moldura
    int Padding = 6;      // (não usado mais, mas mantido por compatibilidade)

    // === Layout da BARRA AMARELA (controle separado) ===
    int FillW = 570;      // Largura da barra amarela
    int FillH = 28;       // Altura da barra amarela
    int FillOffsetX = 15; // Distância da barra até a borda esquerda da moldura
    int FillOffsetY = 5;  // Distância da barra até o topo da moldura

    bool IsBoss(const smCHAR* c) const;
    void FindOrValidateBoss();
    void DrawBar(const smCHAR* boss);
};

// Instância global
extern cBOSSTARGET cBossTarget;