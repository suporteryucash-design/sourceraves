// Arquivo cBossTarget.cpp - VERSÃO COM CONTROLE SEPARADO

#include "sinbaram/sinLinkHeader.h"
#include "playmain.h"
#include "cBossTarget.h"
#include "smlib3d\\smTexture.h"
#include "drawsub.h"
#include <cctype>
#include <algorithm>
#include <d3d9.h>

#ifndef GRAPHICDEVICE
extern LPDIRECT3DDEVICE9 GRAPHICDEVICE;
#endif

extern int WinSizeX, WinSizeY;

cBOSSTARGET cBossTarget;

// ===================== INIT ======================
void cBOSSTARGET::Init()
{
    Mat[BOSS_HP_FILL] = CreateTextureMaterial((char*)"game\\GUI\\Target\\boss\\bosshp_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
    Mat[BOSS_HP_BG] = CreateTextureMaterial((char*)"game\\GUI\\Target\\boss\\bosshp.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

    // === CONTROLE DA MOLDURA (fundo preto) ===
    BarW = 600;   // Largura da moldura
    BarH = 38;    // Altura da moldura
    BarY = 13;    // Posição Y da moldura

    // === CONTROLE DA BARRA AMARELA (separado!) ===
    FillW = 580;  // Largura da barra amarela (ajuste independente)
    FillH = 30;   // Altura da barra amarela (ajuste independente)
    FillOffsetX = 12; // Distância da barra até a borda esquerda da moldura
    FillOffsetY = 5;  // Distância da barra até o topo da moldura

    Reset();
}

// ===================== DRAW ======================
void cBOSSTARGET::DrawBar(const smCHAR* boss)
{
    if (!boss) return;

    LPDIRECT3DDEVICE9 dev = GRAPHICDEVICE;
    if (!dev) return;

    // --- Posição centralizada da moldura ---
    BarX = (WinSizeX / 2) - (BarW / 2);

    // --- Posição da barra amarela (com offset separado) ---
    const int fillX = BarX + FillOffsetX;
    const int fillY = BarY + FillOffsetY;

    // --- Cálculo da porcentagem de vida ---
    float cur = (float)boss->smCharInfo.Life[0];
    float max = (float)boss->smCharInfo.Life[1];
    float pct = (max > 0.f) ? (cur / max) : 1.0f;
    if (pct < 0.f) pct = 0.f;
    if (pct > 1.f) pct = 1.f;

    // Largura visível da barra (corte proporcional)
    int fillWidth = (int)(FillW * pct);

    // --- PRIMEIRO: Desenha a moldura ---
    dsDrawTexImage(Mat[BOSS_HP_BG], BarX, BarY, BarW, BarH, 255);

    // --- DEPOIS: Desenha a barra amarela com Scissor ---
    if (fillWidth > 0)
    {
        RECT scissorRect;
        scissorRect.left = fillX;
        scissorRect.top = fillY;
        scissorRect.right = fillX + fillWidth;
        scissorRect.bottom = fillY + FillH;

        DWORD oldScissorState;
        dev->GetRenderState(D3DRS_SCISSORTESTENABLE, &oldScissorState);
        dev->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
        dev->SetScissorRect(&scissorRect);

        // Desenha a barra completa (scissor corta)
        dsDrawTexImage(Mat[BOSS_HP_FILL], fillX, fillY, FillW, FillH, 255);

        dev->SetRenderState(D3DRS_SCISSORTESTENABLE, oldScissorState);
    }
}

// ====== O RESTO DO CÓDIGO (sem alterações) ======

void cBOSSTARGET::Reset()
{
    CurrentBossSerial = 0;
    CurrentBoss = nullptr;
}

static inline bool IsBossSoundCode(DWORD code)
{
    switch (code)
    {
    case snCHAR_SOUND_BABEL:
    case snCHAR_SOUND_DEATHKNIGHT:
    case snCHAR_SOUND_KELVEZU:
    case snCHAR_SOUND_MOKOVA:
    case snCHAR_SOUND_FURY:
    case snCHAR_SOUND_GREVEN:
        return true;
    default:
        return false;
    }
}

static inline bool NameIsValento(const smCHAR* c)
{
    if (!c) return false;
    const char* n = c->smCharInfo.szName;
    if (!n || !*n) return false;
    char buf[64]{ 0 };
    for (int i = 0; n[i] && i < 63; ++i) buf[i] = (char)tolower((unsigned char)n[i]);
    return strstr(buf, "valento") != nullptr;
}

bool cBOSSTARGET::IsBoss(const smCHAR* c) const
{
    if (!c) return false;
    if (!c->Flag) return false;
    if (c->smCharInfo.Life[0] <= 0) return false;
    if (c->smCharInfo.Brood == smCHAR_MONSTER_USER) return false;
    const DWORD snd = c->smCharInfo.dwCharSoundCode;
    return IsBossSoundCode(snd) || NameIsValento(c);
}

void cBOSSTARGET::FindOrValidateBoss()
{
    if (CurrentBoss && IsBoss(CurrentBoss) && CurrentBossSerial == CurrentBoss->dwObjectSerial)
        return;
    CurrentBoss = nullptr;
    CurrentBossSerial = 0;
    for (int i = 0; i < OTHER_PLAYER_MAX; ++i)
    {
        smCHAR* c = &chrOtherPlayer[i];
        if (IsBoss(c))
        {
            CurrentBoss = c;
            CurrentBossSerial = c->dwObjectSerial;
            break;
        }
    }
}

void cBOSSTARGET::DrawTop()
{
    FindOrValidateBoss();
    if (CurrentBoss)
        DrawBar(CurrentBoss);
}

bool cBOSSTARGET::IsBossChar(const smCHAR* c) const
{
    return IsBoss(c);
}