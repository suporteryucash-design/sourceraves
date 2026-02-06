// QuizSystem.h - VERSÃO SIMPLES

#pragma once

#include <string>
#include <vector>
#include <windows.h>

// Forward Declarations
class rsPLAYINFO;

#define QUIZ_MESSAGE_COLOR 3   // Branco/Sistema para pergunta
#define QUIZ_WINNER_COLOR 5    // Amarelo para vencedor

// Estrutura para configuração de horários
struct QuizConfigItem {
    int ConfigID;
    int DayOfWeek;      // 1=Segunda, 2=Terça, ..., 7=Domingo
    int Hour;           // 0-23
    int Minute;         // 0-59
    int IsSent;         // 0=Não enviado hoje, 1=Já enviado hoje
};

// Estrutura para perguntas
struct QuizQuestion {
    int QuestionID;
    char szQuestion[256];
    char szAnswer[128];
};

// Estrutura para prêmios
struct QuizPrize {
    int PremioID;
    char szItemCode[32];
    char szItemName[64];
    int Chance;
};

// Estrutura para estado do evento ATUAL
struct QuizEventState {
    BOOL IsActive = FALSE;
    int CurrentQuestionID = 0;
    std::string CurrentAnswer;
    std::string RewardCode;
    std::string RewardName;  // ADICIONADO: Nome do prêmio
};

class cQUIZSYSTEM
{
public:
    // Funções principais
    void Init();                    // Carrega dados do banco
    void InitScheduler();          // Compatibilidade - chama Init()
    void CheckTime();              // Verifica se deve disparar (chama a cada 1 segundo)
    void StartEvent(QuizConfigItem* pConfig);
    BOOL CheckAnswer(rsPLAYINFO* lpPlayInfo, const char* szMessage);
    void EndEvent(DWORD dwWinnerSerial, const char* szWinnerName);

    // Estado atual
    QuizEventState State;

private:
    void LoadConfig();      // Carrega horários
    void LoadQuestions();   // Carrega perguntas
    void LoadPrizes();      // Carrega prêmios

    QuizQuestion* GetRandomQuestion();  // Sorteia uma pergunta
    QuizPrize* GetRandomPrize();        // Sorteia um prêmio

    std::vector<QuizConfigItem> vConfig;
    std::vector<QuizQuestion> vQuestions;
    std::vector<QuizPrize> vPrizes;
};

extern cQUIZSYSTEM cQuizSystem;