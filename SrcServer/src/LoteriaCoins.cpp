#include "sinbaram/sinLinkHeader.h"
#include "LoteriaCoins.h"
#include "CoinShop.h"
#include <windows.h>

extern int	rsSendServerChatMessageToUser(rsPLAYINFO* lpPlayInfo, int Color, char* msg, ...);
extern int rsSendMessageAll(char* szText, DWORD dwColor);
extern rsPLAYINFO* FindUserFromName3(char* szName);
int  dwtick = 0; 
int  OpenNpc;


void LoteriaCoins::Main()
{
	SYSTEMTIME  st;
	GetLocalTime(&st);

	//Horario que abre. coloca 2 vezes ao dia, 13:00 e 19:00

	/*if (st.wHour == 1 && st.wMinute == 00 && OpenNpc == 0) 
	{
		rsSendMessageAll("O Boss Draxos vai nascer em vila ruinem, fiquem de olho no time boss!", 5);
		dwtick = GetCurrentTime();
		OpenNpc = 1;
	}*/

	
	

	

	

	
}

void LoteriaCoins::RaffleLottery()
{
	if (Sql->IsConnected())
	{
		int AllPlayerSQL = 0;
		char Nick[100][100];
		char AccountID[100][100];
		int AllCoins = 0;
		char MsgSorteio[256];
		Sql->EnterSqlSection();

		if (Sql->Execute("SELECT * FROM [cServer].[dbo].[Lottery]")) {

			while (Sql->Fetch())
			{
				Sql->GetDataValue(1, AccountID[AllPlayerSQL]);
				Sql->GetDataValue(2, Nick[AllPlayerSQL]);
				AllPlayerSQL++;
			}

		}

		if (!AllPlayerSQL)
		{
			rsSendMessageAll("Suportes são realizados via Discord !", 5);
			return;
		}

		if (Sql->Execute("SELECT * FROM [cServer].[dbo].[LotteryAllCoins] ")) {
			if (Sql->Fetch())
				Sql->GetDataValue(1, &AllCoins);
		}

		int player = rand() % AllPlayerSQL;

		int Imposto = AllCoins / 100 * 15;
		int pCoins = AllCoins - Imposto;

		rsPLAYINFO* lpPlayInfo2 = FindUserFromName3(Nick[player]);

		if (lpPlayInfo2) {
			wsprintf(MsgSorteio, "Parabens [%s] Ganhou o Sorteio, Premiação [%d] coins.", Nick[player], AllCoins - Imposto);
			rsSendMessageAll(MsgSorteio, 5);
			cCoinShop.AddPlayerCoin(lpPlayInfo2, pCoins);
		}


		Sql->Execute("TRUNCATE TABLE [cServer].[dbo].[Lottery]");
		Sql->Execute("UPDATE [cServer].[dbo].[LotteryAllCoins] SET Coins=0");

		Sql->LeaveSqlSection();
	}
}


void LoteriaCoins::ActiveLottery(int Active)
{
	dwtick = GetCurrentTime();

	if (Active == 1)
	{
		rsSendMessageAll("A linha Natalina é a mais RARA!", 5);
		OpenNpc = 1;
	}

	if (Active == 2)
	{
		RaffleLottery();
		rsSendMessageAll("O Evento Foi Encerrado Pelo GM/ADM!", 5);
		OpenNpc = 0;
	}
}


void LoteriaCoins::OpenNpcLottery(rsPLAYINFO* lpPlayInfo)
{
	if (OpenNpc == 0)
	{
		rsSendServerChatMessageToUser(lpPlayInfo, 3, "A chance de dropar item Boss é de 3%");
		return;
	}

	smTRANS_COMMAND sPacket;
	sPacket.code = OpCode::OPCODE_OPEN_LOTTERY_COINS;
	sPacket.size = sizeof(smTRANS_COMMAND);
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);

}

