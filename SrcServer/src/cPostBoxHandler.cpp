#include "sinbaram/sinLinkHeader.h"
#include "Database/Database.h"
#include "cPostBoxHandler.h"
#include "cDistribuidorHandler.h"
#include "Server/onserver.h"

void SendMessageEvent2(rsPLAYINFO* lpPlayInfo, char* Message)
{
	TRANS_CHATMESSAGE sPacket;
	sPacket.code = OpCode::OPCODE_MESSAGEBOX;
	lstrcpy(sPacket.szMessage, Message);
	sPacket.size = lstrlen(sPacket.szMessage) + 32;
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}

cPostBoxHandler* pcPostBoxHandler = nullptr;

extern char* FormatString(char* fmt, ...);
extern int SendQuickMessage2(rsPLAYINFO *lpPlayInfo, char *szMessage);
extern int RecordLog(char* lpLogName, char *lpBuff);
int	rsSaveAgingItemToHDD(sITEMINFO* lpItem);
cPostBoxHandler * cPostBoxHandler::getInstance()
{
	if (!pcPostBoxHandler)
		pcPostBoxHandler = new cPostBoxHandler();
	return pcPostBoxHandler;
}

void cPostBoxHandler::HandlePacket(rsPLAYINFO * lpPlayInfo, PacketPostBox* psPacket)
{
	if (psPacket->Tamanho > 15)
	{
		SendMessageEvent2(lpPlayInfo, "Maximo 15 Caracteres");
		return;
	}
	else if (psPacket->Tamanho < 2)
	{
		SendMessageEvent2(lpPlayInfo, "Minimo 2 Caractres");
		return;
	}
	else if (!checkDataServer(psPacket->NickName))
	{
		SendMessageEvent2(lpPlayInfo, "Nick Não Existente!");
		return;
	}

	char buff[255] = { 0 };
	wsprintf(buff, "%d@%d", psPacket->Head, psPacket->ChkSum);

	DWORD dwCode = psPacket->Code;

	bool NoPermition = (dwCode&sinITEM_MASK2) == sinPM1 || (dwCode&sinITEM_MASK2) == sinPL1 || (dwCode&sinITEM_MASK2) == sinPS1 ||
		(dwCode&sinITEM_MASK2) == sinQT1 || (dwCode&sinITEM_MASK2) == sinSP1 || (dwCode&sinITEM_MASK2) == sinQW1 ||
		(dwCode&sinITEM_MASK2) == sinGF1 || (dwCode&sinITEM_MASK2) == sinSD2 ||
		(dwCode&sinITEM_MASK2) == sinMA1 || (dwCode&sinITEM_MASK2) == sinMA2  || (dwCode&sinITEM_MASK2) == sinSK1 ||
		(dwCode & sinITEM_MASK2) == sinSK2 || (dwCode & sinITEM_MASK2) == sinSK3 || (dwCode & sinITEM_MASK2) == sinSK4 ? true : false;


	DISTRIBUIDORHANDLER->InsertDistribuidor(psPacket->NickName, NoPermition ? psPacket->ItemCode : buff, 1, 7);
	RecordLog("DistribuidorPost", FormatString("O player [ %s ] enviou o item ( [ %s ] - @%d@%d) para o player [ %s ]", lpPlayInfo->getName().c_str(), psPacket->ItemName, psPacket->Head, psPacket->ChkSum, psPacket->NickName));


	FILE* ifs = fopen(FormatString("LogItemData\\%d@%d.itm", psPacket->Head, psPacket->ChkSum), "r");
	if (!ifs) rsSaveAgingItemToHDD(&psPacket->pbItem.sItemInfo);


	TRANS_CHATMESSAGE TransChatMessage;
	wsprintf(TransChatMessage.szMessage, FormatString("Você enviou o item [%s] para o player [%s] com sucesso!", psPacket->ItemName, psPacket->NickName));
	TransChatMessage.code = OPCODE_WHISPERMESSAGE;
	TransChatMessage.size = 32 + lstrlen(TransChatMessage.szMessage);
	TransChatMessage.dwIP = 3;
	TransChatMessage.dwObjectSerial = 0;
	lpPlayInfo->lpsmSock->Send((char*)&TransChatMessage, TransChatMessage.size, TRUE);

}


void cPostBoxHandler::SendOpenPostBox(rsPLAYINFO * lpPlayInfo)
{
	if (!lpPlayInfo || !lpPlayInfo->lpsmSock)
		return;

	smTRANS_COMMAND sPacket;
	sPacket.code = OpCode::OPCODE_OPEN_POSTBOX;
	sPacket.size = sizeof(smTRANS_COMMAND);
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
}

void cPostBoxHandler::GetPostBox(rsPLAYINFO * lpPlayInfo, PacketPostBox* psPacket)
{
	smTRANS_COMMAND smTransCommand = {};
	char NickPlayer[32];  lstrcpy(NickPlayer, lpPlayInfo->getName().c_str());

	if (!checkDataServer(psPacket->NickName))
	{
		IsTrue = 0;
		SendMessageEvent2(lpPlayInfo, "NickName Não Existente!");
	}
	else if (NickPlayer == psPacket->NickName)
	{
		IsTrue = 0;
		SendMessageEvent2(lpPlayInfo, "Você não pode enviar item para si mesmo");
	}
	else
	{
		IsTrue = 1;
		SendMessageEvent2(lpPlayInfo, "NickName Permitido!");
	}

	smTransCommand.size = sizeof(smTRANS_COMMAND);
	smTransCommand.code = OpCode::OPCODE_GET_POSTBOX;
	smTransCommand.WParam = IsTrue;
	lpPlayInfo->lpsmSock->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
}