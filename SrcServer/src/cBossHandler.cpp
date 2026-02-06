#include <iostream>
#include <vector>
#include <stdio.h> 

#include "sinbaram\\sinlinkheader.h"
#include "HoBaram\\HoLinkHeader.h"
#include "Database/Database.h"
#include "field.h"
#include "cBossHandler.h"
#include "Server/onserver.h"


void cBossHandler::Init()
{
	m_vBossInfo.clear();
	StartBoss = false;
	auto db = Database::GetConnection(DATABASEID_cServer);

	if (db->Open())
	{
		if (db->Prepare("SELECT * FROM EventBossConfig ORDER BY HourStart ASC"))
		{
			if (db->Execute())
			{
				m_vBossInfo.clear();

				sBossStart BossInfo;

				for (int i = 0; i < 50; i++)
				{
					ZeroMemory(&BossInfo, sizeof(sBossStart));

					db->GetData(&BossInfo.DayStart, 0, 1, PARAMTYPE_Integer);
					db->GetData(&BossInfo.HourStart, 0, 2, PARAMTYPE_Integer);
					db->GetData(&BossInfo.MinuteStart, 0, 3, PARAMTYPE_Integer);
					db->GetData(&BossInfo.HourAlertaBoss, 0, 4, PARAMTYPE_Integer);
					db->GetData(&BossInfo.MinuteAlertaBoss, 0, 5, PARAMTYPE_Integer);
					db->GetData(&BossInfo.Type, 0, 6, PARAMTYPE_Integer);
					m_vBossInfo.push_back(BossInfo);

					if (!db->NextRow())
						break;
				}
			}

		}




		if (db->Prepare("SELECT Field,BossX,BossY,BossZ,BossName,AuxMobs,MsgAlert5mBoss,MsgBoss,Type FROM EventBossStart ORDER BY Type ASC"))
		{

			if (db->Execute())
			{
				vecBoss.clear();

				sBossInfo boss;

				for (int i = 0; i < 100; i++)
				{
					ZeroMemory(&boss, sizeof(sBossInfo));


					sBossInfo boss;

					db->GetData(&boss.Field, 4, 1, PARAMTYPE_Integer);
					db->GetData(&boss.cord.x, 4, 2, PARAMTYPE_Integer);
					db->GetData(&boss.cord.y, 4, 3, PARAMTYPE_Integer);
					db->GetData(&boss.cord.z, 4, 4, PARAMTYPE_Integer);
					db->GetData(boss.Boss, 32, 5, PARAMTYPE_String);
					db->GetData(boss.AuxMobs, 32, 6, PARAMTYPE_String);
					db->GetData(boss.MsgStart5minBoss, 32, 7, PARAMTYPE_String);
					db->GetData(boss.MsgStartBoss, 32, 8, PARAMTYPE_String);
					db->GetData(&boss.Type, 4, 9, PARAMTYPE_Integer);

					vecBoss.push_back(boss);

					if (!db->NextRow())
						break;

				}
			}
		}

		db->Close();
	}


}


extern int rsSendMessageAll(char* szText, DWORD dwColor);
extern char* FormatString(char* fmt, ...);
extern const char* szMapasList[50];

extern smCHAR* OpenMonsterFromName(char* szName, int x, int y, int z, rsPLAYINFO* lpPlayInfo = 0);
void cBossHandler::Main()
{

	SYSTEMTIME  st;
	GetLocalTime(&st);

	if (!m_vBossInfo.empty())
	{
		for (unsigned i = 0; i < m_vBossInfo.size(); i++)
		{

			//Avisa 5 minutos antes
			if ((st.wDayOfWeek == m_vBossInfo[i].DayStart || m_vBossInfo[i].DayStart == -1) && st.wHour == m_vBossInfo[i].HourAlertaBoss && st.wMinute == m_vBossInfo[i].MinuteAlertaBoss && !StartBoss)
			{

				TypeEvent = m_vBossInfo[i].Type;

				//para enviar as msg qual boss nascera.
				for (auto Boss : vecBoss)
				{
					if (Boss.Type == TypeEvent)
					{
						if (Boss.MsgStart5minBoss[0])
							rsSendMessageAll(Boss.MsgStart5minBoss, 17);
					}
				}

				StartBoss = true;
				break;
			}

			// Nasce os boss e os mobs auxiliar
			if ((st.wDayOfWeek == m_vBossInfo[i].DayStart || m_vBossInfo[i].DayStart == -1) &&
				st.wHour == m_vBossInfo[i].HourStart && st.wMinute == m_vBossInfo[i].MinuteStart && StartBoss)
			{

				for (auto Boss : vecBoss)
				{
					if (Boss.Type == TypeEvent)
					{
						//Verifica se Declarou o Boss no Sql.
						if (Boss.Boss[0])
							OpenMonsterFromName(Boss.Boss, Boss.cord.x * fONE, Boss.cord.y * fONE, Boss.cord.z * fONE);

						//Verifica se Declarou os Mobs no Sql.
						if (Boss.AuxMobs[0])
						{
							//Cria os 5 auxiliar monstro do boss.
							for (int j = 0; j < 5; j++)
							{
								int x = (Boss.cord.x + ((rand() % 100) + 50));
								int z = (Boss.cord.z + ((rand() % 100) + 50));
								int y = Boss.cord.y;

								OpenMonsterFromName(Boss.AuxMobs, x * fONE, y * fONE, z * fONE);
							}
						}

						//Verifica se Declarou msg no sql
						if (Boss.MsgStartBoss[0])
							rsSendMessageAll(Boss.MsgStartBoss, 17);

					}

				}



				StartBoss = false;
				break;

			}
		}
	}
}




