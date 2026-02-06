#pragma once

#include <vector>

// se esses tipos não estiverem aqui, eles vêm de outro lugar do teu projeto.
// mas vamos declarar os forward pra não dar erro de compilação no .h
struct smCHAR;
struct smTRANS_QUEST_INFO;
struct smTRANS_QUEST_FULL;

class cQUESTWINDOW;

struct sOBJECT
{
    int ID;
    int Mat;
    int Mat_;
    int x;
    int y;
    int w;
    int h;
    int Opacity;
    bool bSelected;
};

struct sFULL_INFO
{
    char QuestName[128];
    char QuestTitle[128];
    int LevelMin, LevelMax;
    int ClanLevelMin, ClanLevelMax;
    int PartyFlag;
    char QuestDesc[500];
    int QuestType;

    int MonsterCount;
    char MonsterNames[8][32];
    int MonsterCounts[8];
    int MonsterKilled[8];
    int MonsterMaps[8];

    int RewardCount;
    char RewardNames[8][32];
    int RewardCounts[8];
    int RewardGold;
    INT64 RewardExp;
    int RewardCoin;
    int RewardTCoin;
    INT64 RewardClanExp;

    SYSTEMTIME EndTime;
};

struct sQUEST
{
    int ID;
    int Kind;
    char szTitle[64];
    bool Selected;
    bool Complete = false;
    bool Active = true;

    int ObjectivesScrollY = 0;

    sFULL_INFO QuestInfo;
};

class sSPOILER
{
public:
    int ID;
    int Mat;
    bool State;
    std::vector<sQUEST*> vQuests;
    sQUEST* pSelectedQuest;
    cQUESTWINDOW* pQuestWindow;
    bool ResetQuests = false;

    void AddQuest(int ID, int Kind, char* szTitle, bool Active);
    bool SetQuest(sQUEST* pQuest);
    void StartQuest(bool ok = false);
    void CancelQuest(bool ok = false);
    void GetReward();
    void DrawQuest(int BaseX, int BaseY);

    // você já tinha isso aqui no spoiler,
    // vamos deixar, mas o que importa mesmo é o da cQUESTWINDOW
    void UpdateFromServerQuickCount(const char* mobName, int killed, int need);
};

struct sTAB
{
    int ID;
    int Mat[2];
    int x, y, w, h;
    bool Selected;
    std::vector<sSPOILER*> vSpoilers;
};

class cQUESTWINDOW
{
public:
    void ResizeQuickWindow();
    void Init();

    void AddObject(int ID, int Mat, int Mat_, int x, int y, int w, int h, int Opacity);
    sTAB* AddTab(int ID, int Mat, int Mat_, int x, int y, int w, int h, bool Selected);

    void AddSpoiler(sTAB* pTab, int ID, int Mat);
    void SwitchSpoiler(sSPOILER* pSpoiler);
    sSPOILER* GetSpoiler(int ID);

    // pacotes do servidor
    void handlePacket(smTRANS_QUEST_INFO* pTransQuestInfo);
    void handlePacket(smTRANS_QUEST_FULL* pTransQuestInfo);

    sSPOILER* pSelectedSpoiler;

    // Objeto local para a cópia da quest (já existia)
    sQUEST CurrentQuickQuest;
    bool bIsQuickQuestActive = false;
    bool bIsQuickQuestMinimized = false;
    bool bQuickQuestDirty = false;

    // ######################################################
    // ###              INÍCIO DA CORREÇÃO                ###
    // ######################################################

    // Esta flag vai controlar nossa caixa de diálogo customizada
    bool bShowCancelConfirmation = false;

    sQUEST* pQuestInfoToShow = nullptr;

    // ######################################################
    // ###               FIM DA CORREÇÃO                  ###
    // ######################################################

    void SelectTab(int TabID);
    void Open();
    void Close();
    void Draw();
    void KeyDown();
    void LButtonDown();
    void MouseWheel(short zDelta);
    void DrawQuickQuest();
    void LButtonDownQuickQuest();
    void UpdateQuestProgressLocal(smCHAR* Monster);

    // já tinha
    void RequestQuickQuestUpdate();

    // >>> NOVA: essa que o .cpp tava tentando usar e não tinha no .h <<<
    void UpdateFromServerQuickCount(const char* mobName, int killed, int need);
    // <<<

    bool OnMove;
    bool OpenCurQuest;
    bool MoveFlag;
    bool OpenFlag;
    int BaseCurX, BaseCurY;
    int BaseCurX_, BaseCurY_;
    int BaseX, BaseY;
    int ScrollList;

    enum IMG
    {
        BG,
        CLOSE,
        PROGRESS_TAB,
        PROGRESS_TAB_,
        LIST_TAB,
        LIST_TAB_,
        BG_TAB,
        SPOILER_DAILY,
        SPOILER_QUESTS = 9,
        SPOILER_PROGRESS,
        SPOILER_FINALIZED,
        SPOILER_OPEN,
        SPOILER_CLOSE,
        ACCEPT_QUEST,
        ACCEPT_QUEST_,
        CANCEL_QUEST,
        CANCEL_QUEST_,
        GET_REWARD,
        GET_REWARD_,
        SPOILER_Repeated = 21,

        // NOVAS IMAGENS PARA A JANELA RÁPIDA (HUD)
        QUICK_BG_TOP,       // bg_top.png
        QUICK_BG_MIDDLE,    // bg_middle.png
        QUICK_BG_BOTTOM,    // bg_bottom.png
        QUICK_REWARD_BUTTON, // concluir.png
        QUICK_REWARD_BUTTON_,// concluir_.png
        QUICK_CHECKBOX,      // checkbox.png
        QUICK_CHECKBOX_SUCCESS, // checkbox_Sucess.png
        QUICK_LINE,          // line.png

        // NOVAS IMAGENS PARA MINIMIZAR
        QUICK_TOGGLE_OPEN,
        QUICK_TOGGLE_CLOSE,
        QUICK_INFO_BUTTON, // Botão de informação (ex: 'info.png')

        MAX_MAT,
    };

    int Mat[MAX_MAT];
#ifdef _GAME
    LPDIRECT3DTEXTURE9 LineSeparator;
#else
    void* LineSeparator;
#endif
    std::vector<sOBJECT*> vObjects;
    std::vector<sTAB*> vTabs;
    sTAB* pCurrentTab;
};

extern cQUESTWINDOW cQuestWindow;