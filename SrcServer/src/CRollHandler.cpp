#include "sinbaram/sinLinkHeader.h"
#include "field.h"
#include "Server\onserver.h"
#include "CRollHandler.h"
#include <iostream>
using namespace std;

extern unordered_map<DWORD, map<DWORD, DWORD>> DamageList;
extern rsPLAYINFO* FindUserFromCode(DWORD dwUserCode);
extern int rsPutItem2(rsPLAYINFO* lpPlayInfo, sITEMINFO* lpItem);

CRollHandler cRollHandler;

CRollHandler* CRollHandler::getInstance()
{
	return &cRollHandler;
}

//void CRollHandler::Load()
//{
//	SQLConnection * db = SQLCONNECTION(DATABASEID_ServerDB);
//
//	bCanRoll.clear();
//
//	if (db->Open())
//	{
//		if (db->Prepare("SELECT ItemCode FROM RollList"))
//		{
//			if (db->Execute(false))
//			{
//				while (db->NextRow())
//				{
//					char ItemCode[32];
//					db->GetData(ItemCode, 32, 1, PARAMTYPE_String);
//
//					for (int cnt = 0; cnt < MAX_ITEM; cnt++)
//					{
//						if (!lstrcmpi(sItem[cnt].LastCategory, ItemCode))
//						{
//							ItemProperties prop;
//							prop.bActive = true;
//							bCanRoll[sItem[cnt].CODE] = prop;
//							break;
//						}
//					}
//				}
//			}
//		}
//		db->Close();
//	}
//}

bool CRollHandler::IsBoss(smCHAR* lpChar)
{
	if (//lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_BABEL ||
		lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_CHAOSCARA ||
		//lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_DEATHKNIGHT ||
		//lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_MOKOVA ||
		lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_KELVEZU ||
		lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_S_MUNDO ||
		//lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_S_MIDRANDA ||
		lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_S_DRAXOS ||
		//lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_S_TULLA ||
		lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_S_ALDRITCH||
		lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_S_GREEDY) 
		//lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_S_DEVILSHY ||
		//lpChar->smCharInfo.dwCharSoundCode == snCHAR_SOUND_MOKOVA)
		return true;

	return false;
}

DWORD dwMainDelay = 0;

void CRollHandler::Main()
{
	if (dwMainDelay + 100 < GetCurrentTime())
	{
		dwMainDelay = GetCurrentTime();

		for (auto it = vRollInfo.begin(); it != vRollInfo.end(); it++)
		{
			auto& sInfo = (*it);

			if (sInfo.dwStartTime + 8000 > GetCurrentTime())
			{
				PacketRollInfo sPacket = {};
				sPacket.code = OpCode::OPCODE_ROLL_INFO;
				sPacket.size = sizeof(sPacket);
				sPacket.RollID = sInfo.RollID;

				int cnt = 0;
				for (auto sItem : sInfo.vItems)
				{
					auto prop = bCanRoll[sItem.psItem.ItemInfo.CODE];
					memcpy(&sPacket.rItem[cnt].sItemInfo, &sItem.psItem.ItemInfo, sizeof(sITEMINFO));

					for (int i = 0; i < sItem.vPlayers.size(); i++)
					{
						memcpy(&sPacket.rItem[cnt].PlayerInfo[i], &sItem.vPlayers[i], sizeof(RollPlayer));
					}
					cnt++;
					if (cnt >= 6)
						break;
				}

				sPacket.iCount = cnt;
				sPacket.dwRemainTime = (sInfo.dwStartTime + 8000) - GetCurrentTime();

				for (auto player : sInfo.vSerials)
				{
					rsPLAYINFO* lpPlayInfo = FindUserFromCode(player.first);
					if (lpPlayInfo)
						lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, true);
				}
			}
			else
			{
				EndRoll(&sInfo);
				vRollInfo.erase(it);
				it--;
			}
		}
	}
}

void CRollHandler::CreateRoll(smCHAR* lpChar, vector<psITEM> vpsItems, int x, int y, int z, STG_AREA* lpStgArea)
{
	vector<pair<DWORD, DWORD>> Damages;

	for (auto val : DamageList[lpChar->dwObjectSerial])
		Damages.push_back({ val.first, val.second });

	sort(Damages.begin(), Damages.end(), [](auto a, auto b) { return a.second > b.second; });

	RollInfo sInfo;
	sInfo.RollID = lpChar->dwObjectSerial;

	for (auto Item : vpsItems)
	{
		RollItem sItem;
		sItem.psItem = Item;
		for (auto damage : Damages)
		{
			rsPLAYINFO* lpPlayInfo = FindUserFromCode(damage.first);
			if (lpPlayInfo)
			{
				RollPlayer sPlayer;
				lstrcpy(sPlayer.PlayerName, lpPlayInfo->smCharInfo.szName);
				sPlayer.dwObjectSerial = damage.first;
				sPlayer.PlayerDamage = damage.second;
				sPlayer.iRoll = 0;
				sPlayer.iReroll = 0;
				sItem.vPlayers.push_back(sPlayer);

				sInfo.vSerials[sPlayer.dwObjectSerial] = true;
			}

			if (sItem.vPlayers.size() >= 10)
				break;
		}

		sInfo.vItems.push_back(sItem);
		if (sInfo.vItems.size() >= 6)
			break;
	}

	sInfo.dwStartTime = GetCurrentTime();
	sInfo.lpStgArea = lpStgArea;
	sInfo.x = x;
	sInfo.y = y;
	sInfo.z = z;
	vRollInfo.push_back(sInfo);
}

extern int RecordLog(char* lpLogName, char* lpBuff);

void CRollHandler::EndRoll(RollInfo* pInfo)
{
	for (auto& Item : pInfo->vItems)
	{
		if (Item.bRolled)
		{
			sort(Item.vPlayers.begin(), Item.vPlayers.end(), [](auto a, auto b) { return a.iRoll > b.iRoll; });

			for (auto Player : Item.vPlayers)
			{
				rsPLAYINFO* lpPlayInfo = FindUserFromCode(Player.dwObjectSerial);
				if (lpPlayInfo)
				{
					char buff[255];
					wsprintf(buff, "Name:( %s ) Level( %d ) Item( %s ) Code( %d ) Unique Number( %d %d ) Spec Code( %d )",
						lpPlayInfo->smCharInfo.szName, lpPlayInfo->smCharInfo.Level,
						Item.psItem.ItemInfo.ItemName,
						Item.psItem.ItemInfo.CODE,
						Item.psItem.ItemInfo.ItemHeader.Head,
						Item.psItem.ItemInfo.ItemHeader.dwChkSum,
						Item.psItem.ItemInfo.JobCodeMask);
					RecordLog("ROLL", buff);
					rsPutItem2(lpPlayInfo, &Item.psItem.ItemInfo);
					break;
				}
			}
		}
		else
		{
			auto lpStgItem = pInfo->lpStgArea->AddItem(&Item.psItem, pInfo->x, pInfo->y, pInfo->z, TRUE);
			if (lpStgItem)
			{
				pInfo->lpStgArea->SendStgItemToNearUsers(lpStgItem);
				lpStgItem->dwCreateTime += 2000;
			}
		}
	}

	smTRANS_COMMAND sPacket;
	sPacket.size = sizeof(smTRANS_COMMAND);
	sPacket.code = OpCode::OPCODE_ROLL_END;
	sPacket.WParam = pInfo->RollID;

	for (auto Serial : pInfo->vSerials)
	{
		rsPLAYINFO* lpPlayInfo = FindUserFromCode(Serial.first);
		if (lpPlayInfo)
			lpPlayInfo->lpsmSock->Send((char*)&sPacket, sPacket.size, TRUE);
	}
}

void CRollHandler::HandlePacket(rsPLAYINFO* lpPlayInfo, PacketRoll* psPacket)
{
	for (auto& sInfo : vRollInfo)
	{
		if (sInfo.RollID == psPacket->RollID)
		{
			if (sInfo.vSerials[lpPlayInfo->dwObjectSerial])
			{
				if (psPacket->iItem > 0 && psPacket->iItem <= sInfo.vItems.size())
				{
					auto& Item = sInfo.vItems[psPacket->iItem - 1];
					for (auto& player : Item.vPlayers)
					{
						if (player.dwObjectSerial == lpPlayInfo->dwObjectSerial)
						{
							if (!player.iRoll)
							{
								player.iRoll = psPacket->iChoice == 1 ? rand() % 100 + 1 : -1;
								player.iReroll++;
							}

							if (player.iRoll > 0)
								Item.bRolled = true;
							break;
						}
					}
				}
			}
			break;
		}
	}
}
