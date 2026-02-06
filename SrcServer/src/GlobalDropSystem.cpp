// GlobalDropSystem.cpp

#include <windows.h> 
#include "GlobalDropSystem.h"
#include "Database/Database.h" 
#include <memory>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib> 
#include <algorithm>
#include <map>
#include <cctype> 


// =================================================================================================
// 1. DEFINIÇÕES GLOBAIS E DECLARAÇÕES EXTERNAS
// =================================================================================================

// Definição dos mapas globais
std::map<int, int> g_KillCountCache;
std::map<int, DropConfig> g_DropConfigCache;
std::map<int, int> g_LastSavedCount;

// Constante para o intervalo de salvamento por tempo (5 minutos)
#define SAVE_INTERVAL_MS 300000 

// Funções externas essenciais do servidor
extern int DefaultItemCount;
extern sDEF_ITEMINFO DefaultItems[];
extern int CreateDefItem(sITEMINFO* lpsItemInfo, sDEF_ITEMINFO* lpDefItemInfo, int JobCode);
extern int srSetItemFromCode(psITEM* lpsItem, char* szCoed);
extern int rand();
extern DWORD dwPlayServTime; // Variável global de tempo

#define DATABASEID_GlobalDropDB DATABASEID_cServer 


// =================================================================================================
// 2. FUNÇÕES DE CONVERSÃO E UTILIDADE
// =================================================================================================

DWORD rsConvertItemCode(char* szCode)
{
    psITEM sItem = { 0 };
    ZeroMemory(&sItem, sizeof(psITEM));

    if (srSetItemFromCode(&sItem, szCode) == TRUE)
    {
        return sItem.ItemInfo.CODE;
    }

    return 0;
}

static DWORD GetRandomForcedItemCode(const char* szItemCodes)
{
    if (!szItemCodes || !szItemCodes[0]) return 0;

    std::string s(szItemCodes);
    std::stringstream ss(s);
    std::string segment;
    std::vector<std::string> item_list;

    while (std::getline(ss, segment, ','))
    {
        segment.erase(std::remove_if(segment.begin(), segment.end(), ::isspace), segment.end());

        if (segment.length() > 0)
        {
            item_list.push_back(segment);
        }
    }

    if (item_list.empty()) return 0;

    int rnd_index = rand() % item_list.size();

    return rsConvertItemCode((char*)item_list[rnd_index].c_str());
}


// =================================================================================================
// 3. FUNÇÕES DE PERSISTÊNCIA E CACHE
// =================================================================================================

// Carrega todas as configurações e a contagem atual do DB para a MEMÓRIA (Cache)
void rsLoadDropSystemCache()
{
    std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_GlobalDropDB);

    if (db && db->Open())
    {
        g_KillCountCache.clear();
        g_DropConfigCache.clear();
        g_LastSavedCount.clear();

        if (db->Prepare("SELECT AreaID, MonsterKillCount, DropThreshold, ForcedDropItemCodes FROM GlobalMonsterKillCount"))
        {
            if (db->Execute(false))
            {
                while (db->NextRow())
                {
                    int AreaID = 0;
                    int CurrentCount = 0;
                    int Threshold = 0;
                    char szItemCodes[256] = { 0 };

                    db->GetData(&AreaID, sizeof(int), 1, PARAMTYPE_Integer);
                    db->GetData(&CurrentCount, sizeof(int), 2, PARAMTYPE_Integer);
                    db->GetData(&Threshold, sizeof(int), 3, PARAMTYPE_Integer);
                    db->GetData(szItemCodes, 256, 4, PARAMTYPE_String);

                    // Carrega o estado atual (Contagem) para o cache e ponto de última escrita
                    g_KillCountCache[AreaID] = CurrentCount;
                    g_LastSavedCount[AreaID] = CurrentCount;

                    // Carrega as configurações (Limite e Itens)
                    g_DropConfigCache[AreaID] = { Threshold, std::string(szItemCodes) };
                }
            }
        }
        db->Close();
    }
}


// Força o UPDATE no DB (para salvar progresso ou setar o status de DROP READY/RESET)
void rsForceUpdateKillCount(int nAreaID, int newCount, BOOL setReadyFlag, BOOL resetCycle)
{
    std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_GlobalDropDB);

    // 1. Determina o valor de IsDropReady
    // Se resetCycle=TRUE (item dropou), IsDropReady deve ser 0.
    // Se setReadyFlag=TRUE (limite atingido), IsDropReady deve ser 1.
    // Se os dois forem FALSE (salvamento periódico), NÃO DEVEMOS MUDAR O VALOR DO DB.

    // Usaremos uma query condicional.
    std::string sUpdateQuery = "UPDATE GlobalMonsterKillCount SET MonsterKillCount = ?";

    if (resetCycle) // O item acabou de dropar! Deve zerar tudo.
    {
        sUpdateQuery += ", IsDropReady = 0";
    }
    else if (setReadyFlag) // O limite foi atingido, sinalizar que está pronto.
    {
        sUpdateQuery += ", IsDropReady = 1";
    }
    // Se setReadyFlag=FALSE e resetCycle=FALSE, a query será apenas "UPDATE ... SET MonsterKillCount = ?"

    sUpdateQuery += " WHERE AreaID = ?";

    // Obter o tempo atual do servidor
    DWORD dwCurrentTime = dwPlayServTime;

    if (db && db->Open())
    {
        // 2. Prepara e executa a query dinamicamente
        if (db->Prepare(sUpdateQuery.c_str()))
        {
            db->BindInputParameter(&newCount, 1, PARAMTYPE_Integer);
            db->BindInputParameter(&nAreaID, 2, PARAMTYPE_Integer); // Posição 2 na query final

            if (db->Execute(false))
            {
                // Atualiza o ponto de última escrita no CACHE e o tempo
                g_LastSavedCount[nAreaID] = newCount;
                if (g_DropConfigCache.count(nAreaID)) {
                    g_DropConfigCache[nAreaID].dwLastSaveTime = dwCurrentTime;
                }
            }
        }
        db->Close();
    }
}


// Verifica se 5 minutos se passaram para salvar o progresso acumulado no cache.
void rsCheckAndSaveCache()
{
    // Apenas verifica se o cache foi carregado
    if (g_DropConfigCache.empty()) return;

    DWORD dwCurrentTime = dwPlayServTime;

    // Usando iteradores C++ Legado para compatibilidade
    for (std::map<int, int>::iterator it = g_KillCountCache.begin(); it != g_KillCountCache.end(); ++it)
    {
        int AreaID = it->first;
        int count = it->second;

        // Verifica se a área está configurada
        if (g_DropConfigCache.count(AreaID) == 0) continue;

        DropConfig& config = g_DropConfigCache[AreaID];
        int lastSavedCount = g_LastSavedCount[AreaID];

        // Checa se o tempo limite de 5 minutos (SAVE_INTERVAL_MS) foi excedido
        if (dwCurrentTime > (config.dwLastSaveTime + SAVE_INTERVAL_MS))
        {
            // Checa se houve progresso (contagem atual diferente da última salva)
            if (count != lastSavedCount)
            {
                // Salva o progresso atual no DB (resetCycle = FALSE)
                rsForceUpdateKillCount(AreaID, count, FALSE, FALSE);
            }

            // Atualiza o tempo da última escrita no cache (para reiniciar o timer de 5 minutos)
            config.dwLastSaveTime = dwCurrentTime;
        }
    }
}


// =================================================================================================
// 4. FUNÇÕES PRINCIPAIS DE CONTROLE DE DROP
// =================================================================================================

// Processa a morte, incrementa a contagem (em MEMÓRIA), e verifica/sinaliza o Drop Forçado.
void rsProcessMonsterDeath(int nAreaID, DWORD dwForcedItemCode)
{
    // Apenas processa se o AreaID estiver configurado no cache
    // Usando count() para verificar a existência no std::map de forma eficiente.
    if (g_DropConfigCache.count(nAreaID) == 0)
    {
        return;
    }

    // Acessa as estruturas de memória
    DropConfig& config = g_DropConfigCache[nAreaID];

    // 1. Aumenta a contagem na MEMÓRIA (incremento instantâneo)
    g_KillCountCache[nAreaID]++;
    int currentCount = g_KillCountCache[nAreaID];


    // 2. Verifica se atingiu o LIMITE (GATILHO DO DROP)
    if (currentCount >= config.DropThreshold)
    {
        // GATILHO! Zera o contador na memória e sinaliza o DROP READY no DB.

        g_KillCountCache[nAreaID] = 0;

        // Força a escrita no DB para sinalizar DROP READY (IsDropReady=1). 
        // setReadyFlag = TRUE, resetCycle = FALSE
        rsForceUpdateKillCount(nAreaID, config.DropThreshold, TRUE, FALSE);
    }

    // 3. Checa o INTERVALO DE SALVAMENTO (Persistência a cada 5 minutos)
    // O bug foi corrigido aqui: rsCheckAndSaveCache fará a persistência sem tocar na flag IsDropReady.
    // Esta função apenas cuida do incremento e do gatilho imediato do limite.
}


// Tenta entregar um item garantido se a flag IsDropReady estiver ativa no DB.
BOOL rsGetForcedMonsterItem(int nAreaID, psITEM* lpsItem)
{
    // Obtém uma conexão com o banco de dados cServer (que armazena a tabela GlobalMonsterKillCount)
    std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_GlobalDropDB);

    char szForcedCodes[256] = { 0 };
    DWORD dwItemCode = 0;
    int DropReady = 0;
    BOOL bSuccess = FALSE;

    if (db && db->Open())
    {
        // 1. Seleciona o status e a STRING de itens se estiver pronto
        if (db->Prepare("SELECT IsDropReady, ForcedDropItemCodes FROM GlobalMonsterKillCount WHERE AreaID = ?"))
        {
            db->BindInputParameter(&nAreaID, 1, PARAMTYPE_Integer);
            if (db->Execute(true)) // Executa e pega o primeiro resultado
            {
                // DropReady = 1 se o limite foi atingido (Gatilho)
                db->GetData(&DropReady, sizeof(int), 1, PARAMTYPE_Integer);
                // Leitura da string de itens (ex: 'wa123, wp118')
                db->GetData(szForcedCodes, 256, 2, PARAMTYPE_String);
            }
        }

        // 2. Se a flag de drop estiver pronta (DropReady == 1) E a string de itens não estiver vazia, 
        //    procede com o drop e reset do ciclo.
        if (DropReady == 1 && szForcedCodes[0] != 0)
        {
            // Escolhe um item aleatoriamente da lista e o converte para DWORD (usando a função wrapper)
            dwItemCode = GetRandomForcedItemCode(szForcedCodes);

            if (dwItemCode != 0)
            {
                // Tenta criar o item
                for (int cnt2 = 0; cnt2 < DefaultItemCount; cnt2++)
                {
                    // Verifica se o código de item é válido e não é único (UniqueItem=FALSE)
                    if (DefaultItems[cnt2].Item.CODE == dwItemCode && !DefaultItems[cnt2].Item.UniqueItem)
                    {
                        // Cria o item no ponteiro de retorno (lpsItem). JobCode = 0 para a ambiguidade.
                        CreateDefItem(&lpsItem->ItemInfo, &DefaultItems[cnt2], 0);
                        bSuccess = TRUE;
                        break;
                    }
                }
            }

            // 3. Se o item foi criado com sucesso, zera o ciclo no DB.
            if (bSuccess)
            {
                // Reseta o MonsterKillCount para 0 e IsDropReady para 0 no DB.
                // Argumentos: (AreaID, newCount=0, setReadyFlag=FALSE, resetCycle=TRUE)
                rsForceUpdateKillCount(nAreaID, 0, FALSE, TRUE); // TRUE = RESET
            }
        }

        db->Close();
    }

    // Retorna TRUE apenas se o item foi criado com sucesso.
    return bSuccess;
}