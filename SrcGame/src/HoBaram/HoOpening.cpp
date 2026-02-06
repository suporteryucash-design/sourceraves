
#include "sinbaram\\SinLinkHeader.h"
#include "..\\HoBaram\\HoLinkHeader.h"
#include "..\\smreg.h"
#include "..\\HoBaram\\HoTextFile.h"
#include "..\\HoBaram\\HoMinMax.h"
#include "..\\HoBaram\\HoNewParticle.h"
#include "..\\HoBaram\\HoNewParticleMgr.h"
#include "Language\\language.h"
#include "..\\CAutoCamera.h"
#include "Font\Font.h"
#include "Settings\Settings.h"
#include "Settings\UI.h"
#include "File\File.h"
#include "Login\Login.h"
#include "cSettingsWindow.h"

extern int			iSettingsBg;
extern int			iSettingsButton[2];
extern int			iSettingsRelog;
extern int			iSettingsSave;
extern int			iSettingsCheckBox[2];

char	UserAccount[ACCOUNT_SIZE];
char	UserPassword[PASSWORD_SIZE];

HoOpening::HoOpening()
{
	//Stage = NULL;

	LogoBlendValue = 0;
	LoginBlendValue = 0;

	Load();
	StartConnectServerFlag = FALSE;
	WorkState = STATE_OPENING;

	MidY = (600 / 2);
	SetWindowText(hTextWnd, NULL);

	ZeroMemory(UserAccount, sizeof(UserAccount));
	ZeroMemory(UserPassword, sizeof(UserPassword));

	MouseDownServerIndex = -1;
}

HoOpening::~HoOpening()
{
	Close();
}

int HoOpening::Init()
{
	GameErrorValue = -1;
	ConnectErrorCount = 0;
	FocusWndFlag = FALSE;
	SetWindowText(hTextWnd, "");
	SendMessage(hTextWnd, EM_SETLIMITTEXT, 31, 0);

	LoginInputState = 0;
	ConnectError = ERROR_NONE;
	ServerWaitTimeCount = 0;
	StartQuitFlag = FALSE;

	WorkState = STATE_OPENING;
	StartConnectServerFlag = FALSE;
	ConnectServerSucessFlag = FALSE;

	FadeCurrentState = FADE_OUT;
	FadeNextState = FADE_OUT;

	LogoBlendValue = 0;
	LoginBlendValue = 0;
	ServerSelectBlendValue = 0;

	MidX = WinSizeX / 2;
	MidY = WinSizeY / 2;

	smRender.SMMULT_PERSPECTIVE_HEIGHT = RENDCLIP_WIDE_MULT_PERSPECTIVE_HEIGHT;

	SetWindowText(hTextWnd, NULL);

	ZeroMemory(UserAccount, sizeof(UserAccount));
	ZeroMemory(UserPassword, sizeof(UserPassword));

	SetFade();

	StopBGM();
	OpenBGM("game\\GUI\\Opening\\Login\\UI\\Intro.wav");
	PlayBGM();

	SetVolumeBGM(OpeningBgmVolume);

	std::string id;

	try
	{
		File file("game.ini");

		id = file.readString("Game", "LastAccount");
	}
	catch (FileException &e)
	{
		char buffer[100] = { 0 };
		strcpy_s(buffer, sizeof(buffer), e.what());
		Log::getInstance()->output(LOG_GAME, buffer);
	}

	if (!id.empty())
	{
		memset(UserAccount, 0, sizeof(UserAccount));
		memcpy(UserAccount, id.c_str(), id.size());
		LoginInputState = 1;
	}

	CurrentWorkState = STATE_OPENING;
	NextWorkState = STATE_OPENING;
	MouseDownServerIndex = -1;
	MouseDownFlag = FALSE;

	m_AddWidth = (SETTINGSHANDLER->getWidth() - 800) / 2;
	m_AddHeight = (SETTINGSHANDLER->getHeight() - 600) / 2;

	startLogoX = 100 + m_AddWidth;
	startLogoY = 63 + m_AddHeight;
	startLogoAddX = 32;
	startAccountAddX = 230;
	startAccountAddY = 280;

	return TRUE;
}


extern void ReadTexSettings();


char ratio[4] = { 0 };

int HoOpening::Load()
{
	iWindowID = CreateTextureMaterial("game\\GUI\\Opening\\Login\\UI\\window.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	iInputID = CreateTextureMaterial("game\\GUI\\Opening\\Login\\UI\\input.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	iBtnLogin[0] = CreateTextureMaterial("game\\GUI\\Opening\\Login\\UI\\btnlogin.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	iBtnLogin[1] = CreateTextureMaterial("game\\GUI\\Opening\\Login\\UI\\btnlogin_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	iBtnExit[0] = CreateTextureMaterial("game\\GUI\\Opening\\Login\\UI\\btnexit.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	iBtnExit[1] = CreateTextureMaterial("game\\GUI\\Opening\\Login\\UI\\btnexit_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Back = CreateTextureMaterial("game\\GUI\\Opening\\Login\\UI\\background.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	SelectSV = CreateTextureMaterial("game\\GUI\\Opening\\Login\\UI\\selectserver.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	Message.Init();
	MessageBox.Init();

	ReadTexSettings();
	ReadTextures();

	return TRUE;
}

BOOL bIsWidescreen = FALSE;

void HoOpening::resize()
{
	MidX = SETTINGSHANDLER->getWidth() / 2;
	MidY = SETTINGSHANDLER->getHeight() / 2;

	m_AddWidth = (SETTINGSHANDLER->getWidth() - 800) / 2;
	m_AddHeight = (SETTINGSHANDLER->getHeight() - 600) / 2;

	startLogoX = 100 + m_AddWidth;
	startLogoY = 63 + m_AddHeight;
}

int		CaretCount = 0;
DWORD	End = 0;
extern int Client_Version;

#define	DISP_LOGIN_LEN		15

BOOL bDone = FALSE;
int iSave = 0;

extern BOOL bAdjustWindow;

void SaveConfig()
{
	SETTINGSHANDLER->save();
}

extern int QuitGame();
BOOL bs = FALSE;
int iTime = 0;
extern bool bCaptureOpening;
extern DWORD dwTickCap;
bool clickable = true;

int HoOpening::Draw()
{
	FastFade();

	smRender.SMMULT_PERSPECTIVE_HEIGHT = RENDCLIP_WIDE_MULT_PERSPECTIVE_HEIGHT;

	m_AddWidth = (smScreenWidth - 800) / 2;
	m_AddHeight = (smScreenHeight - 600) / 2;

	startLogoX = 100 + m_AddWidth;
	startLogoY = 63 + m_AddHeight;
	startLogoAddX = 32;
	startAccountAddX = 230;
	startAccountAddY = 290;

	//dsDrawTexImage(Back, (smScreenWidth / 2 - 1920 / 2), (smScreenHeight / 2 - 1080 / 2), 1920, 1080, 255);
	dsDrawTexImage(Back, (smScreenWidth / 2 - smScreenWidth / 2), (smScreenHeight / 2 - smScreenHeight / 2), smScreenWidth, smScreenHeight, 255);

	dsDrawTexImage(iWindowID, (smScreenWidth >> 1) - (395 >> 1), (smScreenHeight >> 1) - (45 >> 1), 394, 76, LogoBlendValue);
	dsDrawTexImage(iBtnLogin[1], (smScreenWidth >> 1) + (158 >> 1), (smScreenHeight >> 1), 92, 34, LogoBlendValue);
	dsDrawTexImage(iBtnExit[0], (smScreenWidth >> 1) + (175 >> 1), (smScreenHeight >> 1) + 55, 76, 33, LogoBlendValue);
	
	
	if (NextWorkState == STATE_LOGIN_INPUT || CurrentWorkState == STATE_LOGIN_INPUT ||
		(NextWorkState == STATE_SERVER_SELECT && CurrentWorkState != STATE_SERVER_SELECT))
	{
		//Login Button
		if ((pCursorPos.x > (smScreenWidth >> 1) + (158 >> 1)) && (pCursorPos.x < (smScreenWidth >> 1) + (158 >> 1) + 91) &&
			(pCursorPos.y > (smScreenHeight >> 1) + (1)) && (pCursorPos.y < (smScreenHeight >> 1) + (1 + 34)))
		{
			dsDrawTexImage(iBtnLogin[0], (smScreenWidth >> 1) + (158 >> 1), (smScreenHeight >> 1), 92, 34, LogoBlendValue);
		}

		//Exit Button
		if ((pCursorPos.x > (smScreenWidth >> 1) + (175 >> 1)) && (pCursorPos.x < (smScreenWidth >> 1) + (175 >> 1) + 73) &&
			(pCursorPos.y > (smScreenHeight >> 1) + (55)) && (pCursorPos.y < (smScreenHeight >> 1) + (55 + 30)))
		{
			dsDrawTexImage(iBtnExit[1], (smScreenWidth >> 1) + (175 >> 1), (smScreenHeight >> 1) + 55, 76, 33, LogoBlendValue);
		}
	}

	if (NextWorkState == STATE_SERVER_SELECT || NextWorkState == STATE_END
		|| (CurrentWorkState == STATE_SERVER_SELECT && NextWorkState == STATE_LOGIN_INPUT))
	{
		//HoDrawTexImage(GameLogo[5], float(startLogoX + startAccountAddX),
			//float(startLogoY + startAccountAddY), 128.f, 28.f, 0, 100.f, 128.f, 28.f, LogoBlendValue);
		dsDrawTexImage(SelectSV, (smScreenWidth >> 1) - 94, (smScreenHeight >> 1)+40, 174, 120, LogoBlendValue);

		if ((pCursorPos.x > (smScreenWidth >> 1) + (175 >> 1)) && (pCursorPos.x < (smScreenWidth >> 1) + (175 >> 1) + 73) &&
			(pCursorPos.y > (smScreenHeight >> 1) + (55)) && (pCursorPos.y < (smScreenHeight >> 1) + (55 + 30)))
		{
			dsDrawTexImage(iBtnExit[1], (smScreenWidth >> 1) + (175 >> 1), (smScreenHeight >> 1) + 55, 76, 33, LogoBlendValue);
			//dsDrawTexImage(ButtonQuitImage[1], startLogoX + 230 + 43, startLogoY + 320 + 67, 64, 32, LogoBlendValue);
		}
		else
		{
			dsDrawTexImage(iBtnExit[0], (smScreenWidth >> 1) + (175 >> 1), (smScreenHeight >> 1) + 55, 76, 33, LogoBlendValue);
			//dsDrawTexImage(ButtonQuitImage[0], startLogoX + 230 + 43, startLogoY + 320 + 67, 64, 32, LogoBlendValue);
		}


		char buffer[256];
		memset(buffer, 0, sizeof(buffer));

		int selectHeight;
		int selectStartPosX;
		int selectStartPosY;

		if (UserServerListInfoCount != 0)
			selectHeight = 90 / UserServerListInfoCount;
		selectStartPosX = 230 + startLogoX;
		selectStartPosY = 290 + startLogoY + (selectHeight - 12) / 2;

		for (int index = 0; index < UserServerListInfoCount; index++)
		{
			sprintf(buffer, "%s", UserServerListInfo[index].szServerName);
			POINT startServerText;

			if (MouseDownServerIndex != index)
			{
				startServerText.x = selectStartPosX + 65 - (strlen(buffer) * 6 / 2);
				startServerText.y = selectStartPosY + index * selectHeight;
			}
			else
			{
				startServerText.x = selectStartPosX + 65 - (strlen(buffer) * 6 / 2);
				startServerText.y = selectStartPosY + index * selectHeight;
			}


			SetFontTextColor(RGB(0, 0, 0));
			dsTextLineOut(startServerText.x + 1, startServerText.y + 1, buffer, strlen(buffer));

			if (MouseDownServerIndex == -1)
			{
				if (pCursorPos.x > selectStartPosX && (pCursorPos.y > selectStartPosY + index * selectHeight) &&
					pCursorPos.x < (selectStartPosX + 140) && (pCursorPos.y < (selectStartPosY + index * selectHeight + 12)) &&
					ConnectError == ERROR_NONE && !StartConnectServerFlag)
					SetFontTextColor(RGB(250, 200, 0));
				else
					SetFontTextColor(RGB(190, 190, 190));
			}
			else
			{
				if (MouseDownServerIndex == index)
					SetFontTextColor(RGB(250, 200, 0));
				else
					SetFontTextColor(RGB(190, 190, 190));
			}
			dsTextLineOut(startServerText.x, startServerText.y, buffer, strlen(buffer));
		}

	}

	char buffer[256];
	ZeroMemory(buffer, sizeof(buffer));

	SetFontTextColor(RGB(255, 255, 255));

	/*VERSÃO DO GAME*/
	int v1 = Client_Version / 1000;
	int v2 = (Client_Version / 10) % 100;
	int v3 = Client_Version % 10;
	wsprintf(buffer, "%s%d.%d.%d", "v", v1, v2, v3);
	FontType = 2;
	dsTextLineOut((SETTINGSHANDLER->getWidth() + 265 )/ 2, (SETTINGSHANDLER->getHeight() - 32 )/2, buffer, strlen(buffer));
	FontType = 0;

	if (cSettings.isOpen())
	{
		if (MouseButton[0])
			MouseButton[0] = 0;
	}

	//setings engrenagem
	if ((pCursorPos.x > 15) && (pCursorPos.x < 75) &&
		(pCursorPos.y > 15) && (pCursorPos.y < 75))
	{
		dsDrawTexImage(iSettingsButton[1], 15, 15, 61, 61, 255);

		if (MouseButton[0])
		{
			//SettingsUI::getInstance()->open();
			if (cSettings.isOpen())
				cSettings.Close();
			else
				cSettings.Open();

			MouseButton[0] = 0;
		}
	}
	else {
		dsDrawTexImage(iSettingsButton[0], 15, 15, 61, 61, 255);
	};

	SetFontTextColor(RGB(255, 255, 255));

	if (bCaptureOpening)
	{
		time_t t = time(0);
		struct tm * now = localtime(&t);

		char localtime[128] = { 0 };
		strftime(localtime, sizeof(localtime), "Hora Local: %d-%m-%Y %X", now);

		dsTextLineOut((smScreenWidth / 2) - 90, 20, localtime, strlen(localtime));

		if (GetTickCount() - dwTickCap >= 170)
		{
			dwTickCap = 0;
			bCaptureOpening = false;
		}
	}

	if (CurrentWorkState == STATE_LOGIN_INPUT && NextWorkState == STATE_LOGIN_INPUT && ScreenBlendValue <= 100)
	{

		if (LoginBlendValue >= 255)
		{
			if (FocusWndFlag == FALSE)
			{
				FocusWndFlag = TRUE;
				hFocusWnd = hTextWnd;
			}

			if (StartConnectServerFlag == FALSE && ConnectError == ERROR_NONE)
			{
				if (pCursorPos.x > (startLogoX + startAccountAddX - 100) &&
					//	pCursorPos.x < (startLogoX + startAccountAddX + 105) &&
					//	pCursorPos.y >(startLogoY + startAccountAddY + 20) &&
					//	pCursorPos.y < (startLogoY + startAccountAddY + 37) &&
					MouseButton[0])
				{
					if (LoginInputState == 1)
					{
						LoginInputState = 0;
						SetWindowText(hFocusWnd, UserAccount);
						SendMessage(hTextWnd, EM_SETSEL, lstrlen(UserAccount), lstrlen(UserAccount) + 1);
					}
				}

				if (pCursorPos.x > (startLogoX + startAccountAddX + 10) &&
					//pCursorPos.x < (startLogoX + startAccountAddX + 105) &&
					//pCursorPos.y >(startLogoY + startAccountAddY + 70) &&
					//pCursorPos.y < (startLogoY + startAccountAddY + 87) &&
					MouseButton[0])
				{
					if (LoginInputState == 0)
					{
						SetIME_Mode(0);
						LoginInputState = 1;
						SetWindowText(hFocusWnd, UserPassword);
						SendMessage(hTextWnd, EM_SETSEL, lstrlen(UserPassword), lstrlen(UserPassword) + 1);
					}
				}
			}

			if (hFocusWnd && ConnectError == ERROR_NONE && StartConnectServerFlag == FALSE)
			{
				if (LoginInputState == 0)
				{
					GetWindowText(hFocusWnd, UserAccount, sizeof(UserAccount));
					KeyFilter(UserAccount);

				}
				else if (LoginInputState == 1)
				{
					GetWindowText(hFocusWnd, UserPassword, sizeof(UserPassword));
					KeyFilter(UserPassword);
				}
			}

			if (hFocusWnd)
				SendMessage(hFocusWnd, EM_GETSEL, NULL, (LPARAM)&End);

			SetFontTextColor(RGB(255, 255, 255));

			if (hFocusWnd)
			{
				if (CaretCount < 16)
				{
					if (End > DISP_LOGIN_LEN) End = DISP_LOGIN_LEN;

					if (LoginInputState == 0)
						dsTextLineOut(startLogoX + startAccountAddX - 100 + End * 6 + 1, (smScreenHeight >> 1) + 18, "|", 1);
					else if (LoginInputState == 1)
						dsTextLineOut(startLogoX + startAccountAddX + 25 + End * 6 + 1, (smScreenHeight >> 1) + 18, "|", 1);
				}

				CaretCount++;
				if (CaretCount > 32)
					CaretCount = 0;
			}

			int sp, len;

			sp = 0;
			len = lstrlen(UserAccount);
			if (len > DISP_LOGIN_LEN)
			{
				sp = len - DISP_LOGIN_LEN;
				len -= sp;
			}
			dsTextLineOut(startLogoX + startAccountAddX - 98, (smScreenHeight >> 1) + 18, UserAccount + sp, len);
			len = lstrlen(UserPassword);
			if (len > DISP_LOGIN_LEN) len = DISP_LOGIN_LEN;

			for (int count = 0; count < len; count++)
				dsTextLineOut(startLogoX + startAccountAddX + 27 + count * 6, (smScreenHeight >> 1) + 18, "*", 1);
		}
	}

	if (StartConnectServerFlag && ConnectError == ERROR_NONE)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[0]);

	if (ConnectError == ERROR_CONNECT)
	{
		StartConnectServerFlag = FALSE;
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[1]);
	}
	else if (ConnectError == ERROR_NO_ACCOUNT)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[2]);
	else if (ConnectError == ERROR_NO_PASSWORD)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[3]);
	else if (ConnectError == ERROR_NO_BETA_TESTER)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[4]);
	else if (ConnectError == ERROR_NO_ACCOUNT_IN)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[5]);
	else if (ConnectError == ERROR_NO_VERSION)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[6]);
	else if (ConnectError == ERROR_NO_LIMIT)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[7]);
	else if (ConnectError == ERROR_NO_SERVER_CONNECT)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[8]);
	else if (ConnectError == ERROR_NO_USE_DATE_OVER)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[9]);
	else if (ConnectError == ERROR_NO_USE_TIME_OVER)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[10]);
	else if (ConnectError == ERROR_DELETE_ACCOUNT_NOTIFY)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[11]);
	else if (ConnectError == ERROR_SERVER_TRAFFIC_BUSY)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[12]);
	else if (ConnectError == ERROR_SERVER_WAIT_MOMNENT)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[13]);
	else if (ConnectError == ERROR_THIRD_CONNECT)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[14], 30);
	else if (ConnectError == ERROR_HAN_PASSWORD)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[15], 30);
	else if (ConnectError == ERROR_12YEARS)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[16], 30);
	else if (ConnectError == ERROR_HOMEAGREE)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[17], 30);
	else if (ConnectError == ERROR_UNTIL_LOGINDENIED)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[18], 30); 
	else if (ConnectError == ERROR_LOGIN_DENIED)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[19], 30);
	else if (ConnectError == ERROR_SERVER_MAINTENCE)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[25], 30);
	else if (ConnectError == ERROR_SERVER_VERSION)
		DrawMessage(300 + m_AddWidth, 300 + m_AddHeight, HoTextLoginMessage[26], 30);

	cSettings.Draw();

	return TRUE;
}

HANDLE	hHoLoginThread = 0;

DWORD WINAPI HoLoginThreadProc(void *pInfo)
{
	HoOpening *lpHoOpening = (HoOpening *)pInfo;

	if (!smWsockDataServer)
	{
		ConnectServer_InfoMain();

		if (smWsockDataServer)
		{
			ServerUserCharacterInfo = NULL;
			DownServerListInfo = NULL;
			ServerLoginError = NULL;
			lpHoOpening->ServerWaitTimeCount = 0;

			if (HoCommandLineFlag)
			{
				memset(UserAccount, 0, sizeof(UserAccount));
				memset(UserPassword, 0, sizeof(UserPassword));

				memcpy(UserAccount, HoCommandInfo.Id, strlen(HoCommandInfo.Id));
				memcpy(UserPassword, HoCommandInfo.Pass, strlen(HoCommandInfo.Pass));
			}

			LoginResult result = requestLogin(UserAccount, UserPassword);

			if (result != LoginResult::OK)
			{
				DisconnectServerFull();
				lpHoOpening->ConnectError = ERROR_NO_VERSION;
				lpHoOpening->StartConnectServerFlag = FALSE;
				GameErrorValue = -1;
			}
		}
		else
		{
			lpHoOpening->ConnectError = ERROR_CONNECT;
			lpHoOpening->StartConnectServerFlag = FALSE;
		}
	}

	hHoLoginThread = 0;

	ExitThread(TRUE);
	return TRUE;
}

int HoOpening::LoginDataServer()
{
	DWORD dwHoLoginThreadId;

	if (!hHoLoginThread)
	{
		hHoLoginThread = CreateThread(NULL, 0, HoLoginThreadProc, this, 0, &dwHoLoginThreadId);

		PlayWav2(13 - 1);
		StartConnectServerFlag = TRUE;
		return TRUE;
	}
	return FALSE;
}

int HoOpening::LoginGameServer(int serverIndex)
{
	PlayWav2(13 - 1);
	DisconnectServer_GameMain();

	if (ConnectServer_GameMain(UserServerListInfo[serverIndex].szServerIp1,
		UserServerListInfo[serverIndex].dwServerPort1,
		UserServerListInfo[serverIndex].szServerIp2,
		UserServerListInfo[serverIndex].dwServerPort2,
		UserServerListInfo[serverIndex].szServerIp3,
		UserServerListInfo[serverIndex].dwServerPort3))
	{
		StartConnectServerFlag = TRUE;
	}
	else
		ConnectError = ERROR_CONNECT;

	return TRUE;
}


int HoOpening::KeyFilter(char *message)
{
	if (message == NULL || hFocusWnd == NULL)
		return FALSE;

	if (lstrlen(message) >= 31 && message[30] != '\t')
	{
		message[30] = 0;
		SetWindowText(hFocusWnd, 0);
		SetWindowText(hFocusWnd, message);
		SendMessage(hFocusWnd, EM_SETSEL, lstrlen(message) + 1, lstrlen(message) + 1);
	}

	for (int index = 0; index < (int)strlen(message); index++)
	{
		if (message[index] == '\t')
		{
			message[index] = 0;
			SetWindowText(hFocusWnd, 0);

			if (LoginInputState == 0)
			{
				SetIME_Mode(0);
				LoginInputState = 1;
				SetWindowText(hFocusWnd, UserPassword);
				SendMessage(hTextWnd, EM_SETSEL, lstrlen(UserPassword) + 1, lstrlen(UserPassword) + 1);
			}
			else if (LoginInputState == 1)
			{
				LoginInputState = 0;
				SetWindowText(hFocusWnd, UserAccount);
				SendMessage(hTextWnd, EM_SETSEL, lstrlen(UserAccount) + 1, lstrlen(UserAccount) + 1);
			}
		}

		if (message[index] == ' ')
		{
			message[index] = 0;
			SetWindowText(hFocusWnd, message);
			SendMessage(hTextWnd, EM_SETSEL, lstrlen(message) + 1, lstrlen(message) + 1);
			break;
		}


	}
	return TRUE;
};


int HoOpening::MainFadeIn()
{
	if (FadeNextState == FADE_IN)
	{
		ScreenBlendValue -= 2;
		if (ScreenBlendValue < 0)
			ScreenBlendValue = 0;

		if (ScreenBlendValue <= 0)
		{
			ScreenBlendValue = 0;
			FadeCurrentState = FADE_IN;
			FadeNextState = FADE_IN;
		}
	}
	return TRUE;
}


int HoOpening::MainFadeOut()
{
	if (FadeNextState == FADE_OUT)
	{
		if (ScreenBlendValue < 255)
		{
			OpeningBgmVolume -= 2;
			if (OpeningBgmVolume < 0)
				OpeningBgmVolume = 0;
			ScreenBlendValue += 3;
		}

		if (ScreenBlendValue >= 255)
		{
			ScreenBlendValue = 255;
			LogoBlendValue = 255;
			LoginBlendValue = 255;
			FadeCurrentState = FADE_OUT;
			FadeNextState = FADE_OUT;
		}
	}
	return TRUE;
}


void HoOpening::InitCinemaFadeEffect()
{
	CinemaFadeOutFlag = FALSE;
	CinemaBlendValue = 0;
	CinemaFadeState = STATE_FADE_NONE;
}


void HoOpening::MainCinemaFadeEffect()
{
	if (CinemaFadeState == STATE_FADE_IN)
	{
		CinemaBlendValue += 5;
		if (CinemaBlendValue >= 255)
			CinemaBlendValue = 255;
	}

	if (CinemaFadeState == STATE_FADE_IN && CinemaBlendValue >= 255)
		CinemaFadeState = STATE_FADE_OUT;

	if (CinemaFadeState == STATE_FADE_OUT)
	{
		CinemaBlendValue -= 5;
		if (CinemaBlendValue <= 0)
			CinemaBlendValue = 0;
	}
}



void HoOpening::DrawCinemaFadeEffect()
{
	if (CinemaFadeState != STATE_FADE_NONE)
	{
		if (CinemaBlendValue >= 0 && CinemaBlendValue <= 255)
		{

			dsDrawTexImage(WhiteBoxImage, 0, 0, SETTINGSHANDLER->getWidth(), SETTINGSHANDLER->getHeight(), CinemaBlendValue);
		}
	}
}


int HoOpening::FastFade()
{
	if ((FadeNextState == FADE_IN && LoginBlendValue < 255) ||
		(FadeNextState == FADE_OUT && LoginBlendValue > 0))
	{
		static bool fastBlendFlag = false;
		for (int index = 0; index < 256; index++)
		{
			if (VRKeyBuff[index] == TRUE)
			{
				fastBlendFlag = true;
				break;
			}
		}

		if (MouseDownFlag == FALSE)
		{
			if (MouseButton[0] && fastBlendFlag == false)
			{
				fastBlendFlag = true;
				MouseDownFlag = TRUE;
			}
		}

		if (fastBlendFlag)
		{
			if (FadeNextState == FADE_IN)
			{
				if ((CurrentWorkState == STATE_OPENING &&
					NextWorkState == STATE_OPENING) ||
					(CurrentWorkState == STATE_OPENING && NextWorkState == STATE_LOGIN_INPUT))
				{
					LogoBlendValue = 255;
					ScreenBlendValue = 0;
					FadeCurrentState = FADE_IN;

					if (HoCommandLineFlag == FALSE)
					{
						LoginBlendValue = 255;
						CurrentWorkState = STATE_LOGIN_INPUT;
						NextWorkState = STATE_LOGIN_INPUT;
					}

					if (HoCommandLineFlag)
						NextWorkState = STATE_LOGIN_INPUT;

				}
			}
			else if (FadeNextState == FADE_OUT)
			{

				LogoBlendValue = 0;
				LoginBlendValue = 0;
				ScreenBlendValue = 255;
				OpeningBgmVolume = 0;
				FadeCurrentState = FADE_OUT;

			}
			fastBlendFlag = false;
		}
	}
	return TRUE;
}

int HoOpening::DrawFade()
{
	if (ScreenBlendValue >= 0 && ScreenBlendValue <= 255)
		dsDrawTexImage(BlackBoxImage, 0, 0, SETTINGSHANDLER->getWidth(), SETTINGSHANDLER->getHeight(), ScreenBlendValue);

	return TRUE;
}

int HoOpening::MainFade()
{
	if ((FadeNextState == FADE_IN) ||
		(FadeNextState == FADE_OUT))
	{
		if (FadeCurrentState != FadeNextState)
		{
			if (FadeNextState == FADE_IN)
				MainFadeIn();
			else
			{
				SetVolumeBGM(OpeningBgmVolume);
				MainFadeOut();
			}
		}
	}
	return TRUE;
}

void HoOpening::SetFade()
{
	if (FadeCurrentState == FADE_OUT)
	{
		FadeNextState = FADE_IN;
		ScreenBlendValue = 254;
		OpeningBgmVolume = 350;
	}
	else
	{
		FadeNextState = FADE_OUT;
		ScreenBlendValue = 1;
	}
}


void HoOpening::Close()
{
	BackColor_R = 0;
	BackColor_G = 0;
	BackColor_B = 0;

	BackColor_mR = 0;
	BackColor_mG = 0;
	BackColor_mB = 0;

	InitSky();
}

int HoOpening::Main()
{
	if (MouseButton[0] == FALSE)
	{
		MouseDownFlag = FALSE;
	}

	if (ConnectError != ERROR_NONE)
	{
		if (ConnectErrorCount >= 160)
		{
			MouseDownServerIndex = -1;
			bool errorEndFlag = false;

			if (MouseButton[0] || MouseDblClick)
				errorEndFlag = true;

			for (int index = 0; index < 256; index++)
			{
				if (VRKeyBuff[index] == TRUE)
				{
					errorEndFlag = true;
					break;
				}
			}

			if (ConnectErrorCount >= 250)
				errorEndFlag = true;

			if (errorEndFlag)
			{
				ConnectError = ERROR_NONE;
				FocusWndFlag = FALSE;
				ConnectErrorCount = 0;
			}

			if (errorEndFlag && HoCommandLineFlag
				&& CurrentWorkState == STATE_LOGIN_INPUT
				&& NextWorkState == STATE_LOGIN_INPUT)
			{

				HoCommandLineFlag = FALSE;
				NextWorkState = STATE_LOGIN_INPUT;
				CurrentWorkState = STATE_OPENING;
				ConnectServerSucessFlag = FALSE;
				DisconnectServerFull();
			}
		}
		ConnectErrorCount++;
	}

	MainFade();

	if (CurrentWorkState == STATE_OPENING && NextWorkState == STATE_OPENING)
	{
		if (CinemaFadeState == STATE_FADE_OUT)
			NextWorkState = STATE_LOGIN_INPUT;


	}

	if (CurrentWorkState == STATE_OPENING && NextWorkState == STATE_LOGIN_INPUT)
	{
		if (FadeNextState == FADE_IN)
		{
			LogoBlendValue += 1;
			if (LogoBlendValue >= 255)
				LogoBlendValue = 255;

			if (LogoBlendValue >= 255)
			{
				if (HoCommandLineFlag)
				{
					CurrentWorkState = STATE_LOGIN_INPUT;
					LoginDataServer();
				}
				else
				{
					LoginBlendValue += 1;
					if (LoginBlendValue >= 255)
					{
						LoginBlendValue = 255;
						CurrentWorkState = STATE_LOGIN_INPUT;
					}
				}
			}
		}
	}

	if (CurrentWorkState == STATE_LOGIN_INPUT
		&& NextWorkState == STATE_LOGIN_INPUT
		&& (LoginBlendValue >= 255)
		&& (ScreenBlendValue <= 0)
		&& StartConnectServerFlag == FALSE
		&& ConnectError == ERROR_NONE)
	{

		if (FocusWndFlag && hFocusWnd == NULL
			&& ConnectServerSucessFlag == FALSE
			&& ConnectError == ERROR_NONE)
		{
			LoginDataServer();
		}

		int downFlag = -1;

		if (MouseDownFlag == FALSE)
		{
			if (!cSettings.isOpen()) {
				if (MouseButton[0])
				{
					if ((pCursorPos.x > (smScreenWidth >> 1) + (158 >> 1)) && (pCursorPos.x < (smScreenWidth >> 1) + (158 >> 1) + 91) &&
						(pCursorPos.y > (smScreenHeight >> 1) + (1)) && (pCursorPos.y < (smScreenHeight >> 1) + (1 + 34)))
					{
						MouseDownFlag = TRUE;
						hFocusWnd = NULL;
						CurrentWorkState = STATE_LOGIN_INPUT;
						LoginDataServer();
					}
					else if ((pCursorPos.x > (smScreenWidth >> 1) + (175 >> 1)) && (pCursorPos.x < (smScreenWidth >> 1) + (175 >> 1) + 73) &&
						(pCursorPos.y > (smScreenHeight >> 1) + (55)) && (pCursorPos.y < (smScreenHeight >> 1) + (55 + 30)))
					{
						MouseDownFlag = TRUE;
						StartQuitFlag = TRUE;
						SetFade();
						PlayWav2(4 - 1);
					}
				}
			}
		}
	}

	if (CurrentWorkState == STATE_SERVER_SELECT
		&& NextWorkState == STATE_SERVER_SELECT)
	{
		int selectHeight;
		int selectStartPosX;
		int selectStartPosY;

		if (UserServerListInfoCount != 0)
			selectHeight = 90 / UserServerListInfoCount;
		selectStartPosX = 230 + startLogoX;
		selectStartPosY = 290 + startLogoY + (selectHeight - 12) / 2;

		for (int index = 0; index < UserServerListInfoCount; index++)
		{
			if (pCursorPos.x > (selectStartPosX) && (pCursorPos.y > selectStartPosY + index * selectHeight) &&
				pCursorPos.x < (selectStartPosX + 140) && (pCursorPos.y < (selectStartPosY + index * selectHeight + 12)) &&
				ConnectError == ERROR_NONE && !StartConnectServerFlag)
			{
				if (MouseButton[0] && MouseDownFlag == FALSE)
				{
					MouseDownFlag = TRUE;
					MouseDownServerIndex = index;
					LoginGameServer(index);
				}
			}
		}
	}

	if (CurrentWorkState == STATE_SERVER_SELECT
		&& NextWorkState == STATE_SERVER_SELECT)
	{
		BOOL flag = FALSE;
		if (ConnectError == ERROR_NONE && !StartConnectServerFlag && StartQuitFlag == FALSE)
		{
			if (MouseDownFlag == FALSE)
			{
				if (!cSettings.isOpen()) {
					if (MouseButton[0])
					{
						if ((pCursorPos.x > (smScreenWidth >> 1) + (175 >> 1)) && (pCursorPos.x < (smScreenWidth >> 1) + (175 >> 1) + 73) &&
							(pCursorPos.y > (smScreenHeight >> 1) + (55)) && (pCursorPos.y < (smScreenHeight >> 1) + (55 + 30)))
						{
							flag = TRUE;
							MouseDownFlag = TRUE;
						}
					}
				}
			}
		}


		if (!smWsockDataServer && GameErrorValue == 0)
		{
			NextWorkState = STATE_LOGIN_INPUT;
			ConnectServerSucessFlag = FALSE;
			DisconnectServerFull();
			ConnectError = ERROR_NO_SERVER_CONNECT;
		}


		if (flag)
		{
			PlayWav2(4 - 1);

			if (!HoCommandLineFlag)
			{
				FocusWndFlag = FALSE;
				NextWorkState = STATE_LOGIN_INPUT;
				CurrentWorkState = STATE_LOGIN_INPUT;
				ConnectServerSucessFlag = FALSE;
				DisconnectServerFull();
			}
			else
			{
				DisconnectServerFull();
				StartQuitFlag = TRUE;
				SetFade();
				ConnectServerSucessFlag = FALSE;
				MouseDownFlag = FALSE;
			}
		}
	}

	if (StartConnectServerFlag)
	{
		if (ConnectError != ERROR_NONE)
		{
			StartConnectServerFlag = FALSE;
			ServerWaitTimeCount = 0;
		}

		if (ServerLoginError)
		{
			if (CurrentWorkState == STATE_LOGIN_INPUT
				&& NextWorkState == STATE_LOGIN_INPUT)
				DisconnectServerFull();

			if (CurrentWorkState == STATE_SERVER_SELECT
				&& NextWorkState == STATE_SERVER_SELECT)
				DisconnectServer_GameMain();


			if (ServerLoginError->WParam == 0)
				ConnectError = ERROR_CONNECT;
			else if (ServerLoginError->WParam == -1)
				ConnectError = ERROR_NO_ACCOUNT;
			else if (ServerLoginError->WParam == -2)
				ConnectError = ERROR_NO_PASSWORD;
			else if (ServerLoginError->WParam == -3)
				ConnectError = ERROR_NO_BETA_TESTER;
			else if (ServerLoginError->WParam == -4)
				ConnectError = ERROR_NO_ACCOUNT_IN;
			else if (ServerLoginError->WParam == -5)
				ConnectError = ERROR_NO_USE_DATE_OVER;
			else if (ServerLoginError->WParam == -6)
				ConnectError = ERROR_NO_USE_TIME_OVER;
			else if (ServerLoginError->WParam == -8)
				ConnectError = ERROR_DELETE_ACCOUNT_NOTIFY;
			else if (ServerLoginError->WParam == -16)
				ConnectError = ERROR_SERVER_TRAFFIC_BUSY;
			else if (ServerLoginError->WParam == -17)
				ConnectError = ERROR_SERVER_WAIT_MOMNENT;
			else if (ServerLoginError->WParam == -18)
				ConnectError = ERROR_THIRD_CONNECT;
			else if (ServerLoginError->WParam == -19)
				ConnectError = ERROR_HAN_PASSWORD;
			else if (ServerLoginError->WParam == -12)
				ConnectError = ERROR_12YEARS;
			else if (ServerLoginError->WParam == -13)
				ConnectError = ERROR_HOMEAGREE;
			else if (ServerLoginError->WParam == -23)
				ConnectError = ERROR_UNTIL_LOGINDENIED;
			else if (ServerLoginError->WParam == -24)
				ConnectError = ERROR_LOGIN_DENIED;
			else if (ServerLoginError->WParam == -25)
				ConnectError = ERROR_SERVER_MAINTENCE;
			else if (ServerLoginError->WParam == -26)
				ConnectError = ERROR_SERVER_VERSION;

			StartConnectServerFlag = FALSE;
			ServerWaitTimeCount = 0;
			ServerLoginError = NULL;
		}

		ServerWaitTimeCount++;
		if (ServerWaitTimeCount >= 3000)
		{
			ServerWaitTimeCount = 0;
			ConnectError = ERROR_CONNECT;
			StartConnectServerFlag = FALSE;
			ConnectServerSucessFlag = FALSE;
		}

		if (CurrentWorkState == STATE_LOGIN_INPUT &&
			NextWorkState == STATE_LOGIN_INPUT)
		{
			if (ServerUserCharacterInfo
				&& DownServerListInfo
				&& ConnectError == ERROR_NONE
				&& GameErrorValue == 0)
			{
				StartConnectServerFlag = FALSE;
				ConnectServerSucessFlag = TRUE;
				CurrentWorkState = STATE_SERVER_SELECT;
				NextWorkState = STATE_SERVER_SELECT;
				GameErrorValue = -1;
			}
		}

		if (CurrentWorkState == STATE_SERVER_SELECT
			&& NextWorkState == STATE_SERVER_SELECT)
		{
			if (ConnectError == ERROR_NONE && GameErrorValue == 0)
			{
				StartConnectServerFlag = FALSE;
				SetFade();
				NextWorkState = STATE_END;
				GameErrorValue = -1;
			}
		}

		if (GameErrorValue != 0)
		{
			if (GameErrorValue == 1)
			{
				DisconnectServerFull();
				ConnectError = ERROR_NO_VERSION;
				StartConnectServerFlag = FALSE;
				GameErrorValue = -1;
			}

			if (GameErrorValue == 2)
			{
				if (CurrentWorkState == STATE_LOGIN_INPUT
					&& NextWorkState == STATE_LOGIN_INPUT)
					DisconnectServerFull();

				if (CurrentWorkState == STATE_SERVER_SELECT
					&& NextWorkState == STATE_SERVER_SELECT)
					DisconnectServer_GameMain();

				ConnectError = ERROR_NO_LIMIT;
				StartConnectServerFlag = FALSE;
				GameErrorValue = -1;
			}
		}
	}

	if (ConnectServerSucessFlag)
	{
		if (FadeCurrentState == FADE_OUT && FadeNextState == FADE_OUT)
		{
			try
			{
				File file("game.ini");

				if (file.readInt("Game", "RememberID"))
				{
					file.write("Game", "LastAccount", UserAccount);
				}
			}
			catch (FileException &e)
			{
				char buffer[100] = { 0 };
				strcpy_s(buffer, sizeof(buffer), e.what());
				Log::getInstance()->output(LOG_GAME, buffer);
			}

			SetWindowText(hTextWnd, NULL);
			SendMessage(hTextWnd, EM_SETLIMITTEXT, 80, 0);

			StopBGM();
			return 2;
		}
	}

	if (StartQuitFlag)
	{
		if (FadeCurrentState == FADE_OUT && FadeNextState == FADE_OUT)
			quit = 1;
	}

	return 1;
}