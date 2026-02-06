#include "sinbaram\\sinlinkheader.h"
#include "FontImage.h"
#include "field.h"


void Battle::Init()
{
	cImages[0] = CreateTextureMaterial("game\\images\\Battle\\window.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[1] = CreateTextureMaterial("game\\images\\Battle\\button.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[2] = CreateTextureMaterial("game\\images\\Battle\\close.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[3] = CreateTextureMaterial("game\\images\\Battle\\button_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[4] = CreateTextureMaterial("game\\images\\Battle\\header.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[5] = CreateTextureMaterial("game\\images\\Battle\\header_event.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	//Hp Boss
	cImages[6] = CreateTextureMaterial("game\\images\\Battle\\life.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	cImages[7] = CreateTextureMaterial("game\\images\\Battle\\life_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	LifePercent = 0;
	IsBoss = false;
}

void Battle::DrawImage(int Mat, int x, int y, int w, int h)
{
	HoDrawTexImage(Mat, x, y, w, h, w, h, 255);
}

void Battle::Draw()
{
	if (IsBoss && NowHP > 0)
	{
		char szBuff[256];
		dsDrawTexImage(cImages[6], WinSizeX / 2 - 237, 30, 474, 58, 255);
		dsDrawTexImage(cImages[7], WinSizeX / 2 - 191, 52, int((386.f / 100.f)*(float)LifePercent), 16, 255);
		wsprintf(szBuff, "%d%s", (int)LifePercent,"%");
		SetFontTextColor(RGB(255, 255, 255));
		SIZE size;
		GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
		dsTextLineOut(WinSizeX / 2 - 237 + 237 - size.cx / 2, 51, szBuff, lstrlen(szBuff));
	}

	if (fOpen)
	{
		char szBuff[256];
		int WinX = 85, WinY = 65;
		DrawImage(cImages[0], WinX, WinY, 317, 363);

		DrawImage(cImages[3], WinX + 116, WinY + 330, 81, 31);
		if (MouseAction(WinX + 116, WinY + 328, 81, 31))
			DrawImage(cImages[1], WinX + 116, WinY + 330, 81, 31);
		//if (MouseAction(WinX + 298, WinY + 7, 12, 12))
		DrawImage(cImages[2], WinX + 290, WinY + 7, 12, 12);

		DrawImage(cImages[4], WinX + 69, WinY-10, 182, 33);
		DrawImage(cImages[5], WinX + 137, WinY-1, 47, 14);

		SIZE size, size2;
		//FontType = 2;
		//SetFontOpacity(205);
		SetFontTextColor(RGB(255, 255, 255));
		if (EventBattleArena == 0 || EventBattleArena == 2)
			lstrcpy(szBuff, "");
		if (EventBattleArena == 3)
			lstrcpy(szBuff, "Hell's Gate");
		GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
		dsTextLineOut(WinX + (158 - size.cx / 2), WinY + 15, szBuff, strlen(szBuff));
		SetFontTextColor(RGB(255, 255, 255));

		if (EventBattleArena == 0 || EventBattleArena == 2)
		{
			FontType = 0;
			wsprintf(szBuff, "Olá %s", lpCurPlayer->smCharInfo.szName);
			GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
			dsTextLineOut(WinX + (158 - size.cx / 2), WinY + 130, szBuff, strlen(szBuff));
			lstrcpy(szBuff, "não temos nenhum evento disponível");
			GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
			dsTextLineOut(WinX + (158 - size.cx / 2), WinY + 150, szBuff, strlen(szBuff));
			lstrcpy(szBuff, "no momento, confira os horários abaixo:");
			GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
			dsTextLineOut(WinX + (158 - size.cx / 2), WinY + 165, szBuff, strlen(szBuff));
			FontType = 1;
			lstrcpy(szBuff, "19:00: Hell's Gate");
			GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
			lstrcpy(szBuff, "19:00:");
			SetFontTextColor(RGB(255, 255, 255));
			GetFontTextExtentPoint(szBuff, strlen(szBuff), &size2);
			dsTextLineOut(WinX + (158 - size.cx / 2), WinY + 200, szBuff, strlen(szBuff));
			lstrcpy(szBuff, " Hell's Gate");
			SetFontTextColor(RGB(0, 240, 255));
			dsTextLineOut(WinX + (158 - size.cx / 2) + size2.cx, WinY + 200, szBuff, strlen(szBuff));
			FontType = 0;
		}
	}
}

bool Battle::MouseAction(int x, int y, int w, int h)
{
	if (pRealCursorPos.x > x && pRealCursorPos.x < x + w && pRealCursorPos.y > y && pRealCursorPos.y < y + h)
		return TRUE;

	return FALSE;
}

void Battle::Button(int x, int y)
{
	if (fOpen)
	{
		int WinX = 85, WinY = 65;
		if (MouseAction(WinX + 290, WinY + 7, 12, 12))
			Close();

		if (EventBattleArena == 3){
			if (MouseAction(WinX + 74, WinY + 321, 172, 36))
				cMessageBox.ShowMessage3(MESSAGE_BATTLE_ARENA, "");
		} else if (EventBattleArena == 5) {
			AddChatBuff("> O Evento já começou", 10);
		}

	}
}


void Battle::Tempo()
{
	unsigned int stage = StageField[lpCurPlayer->OnStageField]->FieldCode;

	if (EventBattleArena == 3 && stage == 62)
	{
		int WinX = (WinSizeX / 2) - 100;
		int WinY = 8;

		DrawFontImage("Aguardando jogadores...", WinX, WinY + 32, D3DCOLOR_RGBA(80, 160, 255, 255), 0.7f);
	}

	if (EventBattleArena == 5 && stage == 62)
	{
		char szBuff[255];
		int WinX = (WinSizeX / 2) - 100;
		int WinY = 8;

		//UINT hour = ((EventBattleArena / 60) / 60);
		UINT Minutes = (EventBattleArenaTime / 60) % 60;
		UINT Seconds = EventBattleArenaTime % 60;
		wsprintf(szBuff, "Tempo restante: %02d:%02d", Minutes, Seconds);
		DrawFontImage(szBuff, WinX, WinY + 2, D3DCOLOR_RGBA(80, 160, 255, 255), 0.7f);

	}
}
