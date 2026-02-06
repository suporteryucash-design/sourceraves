#include "sinbaram/sinLinkHeader.h"
#include "cMixHandler.h"
#include "Database/Database.h"
#include <iostream>

using namespace std;

cMIX cMix;

void cMIX::LoadMix()
{
	std::shared_ptr<Database> db = Database::GetConnection(DATABASEID_cServer);

	mixcount = 0;
	ZeroMemory(&sCraftItem_Info, sizeof(sCRAFTITEM_INFO) * MAX_CRAFTITEM_INFO);

	if (db->Open())
	{
		if (db->Prepare("SELECT * FROM MixTable"))
		{
			if (db->Execute(false))
			{
				while (db->NextRow())
				{
					if (mixcount >= MAX_CRAFTITEM_INFO)
						break;

					char ItemCodes[16] = {};
					char sinAddTypes[32] = {};

					sCRAFTITEM_INFO* pCraftItem = &sCraftItem_Info[mixcount++];

					int index = 1;

					//db->GetData(pCraftItem->CraftName, 32, index, PARAMTYPE_String);

					index += 1;

					for (int i = 0; i < 11; i++)
					{
						ItemCodes[0] = 0;
						db->GetData(ItemCodes, 16, i + index, PARAMTYPE_String);

						if (!ItemCodes[0])
							break;

						pCraftItem->MainItemCode[i] = GetMainCodeByItemCode(ItemCodes);
					}

					index += 11;

					for (int i = 0; i < 19; i++)
					{
						db->GetData(&pCraftItem->AddItem[i], 4, i + index, PARAMTYPE_Integer);
					}

					index += 19;

					for (int i = 0; i < 8; i++)
					{
						sinAddTypes[0] = 0;
						db->GetData(sinAddTypes, 32, i + index, PARAMTYPE_String);

						if (!sinAddTypes[0])
							break;

						pCraftItem->PlusElementCode[i] = GetPlusElementCodeByAddCode(sinAddTypes);
					}

					index += 8;

					for (int i = 0; i < 8; i++)
					{
						db->GetData(&pCraftItem->AddElement[i], 4, i + index, PARAMTYPE_Float);
					}

					index += 8;

					for (int i = 0; i < 8; i++)
					{
						db->GetData(&pCraftItem->ElementKind[i], 4, i + index, PARAMTYPE_Integer);
					}

					index += 8;

					db->GetData(pCraftItem->Doc, 256, index, PARAMTYPE_String);
					for (int i = 0; i < lstrlen(pCraftItem->Doc); i++)
					{
						if (pCraftItem->Doc[i] == '\\')
							pCraftItem->Doc[i] = '\r';
					}

					index += 1;

					db->GetData(&pCraftItem->iMixType, 4, index, PARAMTYPE_Integer);
				}
			}
		}

		db->Close();
	}
}

void cMIX::SendMixToUser(rsPLAYINFO* lpPlayInfo)
{
	if (mixcount)
	{
		int sendcount = mixcount / 16;
		if (mixcount % 16)
			sendcount++;

		TRANS_MIXINFO TransMixInfo = {};

		TransMixInfo.size = sizeof(TRANS_MIXINFO);
		TransMixInfo.code = OpCode::OPCODE_MIXINFO;
		TransMixInfo.resetflag = true;

		for (int i = 0; i < sendcount; i++)
		{
			ZeroMemory(&TransMixInfo.sCraftItemInfoList, sizeof(sCRAFTITEM_INFO) * 16);
			memcpy(&TransMixInfo.sCraftItemInfoList, &sCraftItem_Info[i * 16], sizeof(sCRAFTITEM_INFO) * (i * 16 < 300 - 16 ? 16 : 300 - (i * 16)));
			TransMixInfo.index = i;
			lpPlayInfo->lpsmSock->Send((char*)&TransMixInfo, TransMixInfo.size, TRUE);
			TransMixInfo.resetflag = false;
		}
	}
}

DWORD cMIX::GetMainCodeByItemCode(char* mainCode)
{
	if (mainCode[0] == '0')
		return 0;

	if (strstr(mainCode, "WA"))
		return sinWA1;
	if (strstr(mainCode, "WC"))
		return sinWC1;
	if (strstr(mainCode, "WH"))
		return sinWH1;
	if (strstr(mainCode, "WM"))
		return sinWM1;
	if (strstr(mainCode, "WP"))
		return sinWP1;
	if (strstr(mainCode, "WS1"))
		return sinWS1;
	if (strstr(mainCode, "WS2"))
		return sinWS2;
	if (strstr(mainCode, "WT"))
		return sinWT1;
	if (strstr(mainCode, "DA1"))
		return sinDA1;
	if (strstr(mainCode, "DB"))
		return sinDB1;
	if (strstr(mainCode, "DG"))
		return sinDG1;
	if (strstr(mainCode, "DS"))
		return sinDS1;
	if (strstr(mainCode, "DA2"))
		return sinDA2;
	if (strstr(mainCode, "OA1"))
		return sinOA1;
	if (strstr(mainCode, "OA2"))
		return sinOA2;
	if (strstr(mainCode, "OM1"))
		return sinOM1;
	if (strstr(mainCode, "OR1"))
		return sinOR1;
	if (strstr(mainCode, "OR2"))
		return sinOR2;
	if (strstr(mainCode, "OE1"))
		return sinOE1;


	cout << "undefined ItemCode: " << mainCode << endl;

	return 0;
}

int cMIX::GetPlusElementCodeByAddCode(char* addCode)
{
	if (addCode[0] == '0')
		return 0;

	if (strstr(addCode, "SIN_ADD_FIRE"))
		return SIN_ADD_FIRE;
	if (strstr(addCode, "SIN_ADD_ICE"))
		return SIN_ADD_ICE;
	if (strstr(addCode, "SIN_ADD_LIGHTNING"))
		return SIN_ADD_LIGHTNING;
	if (strstr(addCode, "SIN_ADD_POISON"))
		return SIN_ADD_POISON;
	if (strstr(addCode, "SIN_ADD_BIO"))
		return SIN_ADD_BIO;
	if (strstr(addCode, "SIN_ADD_CRITICAL"))
		return SIN_ADD_CRITICAL;
	if (strstr(addCode, "SIN_ADD_ATTACK_RATE"))
		return SIN_ADD_ATTACK_RATE;
	if (strstr(addCode, "SIN_ADD_DAMAGE_MIN"))
		return SIN_ADD_DAMAGE_MIN;
	if (strstr(addCode, "SIN_ADD_DAMAGE_MAX"))
		return SIN_ADD_DAMAGE_MAX;
	if (strstr(addCode, "SIN_ADD_ATTACK_SPEED"))
		return SIN_ADD_ATTACK_SPEED;
	if (strstr(addCode, "SIN_ADD_ABSORB"))
		return SIN_ADD_ABSORB;
	if (strstr(addCode, "SIN_ADD_DEFENCE"))
		return SIN_ADD_DEFENCE;
	if (strstr(addCode, "SIN_ADD_BLOCK_RATE"))
		return SIN_ADD_BLOCK_RATE;
	if (strstr(addCode, "SIN_ADD_MOVE_SPEED"))
		return SIN_ADD_MOVE_SPEED;
	if (!lstrcmpi(addCode, "SIN_ADD_LIFE"))
		return SIN_ADD_LIFE;
	if (!lstrcmpi(addCode, "SIN_ADD_MANA"))
		return SIN_ADD_MANA;
	if (!lstrcmpi(addCode, "SIN_ADD_STAMINA"))
		return SIN_ADD_STAMINA;
	if (!lstrcmpi(addCode, "SIN_ADD_LIFEREGEN"))
		return SIN_ADD_LIFEREGEN;
	if (!lstrcmpi(addCode, "SIN_ADD_MANAREGEN"))
		return SIN_ADD_MANAREGEN;
	if (!lstrcmpi(addCode, "SIN_ADD_STAMINAREGEN"))
		return SIN_ADD_STAMINAREGEN;

	cout << "undefined SIN_ADD: " << addCode << endl;

	return 0;
}

