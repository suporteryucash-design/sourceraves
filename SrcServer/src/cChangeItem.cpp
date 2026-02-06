#include "sinbaram/sinLinkHeader.h"
#include "cChangeItem.h"
#include "Database/Database.h"
#include "Server/onserver.h"
#include "CoinShop.h"

extern int	rsRegist_ItemSecCode(rsPLAYINFO* lpPlayInfo, TRANS_ITEMINFO* lpTransItemInfo, int NewItem);
char* FormatString(char* fmt, ...);
extern int RecordLog(char* lpLogName, char* lpBuff);
sDEF_ITEMINFO* CreatItemChangeItem(rsPLAYINFO* lpPlayInfo, char* szCoed, int aging,/* char**/int mix, int perfeito)
{
	TRANS_ITEMINFO	TransItemInfo;
	psITEM psItem;
	int cnt;
	DWORD dwCode = 0;

	for (cnt = 0; cnt < MAX_ITEM; cnt++)
	{
		if (lstrcmpi(szCoed, sItem[cnt].LastCategory) == 0)
		{
			dwCode = sItem[cnt].CODE; break;
		}
	}

	for (cnt = 0; cnt < DefaultItemCount; cnt++)
	{
		if (DefaultItems[cnt].Item.CODE == dwCode && !DefaultItems[cnt].Item.UniqueItem)
		{
			if (perfeito == ITEM_KIND_PERFECT)
				CreateDefItemPerf(&psItem.ItemInfo, &DefaultItems[cnt], lpPlayInfo->smCharInfo.JOB_CODE);
			else
				CreateDefItem(&psItem.ItemInfo, &DefaultItems[cnt], lpPlayInfo->smCharInfo.JOB_CODE);

			if (aging > 9 && mix < 1)
				SetAgingItem(&psItem.ItemInfo, aging);
			else
				SetMixingItem(mix, &psItem.ItemInfo);

			if (lpPlayInfo->lpsmSock)
			{
				TransItemInfo.code = OpCode::OPCODE_PUTITEM;
				TransItemInfo.size = sizeof(TRANS_ITEMINFO);
				memcpy(&TransItemInfo.Item, &psItem.ItemInfo, sizeof(sITEMINFO));
				rsRegist_ItemSecCode(lpPlayInfo, &TransItemInfo, 1);
				lpPlayInfo->lpsmSock->Send((char*)&TransItemInfo, TransItemInfo.size, TRUE);
			}
			return &DefaultItems[cnt];
		}
	}

	return NULL;
}
extern int srSetItemFromCode(psITEM* lpsItem, char* szCoed);
extern int rsSendMessageBoxUser(rsPLAYINFO* lpPlayInfo, char* szText);
extern int PriceChangeItem;

void cChangeItem::SendOpenChangeItemWindow(rsPLAYINFO* lpPlayInfo)
{
	if (!lpPlayInfo->lpsmSock)
		return;

	PacketChangeItem sPacket;
	sPacket.size = sizeof(sPacket);
	sPacket.code = OpCode::OPCODE_OPEN_CHANGEITEM;
	sPacket.Coins = cCoinShop.GetPlayerCoin(lpPlayInfo);
	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);


}

void cChangeItem::HandlePacket(rsPLAYINFO* lpPlayInfo, PacketChangeItem* psPacket)
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	PacketChangeItem sPacket = {};

	sPacket.code = OpCode::OPCODE_GET_ITEM;
	sPacket.size = sizeof(sPacket);


	auto index = 1;
	psITEM psItem;
	char ItemCode[11][32];

	if (db->Open())
	{
		sPacket.Count = 0;

		for (int i = 1; i <= 11; i++)
			if (db->Prepare(FormatString("Select * From ChangeItem Where RecipeCode%d = ? ", i)))
			{
				db->BindInputParameter(psPacket->GetChangeItem.ItemCode, 1, PARAMTYPE_String);

				if (db->Execute())
				{
					for (int i = 0; i < 12; i++)
					{

						db->GetData(ItemCode[i], 32, index + i, PARAMTYPE_String);

						if (srSetItemFromCode(&psItem, ItemCode[i]) /*&& lstrcmpi(psPacket->GetChangeItem.ItemCode, ItemCode[i]) */&& strlen(ItemCode[i]) > 2)
							memcpy(&sPacket.InfoChangeItem[sPacket.Count++].ResultItem, &psItem.ItemInfo, sizeof(sITEMINFO));
					}
				}
			}



		db->Close();
	}

	memcpy(&InfoItem, &psPacket->GetChangeItem.vInfoItem, sizeof(sITEMINFO));

	lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);

}
extern int	rsSendServerChatMessageToUser(rsPLAYINFO* lpPlayInfo, int Color, char* msg, ...);

void cChangeItem::HandlePacket(rsPLAYINFO* lpPlayInfo, PacketCreateChangeItem* psPacket)
{
	PacketCreateChangeItem sPacket;
	sPacket.size = sizeof(sPacket);
	sPacket.code = OpCode::OPCODE_CHANGEITEM_ITEM;

	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	if (cCoinShop.GetPlayerCoin(lpPlayInfo) > PriceChangeItem)
	{
		CreatItemChangeItem(lpPlayInfo, psPacket->GetChangeItem.ItemCode, InfoItem.ItemAgingNum[0], InfoItem.iMixType, InfoItem.SpecialItemFlag[1]);
		sPacket.GetChangeItem.Sucesso = true;

		cCoinShop.AddPlayerCoin(lpPlayInfo, -PriceChangeItem);
		ZeroMemory(psPacket, sizeof(PacketCreateChangeItem));
		ZeroMemory(&InfoItem, sizeof(sITEMINFO));
		lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);

		RecordLog("ChangeItem", FormatString("Player: [%s] Trocou seu Item por [%s]", lpPlayInfo->getName().c_str(), psPacket->GetChangeItem.ItemCode));

	}
	else
	{
		sPacket.GetChangeItem.Sucesso = false;
		rsSendServerChatMessageToUser(lpPlayInfo, 3,"Coins insuFicientes!");
		lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
	}


}


