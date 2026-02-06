// GlobalDropSystem.h

#pragma once

#include <map>
#include <string>

// ====================================================================
// CORREÇÃO CRÍTICA: INCLUSÕES OBRIGATÓRIAS
// Deve ser incluído para definir POINT3D, smMATRIX, etc.
#include "smlib3d/smd3d.h" 
// Define as estruturas de Item e Personagem (psITEM, sDEF_ITEMINFO, etc.)
#include "character.h"       
#include "sinbaram/sinlinkheader.h" 
#include "Server/onserver.h"
// ====================================================================


// Defina o código do item forçado aqui (Ajuste o valor sinWA1 | sin23 para o correto)
#define ITEM_CODE_WA123 (sinWA1 | sin23) 
#define DEFAULT_FORCED_ITEM_CODE ITEM_CODE_WA123 

// Estrutura para armazenar as configurações (limite e itens) na memória
struct DropConfig
{
    int DropThreshold;
    std::string ForcedItemCodes;
    // O SaveInterval não é mais por contagem, mas deixamos por convenção
    int SaveInterval = 100;
    DWORD dwLastSaveTime = 0; // <<< NOVO: Rastreador de tempo (DWORD = dwPlayTime)
};

void rsCheckAndSaveCache();

// Mapas globais (usando extern)
extern std::map<int, int> g_KillCountCache;
extern std::map<int, DropConfig> g_DropConfigCache;
extern std::map<int, int> g_LastSavedCount;

// Funções de Persistência e Controle de Cache
void rsLoadDropSystemCache();
void rsForceUpdateKillCount(int nAreaID, int newCount, BOOL setReadyFlag, BOOL resetCycle);

// Funções de Controle de Drop
void rsProcessMonsterDeath(int nAreaID, DWORD dwForcedItemCode);
BOOL rsGetForcedMonsterItem(int nAreaID, psITEM* lpsItem);

// Funções Wrapper
DWORD rsConvertItemCode(char* szCode);