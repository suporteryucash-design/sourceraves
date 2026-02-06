// QuizSystem.cpp - VERSÃO COM 3 TABELAS E SORTEIO

#include <windows.h> 
#include "QuizSystem.h"
#include "Database/Database.h" 
#include "sinbaram/sinLinkHeader.h"
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>

// Funções externas
extern int SendToAll(char* Buff, int Size);
extern int CreateCommandItem(rsPLAYINFO* lpPlayInfo, rsPLAYINFO* lpPlayInfo2, char* szItem);
extern int rsSendServerChatMessageToUser(rsPLAYINFO* lpPlayInfo, int Color, char* msg, ...);
extern rsPLAYINFO rsPlayInfo[];

cQUIZSYSTEM cQuizSystem;

#define DATABASEID_QUIZ DATABASEID_cServer 

// ----------------------------------------------------------------------
// Carrega configurações de horários
// ----------------------------------------------------------------------
void cQUIZSYSTEM::LoadConfig()
{
    std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_QUIZ);
    vConfig.clear();

    if (db && db->Open())
    {
        if (db->Prepare("SELECT ConfigID, DayOfWeek, Hour, Minute, IsSent FROM Quiz_Config"))
        {
            if (db->Execute(false))
            {
                while (db->NextRow())
                {
                    QuizConfigItem item = {};
                    db->GetData(&item.ConfigID, sizeof(int), 1, PARAMTYPE_Integer);
                    db->GetData(&item.DayOfWeek, sizeof(int), 2, PARAMTYPE_Integer);
                    db->GetData(&item.Hour, sizeof(int), 3, PARAMTYPE_Integer);
                    db->GetData(&item.Minute, sizeof(int), 4, PARAMTYPE_Integer);
                    db->GetData(&item.IsSent, sizeof(int), 5, PARAMTYPE_Integer);

                    vConfig.push_back(item);

                    std::cout << "[QUIZ] Config carregado: ID=" << item.ConfigID
                        << " Dia=" << item.DayOfWeek
                        << " Hora=" << item.Hour << ":" << item.Minute
                        << " IsSent=" << item.IsSent << std::endl;
                }
            }
        }
        db->Close();
    }
}

// ----------------------------------------------------------------------
// Carrega perguntas
// ----------------------------------------------------------------------
void cQUIZSYSTEM::LoadQuestions()
{
    std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_QUIZ);
    vQuestions.clear();

    if (db && db->Open())
    {
        if (db->Prepare("SELECT QuestionID, QuestionText, CorrectAnswer FROM QuizQuestions"))
        {
            if (db->Execute(false))
            {
                while (db->NextRow())
                {
                    QuizQuestion item = {};
                    db->GetData(&item.QuestionID, sizeof(int), 1, PARAMTYPE_Integer);
                    db->GetData(item.szQuestion, 256, 2, PARAMTYPE_String);
                    db->GetData(item.szAnswer, 128, 3, PARAMTYPE_String);

                    vQuestions.push_back(item);

                    std::cout << "[QUIZ] Pergunta carregada: ID=" << item.QuestionID
                        << " Pergunta=" << item.szQuestion << std::endl;
                }
            }
        }
        db->Close();
    }

    std::cout << "[QUIZ] Total de perguntas: " << vQuestions.size() << std::endl;
}

// ----------------------------------------------------------------------
// Carrega prêmios
// ----------------------------------------------------------------------
void cQUIZSYSTEM::LoadPrizes()
{
    std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_QUIZ);
    vPrizes.clear();

    if (db && db->Open())
    {
        if (db->Prepare("SELECT PremioID, ItemCode, ItemName, Chance FROM Quiz_Premio"))
        {
            if (db->Execute(false))
            {
                while (db->NextRow())
                {
                    QuizPrize item = {};
                    db->GetData(&item.PremioID, sizeof(int), 1, PARAMTYPE_Integer);
                    db->GetData(item.szItemCode, 32, 2, PARAMTYPE_String);
                    db->GetData(item.szItemName, 64, 3, PARAMTYPE_String);
                    db->GetData(&item.Chance, sizeof(int), 4, PARAMTYPE_Integer);

                    vPrizes.push_back(item);

                    std::cout << "[QUIZ] Premio carregado: ID=" << item.PremioID
                        << " Item=" << item.szItemCode
                        << " Chance=" << item.Chance << std::endl;
                }
            }
        }
        db->Close();
    }

    std::cout << "[QUIZ] Total de premios: " << vPrizes.size() << std::endl;
}

// ----------------------------------------------------------------------
// Sorteia uma pergunta aleatória
// ----------------------------------------------------------------------
QuizQuestion* cQUIZSYSTEM::GetRandomQuestion()
{
    if (vQuestions.empty())
        return nullptr;

    int index = rand() % vQuestions.size();
    return &vQuestions[index];
}

// ----------------------------------------------------------------------
// Sorteia um prêmio baseado no peso (Chance)
// ----------------------------------------------------------------------
QuizPrize* cQUIZSYSTEM::GetRandomPrize()
{
    if (vPrizes.empty())
        return nullptr;

    // Calcula peso total
    int totalChance = 0;
    for (const auto& prize : vPrizes)
        totalChance += prize.Chance;

    if (totalChance <= 0)
        return nullptr;

    // Sorteia
    int roll = rand() % totalChance;

    // Encontra o prêmio
    for (auto& prize : vPrizes)
    {
        roll -= prize.Chance;
        if (roll < 0)
            return &prize;
    }

    return &vPrizes[0]; // Fallback
}

// ----------------------------------------------------------------------
// Inicialização - carrega tudo
// ----------------------------------------------------------------------
void cQUIZSYSTEM::Init()
{
    std::cout << "[QUIZ] Inicializando sistema..." << std::endl;

    // Inicializa seed do random
    srand((unsigned int)time(nullptr));

    LoadConfig();
    LoadQuestions();
    LoadPrizes();
}

// ----------------------------------------------------------------------
// Compatibilidade
// ----------------------------------------------------------------------
void cQUIZSYSTEM::InitScheduler()
{
    Init();
}

// ----------------------------------------------------------------------
// Verifica se deve disparar algum evento
// ----------------------------------------------------------------------
void cQUIZSYSTEM::CheckTime()
{
    // Se já tem evento ativo, não faz nada
    if (State.IsActive)
        return;

    // Pega hora atual do sistema
    SYSTEMTIME st;
    GetLocalTime(&st);

    // Converte DayOfWeek: 0=Domingo -> 7, resto mantém
    int CurrentDay = (st.wDayOfWeek == 0) ? 7 : st.wDayOfWeek;
    int CurrentHour = st.wHour;
    int CurrentMinute = st.wMinute;

    // Verifica cada configuração de horário
    for (auto& config : vConfig)
    {
        // Pula se já foi enviado hoje
        if (config.IsSent == 1)
            continue;

        // Verifica se é o dia certo
        if (config.DayOfWeek != CurrentDay)
            continue;

        // Verifica se é a hora certa (HORA e MINUTO exatos)
        if (config.Hour == CurrentHour && config.Minute == CurrentMinute)
        {
            std::cout << "[QUIZ] *** DISPARANDO EVENTO ***" << std::endl;
            std::cout << "[QUIZ] Hora atual: " << CurrentHour << ":" << CurrentMinute << std::endl;
            std::cout << "[QUIZ] Config: ID=" << config.ConfigID
                << " Dia=" << config.DayOfWeek
                << " Hora=" << config.Hour << ":" << config.Minute << std::endl;

            // Dispara o evento
            StartEvent(&config);

            // Marca como enviado no banco
            std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_QUIZ);
            if (db && db->Open())
            {
                if (db->Prepare("UPDATE Quiz_Config SET IsSent = 1 WHERE ConfigID = ?"))
                {
                    db->BindInputParameter(&config.ConfigID, 1, PARAMTYPE_Integer);
                    db->Execute(false);
                }
                db->Close();
            }

            // Marca como enviado na memória também
            config.IsSent = 1;

            break; // Só dispara 1 evento por vez
        }
    }

    // Reset diário: à meia-noite reseta todas as flags
    static int LastResetDay = 0;

    if (LastResetDay == 0)
    {
        LastResetDay = CurrentDay;
    }
    else if (LastResetDay != CurrentDay)
    {
        std::cout << "[QUIZ] Novo dia detectado! Resetando flags IsSent..." << std::endl;

        std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_QUIZ);
        if (db && db->Open())
        {
            if (db->Prepare("UPDATE Quiz_Config SET IsSent = 0"))
            {
                db->Execute(false);
            }
            db->Close();
        }

        LastResetDay = CurrentDay;
        LoadConfig(); // Recarrega configurações
    }
}

// ----------------------------------------------------------------------
// Dispara o evento (sorteia pergunta e envia)
// ----------------------------------------------------------------------
void cQUIZSYSTEM::StartEvent(QuizConfigItem* pConfig)
{
    std::cout << "[QUIZ] StartEvent chamado" << std::endl;

    // Sorteia uma pergunta
    QuizQuestion* pQuestion = GetRandomQuestion();
    if (!pQuestion)
    {
        std::cout << "[QUIZ] ERRO: Nenhuma pergunta cadastrada!" << std::endl;
        return;
    }

    std::cout << "[QUIZ] Pergunta sorteada: " << pQuestion->szQuestion << std::endl;

    // Sorteia um prêmio (mas não entrega ainda)
    QuizPrize* pPrize = GetRandomPrize();
    if (!pPrize)
    {
        std::cout << "[QUIZ] ERRO: Nenhum prêmio cadastrado!" << std::endl;
        return;
    }

    std::cout << "[QUIZ] Premio sorteado: " << pPrize->szItemCode << std::endl;

    // Armazena estado
    State.IsActive = TRUE;
    State.CurrentQuestionID = pQuestion->QuestionID;
    State.CurrentAnswer = std::string(pQuestion->szAnswer);
    State.RewardCode = std::string(pPrize->szItemCode);
    State.RewardName = std::string(pPrize->szItemName);  // ADICIONADO: Armazena o nome

    // Envia pergunta global
    TRANS_CHATMESSAGE TransChatMessage;
    char szMsg[256];
    wsprintf(szMsg, "QUIZ: %s", pQuestion->szQuestion);
    lstrcpy(TransChatMessage.szMessage, szMsg);
    TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
    TransChatMessage.size = lstrlen(TransChatMessage.szMessage) + 32;
    TransChatMessage.dwIP = QUIZ_MESSAGE_COLOR;
    TransChatMessage.dwObjectSerial = 0;
    SendToAll((char*)&TransChatMessage, TransChatMessage.size);

    std::cout << "[QUIZ] Mensagem enviada para todos!" << std::endl;
}

// ----------------------------------------------------------------------
// Verifica resposta do jogador
// ----------------------------------------------------------------------
BOOL cQUIZSYSTEM::CheckAnswer(rsPLAYINFO* lpPlayInfo, const char* szMessage)
{
    if (!State.IsActive)
        return FALSE;

    // Converte para minúsculas
    std::string response = std::string(szMessage);
    std::string correctAnswer = State.CurrentAnswer;

    std::transform(response.begin(), response.end(), response.begin(), ::tolower);
    std::transform(correctAnswer.begin(), correctAnswer.end(), correctAnswer.begin(), ::tolower);

    if (response == correctAnswer)
    {
        std::cout << "[QUIZ] Resposta correta de: " << lpPlayInfo->getName() << std::endl;
        EndEvent(lpPlayInfo->dwObjectSerial, lpPlayInfo->getName().c_str());
        return TRUE;
    }

    return FALSE;
}

// ----------------------------------------------------------------------
// Finaliza evento (alguém acertou)
// ----------------------------------------------------------------------
void cQUIZSYSTEM::EndEvent(DWORD dwWinnerSerial, const char* szWinnerName)
{
    std::cout << "[QUIZ] Finalizando evento. Vencedor: " << szWinnerName << std::endl;

    // Busca o jogador vencedor
    rsPLAYINFO* lpWinner = nullptr;
    for (int i = 0; i < 3000; i++)
    {
        if (rsPlayInfo[i].lpsmSock && rsPlayInfo[i].dwObjectSerial == dwWinnerSerial)
        {
            lpWinner = &rsPlayInfo[i];
            break;
        }
    }

    // Mensagem Global
    TRANS_CHATMESSAGE TransChatMessage;
    char szMsg[256];
    wsprintf(szMsg, "O jogador %s acertou! Resposta: %s", szWinnerName, State.CurrentAnswer.c_str());
    lstrcpy(TransChatMessage.szMessage, szMsg);
    TransChatMessage.code = OpCode::OPCODE_WHISPERMESSAGE;
    TransChatMessage.size = lstrlen(TransChatMessage.szMessage) + 32;
    TransChatMessage.dwIP = QUIZ_WINNER_COLOR;
    TransChatMessage.dwObjectSerial = 0;
    SendToAll((char*)&TransChatMessage, TransChatMessage.size);

    // Entrega o item ao vencedor
    if (lpWinner)
    {
        std::cout << "[QUIZ] Entregando item: " << State.RewardCode << " (" << State.RewardName << ") para " << szWinnerName << std::endl;

        char szItemCode[32];
        lstrcpy(szItemCode, State.RewardCode.c_str());

        CreateCommandItem(lpWinner, lpWinner, szItemCode);

        // Mensagem mostrando o NOME do item, não o código
        rsSendServerChatMessageToUser(lpWinner, 3, "Quiz> Você ganhou: %s", State.RewardName.c_str());
    }
    else
    {
        std::cout << "[QUIZ] ERRO: Jogador vencedor não encontrado!" << std::endl;
    }

    // Limpa estado
    State.IsActive = FALSE;
    State.CurrentQuestionID = 0;
    State.CurrentAnswer.clear();
    State.RewardCode.clear();
    State.RewardName.clear();  // ADICIONADO: Limpa o nome também
}