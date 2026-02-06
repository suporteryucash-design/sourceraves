#pragma once
#include "smPacket.h" 
#include "sinbaram/sinLinkHeader.h" 

class cRouletteHandler // <--- MUDANÇA: Agora é uma classe
{
public:
	static cRouletteHandler* getInstance(); // <--- Padrão Singleton

	// Funções públicas que serão chamadas de fora
	void Roul_Open(rsPLAYINFO* Player);
	void Roul_RecvRequest(rsPLAYINFO* Player, smTRANS_COMMAND* packet);

private:
	// Funções internas (ajudantes)
	void Roul_SendList(rsPLAYINFO* Player);
	void Roul_SendRandomItem(rsPLAYINFO* Player);
};

// Macro para facilitar a chamada (igual aos seus outros handlers)
#define ROULETTEHANDLER cRouletteHandler::getInstance()