#include "sinbaram\sinLinkHeader.h" // <--- Importante para DrawSprite, sItem, cMessageBox, etc.
#include "playmain.h"             // <--- Importante para as variáveis globais
#include "Roulette.h"               // <--- Definição da sua classe Roulette
#include "netplay.h"                // <--- Para GetAreaServerSock()
#include "smPacket.h"               // <--- Para os Opcodes


void Roulette::Init()
{
	fOpen = false; // Garante que começa fechado
	Images[0] = CreateTextureMaterial("game\\images\\roullete\\window.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Images[1] = CreateTextureMaterial("game\\images\\roullete\\btnok.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Images[2] = CreateTextureMaterial("game\\images\\roullete\\btnok_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Images[3] = CreateTextureMaterial("game\\images\\roullete\\btnclose.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Images[4] = CreateTextureMaterial("game\\images\\roullete\\btnclose_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	bImages[0] = LoadDibSurfaceOffscreen("game\\images\\roullete\\itembox.bmp");
}

bool Roulette::MouseAction(int x, int y, int w, int h)
{
	if (pRealCursorPos.x > x && pRealCursorPos.x < x + w && pRealCursorPos.y > y && pRealCursorPos.y < y + h)
		return TRUE;

	return FALSE;
}

void Roulette::DrawImage(int Image, int x, int y, int w, int h)
{
	dsDrawTexImage(Image, x, y, w - 1, h - 1, 255);
}

// Recebe a lista de itens do servidor
void Roulette::RecvList(ROULETTE_ITEM* packet)
{
	for (int cnt = 0; cnt < 100; cnt++)
	{
		if (!RecvItem[cnt].flag)
		{
			// Copia os dados do pacote para a nossa struct de cliente
			memcpy(&RecvItem[cnt], packet, sizeof(ROULETTE_ITEM));
			RecvItem[cnt].flag = true;

			for (int j = 0; j < MAX_ITEM; j++)
			{
				if (lstrcmp(sItem[j].LastCategory, RecvItem[cnt].Code) == 0)
				{
					char szFilePath[256];
					// Caminho corrigido para pegar a imagem do item
					wsprintf(szFilePath, "%s\\%s.bmp", sItem[j].ItemFilePath, sItem[j].LastCategory);

					RecvItem[cnt].Image = LoadDibSurfaceOffscreen(szFilePath);
					RecvItem[cnt].w = 44;
					RecvItem[cnt].h = 44;
					break;
				}
			}
			break;
		}
	}
}

// Envia o pedido para girar a roleta
void Roulette::SendRequest()
{
	if (Point >= 1)
	{
		Point--; // Desconta o ponto visualmente (o servidor vai confirmar)
		smTRANS_COMMAND ps;
		ps.size = sizeof(smTRANS_COMMAND);
		ps.code = OPCODE_ROULETTE_ITEM; // Opcode correto
		ps.WParam = 0;

		// CORREÇÃO: Usando a forma correta encontrada no código
		if (smWsockDataServer)
		{
			smWsockDataServer->Send((char*)&ps, ps.size, TRUE);
		}
	}
	else
	{
		cMessageBox.ShowMessageEvent("Você não tem ficha para esse processo!");
	}
}

// Abre a janela (chamado quando o servidor manda o pacote)
void Roulette::Open(smTRANS_COMMAND* packet)
{
	// Limpa os itens antigos antes de receber os novos
	Close();

	fOpen = true; // Close() seta fOpen para false, então setamos para true de novo
	Point = packet->WParam; // Pega os pontos do jogador (enviados pelo servidor)
	ItemCount = 0; // Reseta a contagem
	Opacity = 255;
	SelectItem = 0;
}

void Roulette::Close()
{
	fOpen = false;

	for (int cnt = 0; cnt < 100; cnt++)
	{
		if (RecvItem[cnt].flag)
		{
			if (RecvItem[cnt].Image)
			{
				RecvItem[cnt].Image->Release();
				RecvItem[cnt].Image = NULL;
			}
		}
	}

	memset(&RecvItem[0], 0, sizeof(CLIENT_ROULETTE_ITEM) * 100);
	ItemCount = 0;
}

// Lógica de animação
void Roulette::Main()
{
	if (!fOpen) return; // Se não estiver aberta, não faz nada

	// Pega a contagem de itens na primeira vez
	if (ItemCount == 0) {
		for (int cnt = 0; cnt < 100; cnt++) {
			if (RecvItem[cnt].flag) ItemCount++;
			else break;
		}
		if (ItemCount == 0) return; // Ainda não recebeu itens, não gira
	}


	if (Opacity > 0)
	{
		Opacity -= 25;
	}
	else
	{
		Opacity = 255;
		SelectItem++;

		if (SelectItem >= ItemCount)
		{
			SelectItem = 0;
		}
	}
}

// Lógica de desenho
void Roulette::Draw()
{
	if (fOpen)
	{
		int WinX = WinSizeX / 2 - 165;
		int WinY = WinSizeY / 2 - 219;
		DrawImage(Images[0], WinX, WinY, 331, 438); // Janela

		// CORREÇÃO: Usando DrawSprite ao invés de DrawSpriteOpacity (versão sem transparência variável)
		DrawSprite(WinX + 131, WinY + 174, bImages[0], 0, 0, 68, 90, 255); // Item Box BG

		SIZE size;
		FontType = 1;
		GetFontTextExtentPoint("[Roleta]", 9, &size);
		dsTextLineOut(WinX + 165 - size.cx / 2, WinY + 40, "[Roleta]", 9);
		FontType = 0;
		char szBuff[256];
		wsprintf(szBuff, "Você tem %d fichas disponiveis", Point);
		GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
		dsTextLineOut(WinX + 165 - size.cx / 2, WinY + 284, szBuff, strlen(szBuff));
		wsprintf(szBuff, "a roleta tem o custo de uma ficha.");
		GetFontTextExtentPoint(szBuff, strlen(szBuff), &size);
		dsTextLineOut(WinX + 165 - size.cx / 2, WinY + 304, szBuff, strlen(szBuff));

		// Botão OK (Girar)
		if (MouseAction(WinX + 65, WinY + 400, 93, 23))
			DrawImage(Images[2], WinX + 65, WinY + 400, 93, 23); // Hover
		else
			DrawImage(Images[1], WinX + 65, WinY + 400, 93, 23); // Normal

		// Botão Fechar
		if (MouseAction(WinX + 175, WinY + 400, 93, 21))
			DrawImage(Images[4], WinX + 175, WinY + 400, 93, 23); // Hover
		else
			DrawImage(Images[3], WinX + 175, WinY + 400, 93, 23); // Normal

		// CORREÇÃO: Desenha o item usando DrawSprite com a opacidade calculada
		// Nota: Se você precisa da opacidade variável, você pode usar o último parâmetro da DrawSprite
		if (ItemCount > 0 && RecvItem[SelectItem].Image) {
			DrawSprite(WinX + 165 - (RecvItem[SelectItem].w / 2),
				WinY + 219 - (RecvItem[SelectItem].h / 2),
				RecvItem[SelectItem].Image,
				0, 0,
				RecvItem[SelectItem].w,
				RecvItem[SelectItem].h,
				Opacity); // Opacidade variável
		}
	}
}