#include <iostream>
#include <vector>
#include <stdio.h> 

#include "sinbaram\\sinlinkheader.h"
#include "HoBaram\\HoLinkHeader.h"
#include "Database/Database.h"
#include "field.h"
#include "cEventMonsterHandler.h"
#include "Server/onserver.h"

void cEventMonsterHandler::Init()
{
	m_vEventMonsterInfo.clear();

	auto db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{
		if (db->Prepare("SELECT * FROM EventMonster ORDER BY HourStart ASC"))
		{
			if (db->Execute())
			{
				m_vEventMonsterInfo.clear();

				sEventMonsterInfo EvenInfo;

				for (int i = 0; i < 10; i++)
				{
					ZeroMemory(&EvenInfo, sizeof(sEventMonsterInfo));

					db->GetData(&EvenInfo.HourStart, 0, 1, PARAMTYPE_Integer);
					db->GetData(&EvenInfo.MinuteStart, 0, 2, PARAMTYPE_Integer);
					db->GetData(&EvenInfo.Field, 0, 3, PARAMTYPE_Integer);
					db->GetData(EvenInfo.Monster, 32, 4, PARAMTYPE_String);
					db->GetData(&EvenInfo.Quantidade, 0, 5, PARAMTYPE_Integer);
					db->GetData(&EvenInfo.Duration, 32, 6, PARAMTYPE_Integer);
					db->GetData(EvenInfo.MsgEvent, 256, 7, PARAMTYPE_String);

					m_vEventMonsterInfo.push_back(EvenInfo);

					if (!db->NextRow())
						break;
				}
			}
		}

		db->Close();
	}
}

extern int rsSendMessageAll(char* szText, DWORD dwColor);
extern smCHAR_INFO chrMonsterList[1000];
extern int chrMonsterCnt;

void cEventMonsterHandler::Main()
{
	SYSTEMTIME  st;
	GetLocalTime(&st);
	STG_AREA* lpStgArea;

	if (!m_vEventMonsterInfo.empty())
	{
		for (unsigned i = 0; i < m_vEventMonsterInfo.size(); i++)
		{
			if (st.wHour == m_vEventMonsterInfo[i].HourStart && st.wMinute == m_vEventMonsterInfo[i].MinuteStart)
			{
				lpStgArea = &StageArea[m_vEventMonsterInfo[i].Field];
				if (lpStgArea->Event_dwMonsterTime < dwPlayServTime)
				{

					if (lpStgArea)
					{

						lpStgArea->Event_lpChrMonster = 0;
						lpStgArea->Event_dwMonsterTime = 0;
						lpStgArea->Event_MonsterPercentage = 0;

						for (int cnt = 0; cnt < chrMonsterCnt; cnt++)
						{
							if (lstrcmp(chrMonsterList[cnt].szName, m_vEventMonsterInfo[i].Monster) == 0)
							{
								lpStgArea->Event_lpChrMonster = &chrMonsterList[cnt];
								break;
							}
						}

						if (!lpStgArea->Event_lpChrMonster)
							return;

						lpStgArea->Event_dwMonsterTime = dwPlayServTime + (m_vEventMonsterInfo[i].Duration > 60 ? 60 : m_vEventMonsterInfo[i].Duration * 1000 * 60);//quantidade de tempo evento
						lpStgArea->Event_MonsterPercentage = m_vEventMonsterInfo[i].Quantidade > 1000 ? 1000 : m_vEventMonsterInfo[i].Quantidade; //1000 = 100% 500 = 50%

						if (m_vEventMonsterInfo[i].MsgEvent[0])
							rsSendMessageAll(m_vEventMonsterInfo[i].MsgEvent, 3);
						break;
					}
				}
			}
		}
	}
}
