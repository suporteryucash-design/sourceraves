#include "sinbaram/sinLinkHeader.h"
#include "cBattleArenaHandler.h"
#include "FontImage.h"
#include "field.h"

extern bool isMousePos(int x, int y, int w, int h);
extern int WarpField2(int Num);

cBATTLEARENA cBattleArena;

// <<< INÍCIO DA MODIFICAÇÃO <<<
// Função auxiliar para centralizar texto em botões
// (Como você é iniciante, achei útil criar isso para
// facilitar o entendimento do cálculo de centralização)
void DrawCenteredText(int x, int y, int w, int h, char* text)
{
	SIZE sz = {};
	GetTextExtentPoint(0, text, lstrlen(text), &sz);

	int textX = x + (w - sz.cx) / 2;
	int textY = y + (h - sz.cy) / 2;

	dsTextLineOut(textX, textY, text, lstrlen(text));
}
// <<< FIM DA MODIFICAÇÃO <<<


void cBATTLEARENA::Init()
{
	// aqui carrega as imagens do npc

	// <<< INÍCIO DA MODIFICAÇÃO <<<
	// Como pedido, comentei TODAS as linhas que carregam
	// imagens (texturas) para esta interface.
	// Mat[BACKGROUND] = CreateTextureMaterial("game\\images\\battlearena\\NPC\\background.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[EXIT] = CreateTextureMaterial("game\\images\\battlearena\\NPC\\exit.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[EXIT_] = CreateTextureMaterial("game\\images\\battlearena\\NPC\\exit_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[START] = CreateTextureMaterial("game\\images\\battlearena\\NPC\\start.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[START_] = CreateTextureMaterial("game\\images\\battlearena\\NPC\\start_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[DEFAULT] = CreateTextureMaterial("game\\images\\battlearena\\NPC\\default.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[BLUE] = CreateTextureMaterial("game\\images\\battlearena\\NPC\\blue_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[RED] = CreateTextureMaterial("game\\images\\battlearena\\NPC\\red_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[PLACAR] = CreateTextureMaterial("game\\images\\battlearena\\placar.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[TIMEBG] = CreateTextureMaterial("game\\images\\battlearena\\timebg.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[TABBG] = CreateTextureMaterial("game\\images\\battlearena\\TAB\\bg.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[TABBLUE] = CreateTextureMaterial("game\\images\\battlearena\\TAB\\azul.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// Mat[TABRED] = CreateTextureMaterial("game\\images\\battlearena\\TAB\\vermelho.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// <<< FIM DA MODIFICAÇÃO <<<
}

void cBATTLEARENA::Main()
{
	if (bIsInsideArena && lpCurPlayer->OnStageField >= 0 && StageField[lpCurPlayer->OnStageField]->FieldCode != 62)
	{
		LeaveArena();
	}
}

void cBATTLEARENA::Draw()
{
	// aqui printa o npc na tela

	if (OpenFlag)
	{
		const int WindowWidth = 429;
		const int WindowHeight = 362;
		const int TitleBarHeight = 30;

		BaseX = (WinSizeX - WindowWidth) / 2;
		BaseY = (WinSizeY - WindowHeight) / 2;

		// 1. Fundo da Janela
		dsDrawColorBoxFloat(D3DCOLOR_RGBA(30, 30, 35, 240), (float)BaseX, (float)BaseY, (float)WindowWidth, (float)WindowHeight);
		// 2. Barra de Título
		dsDrawColorBoxFloat(D3DCOLOR_RGBA(50, 50, 55, 240), (float)BaseX, (float)BaseY, (float)WindowWidth, (float)TitleBarHeight);
		// 3. Bordas
		DWORD dwBorderColor = D3DCOLOR_RGBA(100, 100, 110, 255);
		dsDrawColorBoxFloat(dwBorderColor, (float)BaseX, (float)BaseY + TitleBarHeight, (float)WindowWidth, 1);
		dsDrawColorBoxFloat(dwBorderColor, (float)BaseX, (float)BaseY, (float)WindowWidth, 1);
		dsDrawColorBoxFloat(dwBorderColor, (float)BaseX, (float)BaseY, 1, (float)WindowHeight);
		dsDrawColorBoxFloat(dwBorderColor, (float)BaseX, (float)(BaseY + WindowHeight - 1), (float)WindowWidth, 1);
		dsDrawColorBoxFloat(dwBorderColor, (float)(BaseX + WindowWidth - 1), (float)BaseY, 1, (float)WindowHeight);
		// 4. Título
		SetFontTextColor(RGB(255, 200, 100));
		dsTextLineOut(BaseX + 10, BaseY + 8, "Battle Arena", lstrlen("Battle Arena"));


		// <<< INÍCIO DA MODIFICAÇÃO <<<
		// Esta é a principal mudança.
		// Vamos iterar os objetos (botões) e desenhá-los
		// com código, em vez de imagens.
		for (auto obj : vObjects)
		{
			// Calcula a posição real do botão na tela
			int objX = BaseX + obj.x;
			int objY = BaseY + obj.y;

			// Verifica se o mouse está sobre este botão
			bool bHover = isMousePos(objX, objY, obj.w, obj.h);

			// Variáveis de cor para o botão
			DWORD dwBoxColor = D3DCOLOR_RGBA(50, 50, 50, 255); // Cor padrão
			DWORD dwTextColor = D3DCOLOR_RGBA(255, 255, 255, 255); // Cor do texto

			// Usamos um switch para desenhar cada botão de forma diferente
			switch (obj.ID)
			{
			case EXIT:
			{
				// Botão de Sair (X)
				char buff[5] = "X";
				// Vermelho se o mouse estiver em cima
				if (bHover)
					dwBoxColor = D3DCOLOR_RGBA(255, 50, 50, 255);
				else
					dwBoxColor = D3DCOLOR_RGBA(200, 50, 50, 255);

				dsDrawColorBoxFloat(dwBoxColor, (float)objX, (float)objY, (float)obj.w, (float)obj.h);
				SetFontTextColor(dwTextColor);
				DrawCenteredText(objX, objY, obj.w, obj.h, buff);
				break;
			}

			case START:
			{
				// Botão Start
				char buff[10] = "INICIAR";

				// Lógica de cor:
				if (eState == BATTLEARENASTATE_WaitingPlayers)
				{
					// Evento pronto, botão habilitado
					if (bHover)
						dwBoxColor = D3DCOLOR_RGBA(50, 200, 50, 255); // Verde claro (hover)
					else
						dwBoxColor = D3DCOLOR_RGBA(50, 150, 50, 255); // Verde (normal)
				}
				else
				{
					// Evento não está pronto, botão desabilitado
					dwBoxColor = D3DCOLOR_RGBA(100, 100, 100, 255); // Cinza
					dwTextColor = D3DCOLOR_RGBA(180, 180, 180, 255); // Texto cinza
					wsprintf(buff, "AGUARDE");
				}

				dsDrawColorBoxFloat(dwBoxColor, (float)objX, (float)objY, (float)obj.w, (float)obj.h);
				SetFontTextColor(dwTextColor);
				DrawCenteredText(objX, objY, obj.w, obj.h, buff);
				break;
			}

			case RED:
			{
				// Botão Time Vermelho
				char buff[10] = "TIME 1";
				if (obj.bSelected)
					dwBoxColor = D3DCOLOR_RGBA(255, 0, 0, 255); // Vermelho brilhante (selecionado)
				else if (bHover)
					dwBoxColor = D3DCOLOR_RGBA(200, 50, 50, 255); // Vermelho (hover)
				else
					dwBoxColor = D3DCOLOR_RGBA(130, 0, 0, 255); // Vermelho escuro (normal)

				dsDrawColorBoxFloat(dwBoxColor, (float)objX, (float)objY, (float)obj.w, (float)obj.h);
				SetFontTextColor(dwTextColor);
				DrawCenteredText(objX, objY, obj.w, obj.h, buff);
				break;
			}

			case BLUE:
			{
				// Botão Time Azul
				char buff[10] = "TIME 2";
				if (obj.bSelected)
					dwBoxColor = D3DCOLOR_RGBA(0, 150, 255, 255); // Azul brilhante (selecionado)
				else if (bHover)
					dwBoxColor = D3DCOLOR_RGBA(50, 100, 200, 255); // Azul (hover)
				else
					dwBoxColor = D3DCOLOR_RGBA(0, 50, 130, 255); // Azul escuro (normal)

				dsDrawColorBoxFloat(dwBoxColor, (float)objX, (float)objY, (float)obj.w, (float)obj.h);
				SetFontTextColor(dwTextColor);
				DrawCenteredText(objX, objY, obj.w, obj.h, buff);
				break;
			}
			} // Fim do switch
		} // Fim do loop for
		// <<< FIM DA MODIFICAÇÃO <<<


		char buff[255];

		if (eState == BATTLEARENASTATE_WaitingEvent)
		{
			wsprintf(buff, "O evento comecara em breve.");
		}
		else if (eState == BATTLEARENASTATE_WaitingPlayers)
		{
			wsprintf(buff, "Esperando jogadores...");
		}
		else if (eState == BATTLEARENASTATE_Running)
		{
			wsprintf(buff, "Evento em andamento...");
		}

		SetFontTextColor(RGB(255, 255, 255));
		// Reposicionei o texto de status
		DrawCenteredText(BaseX, BaseY + 142, WindowWidth, 20, buff);
	}
	else if (bIsInsideArena)
	{
		if (eState == BATTLEARENASTATE_Running)
		{
			// <<< INÍCIO DA MODIFICAÇÃO <<<
			// Desenhando o placar (PLACAR) em código

			// Usei as mesmas dimensões que estavam no seu dsDrawTexImage (701x105)
			int placarW = 701;
			int placarH = 105;
			BaseX = (WinSizeX - placarW) / 2;
			BaseY = 0;

			// Comentei a linha da imagem
			// dsDrawTexImage(Mat[PLACAR], BaseX, BaseY, 701, 105, 255);

			// Adicionei um fundo de caixa de cor
			dsDrawColorBoxFloat(D3DCOLOR_RGBA(20, 20, 25, 200), (float)BaseX, (float)BaseY, (float)placarW, (float)placarH);
			// Adicionei uma borda
			dsDrawColorBoxFloat(D3DCOLOR_RGBA(100, 100, 110, 200), (float)BaseX, (float)(BaseY + placarH - 1), (float)placarW, 1);
			// <<< FIM DA MODIFICAÇÃO <<<

			// O código para desenhar os pontos já existia
			// e estava bem posicionado, agora vai aparecer sobre nossa caixa.
			char buff[255];
			wsprintf(buff, "%d", iRedPoints);
			DrawFontImage(buff, BaseX + 100, 25, D3DCOLOR_RGBA(255, 0, 0, 255), 0.8);
			wsprintf(buff, "%d", iBluePoints);
			DrawFontImage(buff, BaseX + 580, 25, D3DCOLOR_RGBA(0, 148, 255, 255), 0.8);
		}

		// A linha do TIMEBG já estava comentada, mantive assim.
		//dsDrawTexImage(Mat[TIMEBG], (WinSizeX - 70) / 2, 105, 70, 18, 255);

		// O código do tempo já estava ok, vai aparecer sobre o placar
		char buff[255];
		int hour = 0, min = 0, sec = 0;
		sec = iTimeLeft;
		min = sec / 60;
		hour = min / 60;

		wsprintf(buff, "%02d:%02d:%02d", hour % 24, min % 60, sec % 60);
		SIZE sz = {};
		GetTextExtentPoint(0, buff, lstrlen(buff), &sz);
		SetFontTextColor(RGB(255, 255, 255));
		dsTextLineOut((WinSizeX - sz.cx) / 2 - 10, 28, buff, lstrlen(buff));

		if (VRKeyBuff[VK_TAB])
		{
			// <<< INÍCIO DA MODIFICAÇÃO <<<
			// Desenhando o fundo do TAB (TABBG) em código
			int iX = (WinSizeX - 589) / 2;
			int iY = (WinSizeY - 373) / 2;
			int startY = 37;
			int sizeY = 30;

			// Comentei a linha da imagem
			// dsDrawTexImage(Mat[TABBG], iX, iY, 590, 374, 255);

			// Adicionei um fundo de caixa de cor
			dsDrawColorBoxFloat(D3DCOLOR_RGBA(30, 30, 35, 220), (float)iX, (float)iY, 590.f, 374.f);
			// Adicionei uma borda
			dsDrawColorBoxFloat(D3DCOLOR_RGBA(100, 100, 110, 255), (float)iX, (float)iY, 590.f, 1.f);
			dsDrawColorBoxFloat(D3DCOLOR_RGBA(100, 100, 110, 255), (float)iX, (float)iY, 1.f, 374.f);
			dsDrawColorBoxFloat(D3DCOLOR_RGBA(100, 100, 110, 255), (float)(iX + 589), (float)iY, 1.f, 374.f);
			dsDrawColorBoxFloat(D3DCOLOR_RGBA(100, 100, 110, 255), (float)iX, (float)(iY + 373), 590.f, 1.f);
			// <<< FIM DA MODIFICAÇÃO <<<


			for (int i = 0; i < 10; i++)
			{
				if (vPlayers[i].dwObjectSerial)
				{
					char buff[15];
					wsprintf(buff, "%d", vPlayers[i].iKills);

					// Ajustei as cores do texto para branco
					SetFontTextColor(RGB(255, 255, 255));
					dsTextLineOut(iX + 100, iY + startY + (sizeY * i) + 12, vPlayers[i].szName, lstrlen(vPlayers[i].szName));
					dsTextLineOut(iX + 328, iY + startY + (sizeY * i) + 12, buff, lstrlen(buff));

					// <<< INÍCIO DA MODIFICAÇÃO <<<
					// Desenhando os ícones de time (TABRED, TABBLUE) em código
					// Comentei a linha da imagem
					// dsDrawTexImage(Mat[vPlayers[i].eTeam == EBattleTeam::BATTLETEAM_Red ? TABRED : TABBLUE], iX + 460, iY + startY + (sizeY * i) + 2, 28, 28, 255);

					// Adicionei uma caixa da cor do time
					DWORD teamColor = (vPlayers[i].eTeam == EBattleTeam::BATTLETEAM_Red) ? D3DCOLOR_RGBA(255, 0, 0, 200) : D3DCOLOR_RGBA(0, 150, 255, 200);
					dsDrawColorBoxFloat(teamColor, (float)(iX + 460), (float)(iY + startY + (sizeY * i) + 2), 28.f, 28.f);
					// <<< FIM DA MODIFICAÇÃO <<<
				}
			}
		}
	}
}

bool cBATTLEARENA::LButtonDown()
{
	// aqui gerencia os clicks no npc
	if (OpenFlag)
	{
		for (vector<sOBJECT>::iterator it = vObjects.begin(); it < vObjects.end(); it++)
		{
			auto obj = it._Ptr; // obj é um sOBJECT* (ponteiro)

			// <<< CORRIGIDO
			// Trocamos todos os '.' por '->' porque 'obj' é um ponteiro
			if (isMousePos(BaseX + obj->x, BaseY + obj->y, obj->w, obj->h))
			{
				switch (obj->ID) // <<< CORRIGIDO
				{
				case EXIT:
					Close();
					break;
				case BLUE:
				case RED:
					SelectTeam(obj); // Esta função já esperava um ponteiro, então estava certa
					break;
				case START:
					if (eState == BATTLEARENASTATE_WaitingPlayers)
					{
						SendJoinArena();
						Close();
					}
					break;
				}
			}
			// <<< FIM DA CORREÇÃO
		}
	}

	return false;
}
void cBATTLEARENA::HandlePacket(BattleArenaOpenWindow* psPacket)
{
	// aqui recebe o pacote e abre o npc
	iTimeLeft = (psPacket->iTimeLeft * 1000) + GetCurrentTime();
	eState = psPacket->eEventState;

	Open();
}

void cBATTLEARENA::HandlePacket(BattleArenaJoin* psPacket)
{
	SelectedTeam = psPacket->Team;
	bIsInsideArena = true;

	int ix = 0, iz = 0, x = 0, z = 0;
	if (SelectedTeam == 1)
	{
		ix = -23818;
		iz = 22634;
	}
	else
	{
		ix = -23781;
		iz = 21888;
	}

	WarpFieldNearPos(62, ix * fONE, iz * fONE, &x, &z);

	lpCurPlayer->SetPosi(ix * fONE, 0, iz * fONE, 0, 0, 0);
	TraceCameraPosi.x = lpCurPlayer->pX;
	TraceCameraPosi.y = lpCurPlayer->pY;
	TraceCameraPosi.z = lpCurPlayer->pZ;
	TraceTargetPosi.x = lpCurPlayer->pX;
	TraceTargetPosi.y = lpCurPlayer->pY;
	TraceTargetPosi.z = lpCurPlayer->pZ;
}

void cBATTLEARENA::HandlePacket(BattleArenaSyncData* psPacket)
{
	eState = psPacket->eEventState;

	iTimeLeft = psPacket->iTimeLeft;
	iRedPoints = psPacket->iRedPoints;
	iBluePoints = psPacket->iBluePoints;
}

void cBATTLEARENA::HandlePacket(BattleArenaRanking* psPacket)
{
	memcpy(&vPlayers, &psPacket->sPlayers, sizeof(BattleArenaUser) * 10);
}

void cBATTLEARENA::LeaveArena()
{
	iBluePoints = 0;
	iRedPoints = 0;
	SelectedTeam = 0;
	bIsInsideArena = false;
	eState = BATTLEARENASTATE_WaitingEvent;
	OpenFlag = false;
	WarpField2(3);
}

void cBATTLEARENA::SendJoinArena()
{
	if (!SelectedTeam)
	{
		cMessageBox.ShowMessageEvent("Selecione um time.");
		return;
	}

	BattleArenaJoin psPacket;
	psPacket.size = sizeof(BattleArenaJoin);
	psPacket.code = OpCode::OPCODE_BATTLE_JOIN;
	psPacket.Team = SelectedTeam;
	smWsockServer->Send((char*)&psPacket, psPacket.size, TRUE);
}

void cBATTLEARENA::AddObject(int ID, int Mat, int Mat_, int x, int y, int w, int h, bool bSelected)
{
	sOBJECT obj;

	obj.ID = ID;
	obj.Mat = Mat;
	obj.Mat_ = Mat_ ? Mat_ : Mat;
	obj.x = x;
	obj.y = y;
	obj.w = w;
	obj.h = h;
	obj.bSelected = bSelected;

	vObjects.push_back(obj);
}

sOBJECT* cBATTLEARENA::FindObject(int ID)
{
	for (vector<sOBJECT>::iterator it = vObjects.begin(); it < vObjects.end(); it++)
	{
		sOBJECT* obj = it._Ptr;
		if (obj && obj->ID == ID)
			return obj;
	}

	return nullptr;
}

void cBATTLEARENA::Open()
{
	// <<< INÍCIO DA MODIFICAÇÃO <<<
	// Ajustei as coordenadas e tamanhos dos botões
	// para ficarem melhor na nossa janela desenhada.
	// Note que os "Mat" (Mat[EXIT], etc.) não importam mais,
	// apenas o ID (EXIT, START, etc.).

	// Botão de Sair (X) - Canto superior direito
	AddObject(EXIT, 0, 0, 400, 5, 24, 20); // Mat[EXIT], Mat[EXIT_] -> 0, 0

	// Botão Iniciar - Centralizado na parte de baixo
	AddObject(START, 0, 0, 139, 310, 150, 30); // Mat[START], Mat[START_] -> 0, 0

	// Botões de Time - Centralizados no meio
	AddObject(RED, 0, 0, 89, 220, 120, 40, true); // Mat[DEFAULT], Mat[RED] -> 0, 0
	AddObject(BLUE, 0, 0, 219, 220, 120, 40, false); // Mat[DEFAULT], Mat[BLUE] -> 0, 0

	// <<< FIM DA MODIFICAÇÃO <<<

	SelectTeam(RED);

	OpenFlag = true;
}

void cBATTLEARENA::Close()
{
	OpenFlag = false;
	vObjects.clear();
}

void cBATTLEARENA::SelectTeam(sOBJECT* pObj)
{
	// NENHUMA MUDANÇA NECESSÁRIA AQUI
	// Esta lógica está perfeita e controla o
	// estado "bSelected" dos objetos.
	if (pObj->ID == RED)
	{
		SelectedTeam = 1;
		sOBJECT* pBlue = FindObject(BLUE);
		if (pBlue)
			pBlue->bSelected = false;
	}
	else
	{
		SelectedTeam = 2;
		sOBJECT* pRed = FindObject(RED);
		if (pRed)
			pRed->bSelected = false;
	}

	pObj->bSelected = true;
}

void cBATTLEARENA::SelectTeam(int ID)
{
	sOBJECT* pObj = FindObject(ID);
	if (pObj)
		SelectTeam(pObj);
}