#include "CManufactureWindow.h"
#include "drawsub.h" // Precisamos disso para desenhar

CManufactureWindow cManufactureWindow;

CManufactureWindow* CManufactureWindow::getInstance()
{
	return &cManufactureWindow;
}

void CManufactureWindow::Init()
{
	BuildWindow1();
}

// --- FUNÇÃO MODIFICADA (Correção 1 de 2) ---
void CManufactureWindow::Render()
{
	if (!pWindow1)
		return;

	if (pWindow1->isVisible())
		Resize();

	// Atualiza o texto da chance ANTES de desenhar
	if (pWindow1->isVisible())
	{
		UpdateChanceText();
	}

	// 1. Desenha a janela principal (slots, itens, etc)
	// ISSO PODE FAZER OS ITENS DE TRÁS ATIVAREM O sinShowItemInfoFlag
	pWindow1->Render(0, 0, WinSizeX, WinSizeY, 0, 0);

	// 2. Se a janela estiver visível, desenha nossa UI customizada POR CIMA
	if (pWindow1->isVisible())
	{
		int BaseX = pWindow1->getX();
		int BaseY = pWindow1->getY();
		DrawCustomUI(BaseX, BaseY); // Desenha o pop-up

		// --- INÍCIO DA CORREÇÃO 1 (Bloquear Tooltip) ---
		// Como você pediu: se o pop-up estiver aberto,
		// nada atrás dele deve interagir.
		if (bUpgradePopupOpen)
		{
			// Checa se o mouse está dentro da área do pop-up
			if (isMousePos(rPopupRect.left, rPopupRect.top, rPopupRect.right - rPopupRect.left, rPopupRect.bottom - rPopupRect.top))
			{
				// Força a flag do tooltip a ser 0.
				// Isso impede que o status do item (ShowItemInfo)
				// seja desenhado por CIMA do nosso pop-up.
				sinShowItemInfoFlag = 0;
			}
		}
		// --- FIM DA CORREÇÃO 1 ---
	}
}

// --- NOVA FUNÇÃO (Caminho 2) ---
// Esta função atualiza o texto principal da chance em tempo real
void CManufactureWindow::UpdateChanceText()
{
	if (!pWindow1 || !bHasUpgradesAvailable)
		return;

	auto pChanceText = pWindow1->GetElement<UIText>(Craft_ChanceCraftar);
	if (!pChanceText)
		return;

	// 1. Começa com a chance base
	int currentChance = BaseChance;

	// 2. Adiciona o bônus de coin, se houver
	if (SelectedUpgradeLevel >= 1 && SelectedUpgradeLevel <= 3)
	{
		// (SelectedUpgradeLevel é 1, 2, ou 3, mas o array é 0, 1, 2)
		currentChance += vCoinUpgrades[SelectedUpgradeLevel - 1].ExtraChance;
	}

	// 3. Formata o texto e atualiza o elemento
	char buff[64];
	wsprintf(buff, "Chance de sucesso: %d%%", currentChance);
	pChanceText->setText(buff);

	// 4. Re-centraliza o texto
	pChanceText->setX((pWindow1->getWidth() - pChanceText->getWidth()) / 2);
}


// --- NOVA FUNÇÃO DE DESENHO (Caminho 2) ---
void CManufactureWindow::DrawCustomUI(int BaseX, int BaseY)
{
	// 1. Se não houver upgrades, não desenha nada
	if (!bHasUpgradesAvailable)
		return;

	// 2. Desenha o botão principal
	DrawPopupButton(BaseX, BaseY);

	// 3. Se o pop-up estiver aberto, desenha o pop-up
	if (bUpgradePopupOpen)
	{
		DrawPopup(BaseX, BaseY);
	}
}

// --- FUNÇÃO MODIFICADA (Caminho 2) ---
// --- SUBSTITUÍDO O BOTÃO PELO "coin.png" ---
void CManufactureWindow::DrawPopupButton(int BaseX, int BaseY)
{
	// --- Posição e Tamanho (Baseado nas suas medidas) ---
	int btnX = BaseX + 255;
	int btnY = BaseY + 117;
	int btnW = 90;
	int btnH = 14;

	// Salva a área de clique (CORRIGIDO)
	rMainUpgradeButton = { btnX, btnY, btnX + btnW, btnY + btnH };

	// --- INÍCIO DA NOVA MUDANÇA (Substituir por coin.png) ---

	// Define a transparência (Alfa)
	int alpha = 255; // Sólido por padrão

	// Muda a transparência no Hover
	if (isMousePos(rMainUpgradeButton.left, rMainUpgradeButton.top, btnW, btnH))
	{
		alpha = 200; // Fica um pouco transparente no hover
	}

	// Verifica se a textura foi carregada antes de desenhar
	if (MatCoinIcon)
	{
		// Desenha a imagem "coin.png" no lugar do botão
		dsDrawTexImage(MatCoinIcon, (float)btnX, (float)btnY, (float)btnW, (float)btnH, alpha);
	}
	// --- FIM DA NOVA MUDANÇA ---

	// NÃO desenhamos mais a caixa colorida ou o texto
}

// --- FUNÇÃO MODIFICADA (Caminho 2) ---
void CManufactureWindow::DrawPopup(int BaseX, int BaseY)
{
	// Posição e tamanho do Pop-up
	int popX = BaseX + 50;
	int popY = BaseY + 150;
	int popW = 260;
	int popH = 100;

	rPopupRect = { popX, popY, popX + popW, popY + popH };

	// Desenha o fundo do pop-up
	dsDrawColorBoxFloat(D3DCOLOR_RGBA(10, 10, 10, 220), (float)popX, (float)popY, (float)popW, (float)popH);
	// Desenha a borda
	dsDrawColorBoxFloat(D3DCOLOR_RGBA(200, 150, 50, 255), (float)popX, (float)popY, (float)popW, 2);
	dsDrawColorBoxFloat(D3DCOLOR_RGBA(200, 150, 50, 255), (float)popX, (float)(popY + popH - 2), (float)popW, 2);
	dsDrawColorBoxFloat(D3DCOLOR_RGBA(200, 150, 50, 255), (float)popX, (float)popY, 2, (float)popH);
	dsDrawColorBoxFloat(D3DCOLOR_RGBA(200, 150, 50, 255), (float)(popX + popW - 2), (float)popY, 2, (float)popH);

	// Título
	SetFontTextColor(RGB(255, 215, 0));
	dsTextLineOut(popX + 10, popY + 8, "Selecione o Nivel de Upgrade:", lstrlen("Selecione o Nivel de Upgrade:"));

	// Botão 'X' de Fechar
	int closeX = popX + popW - 18;
	int closeY = popY + 6;
	rPopupCloseButton = { closeX, closeY, closeX + 12, closeY + 12 };

	bool hoverClose = isMousePos(rPopupCloseButton.left, rPopupCloseButton.top, 12, 12);
	SetFontTextColor(hoverClose ? RGB(255, 0, 0) : RGB(200, 200, 200));
	dsTextLineOut(closeX, closeY, "X", lstrlen("X"));


	// Desenha as 3 opções
	int lineY = popY + 30;
	char priceBuff[32];
	char textBuff[128];

	for (int i = 0; i < 3; i++)
	{
		// Pula se este nível não estiver configurado
		if (vCoinUpgrades[i].CoinPrice <= 0 || vCoinUpgrades[i].ExtraChance <= 0)
		{
			rPopupCheckbox[i] = { 0, 0, 0, 0 }; // Zera o rect de clique
			continue;
		}

		int checkX = popX + 10;
		int checkY = lineY;
		int checkW = 14;
		int checkH = 14;
		rPopupCheckbox[i] = { checkX, checkY, checkX + checkW, checkY + checkH }; // Salva área de clique

		// --- NOVO (Caminho 2) ---
		// Desenha o checkbox com código, em vez de usar .png
		// 1. Desenha a borda do checkbox
		dsDrawColorBoxFloat(D3DCOLOR_RGBA(150, 150, 150, 255), (float)checkX, (float)checkY, (float)checkW, (float)checkH);
		// 2. Desenha o fundo
		dsDrawColorBoxFloat(D3DCOLOR_RGBA(30, 30, 30, 255), (float)(checkX + 1), (float)(checkY + 1), (float)(checkW - 2), (float)(checkH - 2));

		// 3. Se estiver selecionado, desenha a "marquinha" verde
		if (SelectedUpgradeLevel == (i + 1))
		{
			dsDrawColorBoxFloat(D3DCOLOR_RGBA(0, 255, 0, 255), (float)(checkX + 3), (float)(checkY + 3), (float)(checkW - 6), (float)(checkH - 6));
		}
		// --- FIM DO NOVO ---

		// Desenha o texto da opção
		ZeroMemory(priceBuff, sizeof(priceBuff));
		NumLineComa(vCoinUpgrades[i].CoinPrice, priceBuff);
		wsprintf(textBuff, "Chance: +%d%% | Custo: %s Coins", vCoinUpgrades[i].ExtraChance, priceBuff);

		SetFontTextColor(RGB(220, 220, 200));
		dsTextLineOut(checkX + checkW + 5, checkY + 2, textBuff, lstrlen(textBuff)); // Posição do texto ajustada

		lineY += 22; // Próxima linha
	}
}

void CManufactureWindow::Resize()
{
	if (!pWindow1)
		return;

	pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
	pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);
}

// --- FUNÇÃO CORRIGIDA (Caminho 2) ---
bool CManufactureWindow::OnMouseClick(bool Type)
{
	// A lógica original era 'Type ? Down : Up'
	// Então 'Type == false' é 'Up'.
	// Só processamos cliques 'Down' (Type == true)
	if (!pWindow1 || !pWindow1->isVisible() || Type == false)
		return false;

	int BaseX = pWindow1->getX();
	int BaseY = pWindow1->getY();

	// 1. Nossa UI customizada tem prioridade de clique
	// OnMouseClickCustomUI só é chamada em cliques 'Down', o que está correto.
	if (OnMouseClickCustomUI(BaseX, BaseY))
	{
		return true; // Clique foi pego pela nossa UI (pop-up, etc)
	}

	// 2. Se não foi na nossa UI, deixa o framework padrão tratar
	// Converte o 'bool Type' de volta para 'CLICKS'
	return pWindow1->OnMouseClick(Type ? Down : Up, 0, 0, WinSizeX, WinSizeY, 0, 0);
}

// --- FUNÇÃO MODIFICADA (Caminho 2) ---
bool CManufactureWindow::OnMouseClickCustomUI(int BaseX, int BaseY)
{
	// 1. Se o Pop-up estiver aberto, ele tem prioridade
	if (bUpgradePopupOpen)
	{
		// Clicou no 'X' de fechar?
		if (isMousePos(rPopupCloseButton.left, rPopupCloseButton.top, 12, 12))
		{
			bUpgradePopupOpen = false;
			return true; // Consumiu o clique
		}

		// Clicou em algum checkbox?
		for (int i = 0; i < 3; i++)
		{
			if (vCoinUpgrades[i].CoinPrice <= 0) continue; // Pula se não for válido

			// Pega o tamanho do checkbox que desenhamos
			int checkW = rPopupCheckbox[i].right - rPopupCheckbox[i].left;
			int checkH = rPopupCheckbox[i].bottom - rPopupCheckbox[i].top;

			if (isMousePos(rPopupCheckbox[i].left, rPopupCheckbox[i].top, checkW, checkH))
			{
				// Se clicou no que já estava selecionado, des-seleciona
				if (SelectedUpgradeLevel == (i + 1))
					SelectedUpgradeLevel = 0;
				else // Senão, seleciona este
					SelectedUpgradeLevel = (i + 1);

				return true; // Consumiu o clique
			}
		}

		// Clicou em qualquer lugar dentro do pop-up?
		if (isMousePos(rPopupRect.left, rPopupRect.top, rPopupRect.right - rPopupRect.left, rPopupRect.bottom - rPopupRect.top))
		{
			return true; // Consome o clique (para não clicar "através" do pop-up)
		}
	}

	// 2. Se o pop-up estiver fechado, checa o botão principal
	if (bHasUpgradesAvailable)
	{
		if (isMousePos(rMainUpgradeButton.left, rMainUpgradeButton.top, rMainUpgradeButton.right - rMainUpgradeButton.left, rMainUpgradeButton.bottom - rMainUpgradeButton.top))
		{
			bUpgradePopupOpen = !bUpgradePopupOpen; // Abre/Fecha o pop-up
			return true; // Consumiu o clique
		}
	}

	// Não clicou em nenhuma UI nossa
	return false;
}


// --- INÍCIO DA CORREÇÃO 2 (Bloquear Hover) ---
void CManufactureWindow::OnMouseMove()
{
	if (!pWindow1)
		return;

	// Se o pop-up de moedas estiver aberto
	if (bUpgradePopupOpen)
	{
		// Checa se o mouse está dentro da área do pop-up
		// (isMousePos usa o pCursorPos global)
		if (isMousePos(rPopupRect.left, rPopupRect.top, rPopupRect.right - rPopupRect.left, rPopupRect.bottom - rPopupRect.top))
		{
			// O mouse está sobre o pop-up.
			// Não fazemos nada e retornamos.
			// Isso "consome" o evento de movimento e impede que
			// pWindow1->OnMouseMove seja chamado.
			return;
		}
	}
	// --- FIM DA CORREÇÃO 2 ---

	// Se o pop-up está fechado ou o mouse está fora dele,
	// processa o movimento normalmente.
	pWindow1->OnMouseMove(0, 0, WinSizeX, WinSizeY, 0, 0);
}
// --- FIM DA CORREÇÃO ---

void CManufactureWindow::HandlePacket(PacketOpenManufactureWindow* psPacket)
{
	pWindow1->show();
}

// --- FUNÇÃO MODIFICADA (Caminho 2) ---
// --- CORREÇÃO DE CRASH ADICIONADA ---
// --- CORREÇÃO DE OVERLAP E SCROLL ADICIONADA ---
void CManufactureWindow::HandlePacket(PacketRecipeInfo* psPacket)
{
	// PROTEÇÃO CONTRA NULL
	if (!psPacket || !pWindow1)
		return;

	// --- INÍCIO DA CORREÇÃO DE SCROLL (Bug de Reset) ---
	// Deleta a janela de preview antiga (com sua scrollbar e iMaxY bugados)
	// e cria uma nova e limpa.
	pWindow1->RemoveElementByID(Craft_ReviewItens);
	auto pPreviewWindow = new UIWindow(Craft_ReviewItens, 51, 167, 22 * 12, 22 * 6);
	pWindow1->AddElement(pPreviewWindow);
	// --- FIM DA CORREÇÃO DE SCROLL ---

	auto pChanceText = pWindow1->GetElement<UIText>(Craft_ChanceCraftar);
	auto pPriceText = pWindow1->GetElement<UIText>(Craft_Preco);

	// Reseta o estado
	SelectedUpgradeLevel = 0;
	bUpgradePopupOpen = false;
	bHasUpgradesAvailable = false;
	BaseChance = 0; // Reseta a chance base
	ZeroMemory(vCoinUpgrades, sizeof(vCoinUpgrades));

	if (pPreviewWindow && pChanceText && pPriceText)
	{
		// Limpa a lista de ponteiros de item (deletando cada um)
		for (auto pItem : vResultItems)
		{
			if (pItem)
				delete pItem;
		}
		vResultItems.clear();


		// --- NOVO (Caminho 2) ---
		// Salva a chance base para nossa função de update
		BaseChance = psPacket->Chance;
		// --- FIM DO NOVO ---

		pChanceText->setText(FormatString("Chance de sucesso: %d%%", psPacket->Chance));
		pChanceText->setX((pWindow1->getWidth() - pChanceText->getWidth()) / 2);
		pChanceText->show();

		char buff[255] = {};
		NumLineComa(psPacket->Price, buff);
		pPriceText->setText(buff);
		pPriceText->show();

		Price = psPacket->Price;

		memcpy(StoneCode, psPacket->StoneCode, sizeof(psPacket->StoneCode));

		// Copia os dados do upgrade para nossa variável local
		memcpy(vCoinUpgrades, psPacket->CoinUpgrades, sizeof(psPacket->CoinUpgrades));

		// Verifica se temos pelo menos 1 upgrade válido
		for (int i = 0; i < 3; i++)
		{
			if (vCoinUpgrades[i].CoinPrice > 0 && vCoinUpgrades[i].ExtraChance > 0)
			{
				bHasUpgradesAvailable = true;
				break;
			}
		}

		// Exibe os itens de resultado
		for (int i = 0; i < psPacket->Count; i++)
		{
			for (int cnt = 0; cnt < MAX_ITEM; cnt++)
			{
				if (sItem[cnt].CODE == psPacket->ResultItem[i].CODE)
				{
					sITEM* pNewItem = new sITEM();
					if (!pNewItem) continue;

					memcpy(pNewItem, &sItem[cnt], sizeof(sITEM));
					memcpy(&pNewItem->sItemInfo, &psPacket->ResultItem[i], sizeof(sITEMINFO));

					bool canPut = true;

					// --- INÍCIO DA CORREÇÃO DE SCROLL (Bug do Loop) ---
					// Aumenta o loop de 6 para 20 fileiras para permitir que os itens
					// fiquem "fora da tela" e ativem a scrollbar.
					for (int cnty = 0; cnty < 20 * 22; cnty += 22) // Antes: 6 * 22
					// --- FIM DA CORREÇÃO DE SCROLL ---
					{
						for (int cntx = 0; cntx < 12 * 22; cntx += 22)
						{
							canPut = true;
							for (auto StoredItem : vResultItems)
							{
								// --- INÍCIO DA CORREÇÃO DE OVERLAP (Bug de Colisão) ---
								// Checagem AABB (Axis-Aligned Bounding Box)

								// Bounding box do Novo Item
								int A_x1 = cntx;
								int A_y1 = cnty;
								int A_x2 = cntx + pNewItem->w;
								int A_y2 = cnty + pNewItem->h;

								// Bounding box do Item Armazenado
								int B_x1 = StoredItem->x;
								int B_y1 = StoredItem->y;
								int B_x2 = StoredItem->x + StoredItem->w;
								int B_y2 = StoredItem->y + StoredItem->h;

								// Checa a colisão
								if (A_x1 < B_x2 && A_x2 > B_x1 && A_y1 < B_y2 && A_y2 > B_y1)
									// --- FIM DA CORREÇÃO DE OVERLAP ---
								{
									canPut = false;
									break;
								}
							}

							if (canPut)
							{
								pNewItem->x = cntx;
								pNewItem->y = cnty;

								vResultItems.push_back(pNewItem);

								auto pImage = new UIImage(0, (char*)FormatString("image\\Sinimage\\Items\\%s\\it%s.bmp", pNewItem->ItemFilePath, pNewItem->DorpItem), cntx, cnty);
								pImage->setHoverFunc(std::bind(&CManufactureWindow::OnPreviewHover, this, pNewItem));

								pPreviewWindow->AddElement(pImage);
								break;
							}
						}

						if (canPut)
							break;
					}

					if (!canPut)
					{
						delete pNewItem;
					}

					break;
				}
			}
		}
	}
}

// --- FUNÇÃO MODIFICADA (Caminho 2) ---
void CManufactureWindow::BuildWindow1()
{
	pWindow1 = new UIWindow(0, "game\\Images\\Manufacture\\background.png", 0, 0);
	pWindow1->setHeight(pWindow1->getHeight() + 50);
	pWindow1->setX((WinSizeX - pWindow1->getWidth()) / 2);
	pWindow1->setY((WinSizeY - pWindow1->getHeight()) / 2);

	pWindow1->AddElement(new UIButton(0, "game\\Images\\Manufacture\\close.png", "game\\Images\\Manufacture\\close_.png", 337, 7, true, false, std::bind(&CManufactureWindow::Close, this)));
	pWindow1->AddElement(new UIButton(0, "game\\Images\\Manufacture\\craft.png", "game\\Images\\Manufacture\\craft_.png", 136, 304, true, false, std::bind(&CManufactureWindow::OnCraftButtonClick, this)));

	vector<POINT> FramePos = {
		{220, 60},  {242, 60}, {264, 60},
		{220, 82},  {242, 82}, {264, 82}
	};

	int count = 0;
	for (auto pos : FramePos)
	{
		auto pItemFrame = new UIItemFrame(Craft_Slots + count++, pos.x, pos.y, 22, 22);
		pItemFrame->setHover(std::bind(&CManufactureWindow::OnFrameHover, this, pItemFrame, &MouseItem));
		pWindow1->AddElement(pItemFrame);
	}

	auto pMainFrame = new UIItemFrame(Craft_Receita, 81, 58, 66, 44);
	pMainFrame->setHover(std::bind(&CManufactureWindow::OnMainFrameHover, this, pMainFrame, &MouseItem));
	pMainFrame->setPutFunc(std::bind(&CManufactureWindow::OnPutRecipe, this, pMainFrame));
	pMainFrame->setPickFunc(std::bind(&CManufactureWindow::OnPickRecipe, this));
	pWindow1->AddElement(pMainFrame);

	pWindow1->AddElement(new UIWindow(Craft_ReviewItens, 51, 167, 22 * 12, 22 * 6));

	auto pChanceText = new UIText(Craft_ChanceCraftar, "Chance: 0%", 138, 111);
	pChanceText->hide();
	pWindow1->AddElement(pChanceText);

	auto pPriceText = new UIText(Craft_Preco, "0", 134, 143);
	pPriceText->hide();
	pWindow1->AddElement(pPriceText);

	// --- INÍCIO DA NOVA MUDANÇA (Ícone) ---
	// Carrega a textura do coin.png
	// ATENÇÃO: Verifique se o caminho "coin.png" está correto.
	// Talvez precise ser "game\\images\\coin.png" ou algo assim.
	MatCoinIcon = CreateTextureMaterial("game\\images\\Manufacture\\coin.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	

	pWindow1->hide();
}

// --- FUNÇÃO MODIFICADA (Caminho 2) ---
// --- CORREÇÃO DE SCROLL ADICIONADA ---
void CManufactureWindow::Close()
{
	if (MouseItem.Flag)
		return;

	auto pMainFrame = pWindow1->GetElement<UIItemFrame>(Craft_Receita);
	if (pMainFrame)
	{
		if (pMainFrame->getItem()->Flag)
		{
			pMainFrame->pickItem(&MouseItem);
			cInvenTory.AutoSetInvenItem(&MouseItem);
		}
	}

	// --- INÍCIO DA CORREÇÃO DE SCROLL (Bug de Reset) ---
	// Remove a janela de preview (e sua scrollbar) ao fechar
	auto pPreviewWindow = pWindow1->GetElement<UIWindow>(Craft_ReviewItens);
	if (pPreviewWindow)
	{
		pWindow1->RemoveElementByID(Craft_ReviewItens);
	}
	// --- FIM DA CORREÇÃO DE SCROLL ---

	// Deleta todos os sITEM* que alocamos
	for (auto pItem : vResultItems)
	{
		if (pItem)
			delete pItem;
	}
	vResultItems.clear();

	auto pChanceText = pWindow1->GetElement<UIText>(Craft_ChanceCraftar);
	auto pPriceText = pWindow1->GetElement<UIText>(Craft_Preco);

	if (pChanceText)
		pChanceText->hide();

	if (pPriceText)
		pPriceText->hide();

	// Reseta nosso estado customizado
	SelectedUpgradeLevel = 0;
	bUpgradePopupOpen = false;
	bHasUpgradesAvailable = false;
	BaseChance = 0; // Reseta a chance base

	pWindow1->hide();
}

void CManufactureWindow::Help()
{
}

// --- FUNÇÃO OnSelectUpgrade REMOVIDA (Caminho 2) ---
// (A lógica agora está em OnMouseClickCustomUI)


// --- FUNÇÃO MODIFICADA (Caminho 2) ---
// --- CORREÇÃO DO BACKUP INSERIDA ---
void CManufactureWindow::OnCraftButtonClick()
{
	if (sinChar->Money < Price)
	{
		cMessageBox.ShowMessageEvent("Você não tem gold suficiente.");
		return;
	}

	auto pMainFrame = pWindow1->GetElement<UIItemFrame>(Craft_Receita);
	PacketManufactureRecipe sPacket = {};
	sITEM* pRecipe = pMainFrame->getItem();
	vector<sITEM*> vRunes; // Usado para o ZeroMemory

	sPacket.code = OpCode::OPCODE_MANUFACTURE_RECIPE;
	sPacket.size = sizeof(sPacket);

	// Envia o nível de upgrade que salvamos na nossa variável
	sPacket.UpgradeLevel = SelectedUpgradeLevel;

	if (pRecipe->Flag)
	{
		bool bValid = true;
		lstrcpy(sPacket.Recipe.ItemCode, pRecipe->LastCategory);
		sPacket.Recipe.Code = pRecipe->CODE;
		sPacket.Recipe.Head = pRecipe->sItemInfo.ItemHeader.Head;
		sPacket.Recipe.ChkSum = pRecipe->sItemInfo.ItemHeader.dwChkSum;

		for (int i = 0; i < 6; i++)
		{
			auto pItemFrame = pWindow1->GetElement<UIItemFrame>(Craft_Slots + i);
			if (pItemFrame)
			{
				auto pItem = pItemFrame->getItem();
				if (StoneCode[i][0] && pItem->Flag && !lstrcmpi(StoneCode[i], pItem->LastCategory))
				{
					lstrcpy(sPacket.Runes[i].ItemCode, pItem->LastCategory);
					sPacket.Runes[i].Code = pItem->CODE;
					sPacket.Runes[i].Head = pItem->sItemInfo.ItemHeader.Head;
					sPacket.Runes[i].ChkSum = pItem->sItemInfo.ItemHeader.dwChkSum;

					// Adiciona ao vetor para o ZeroMemory (do backup)
					vRunes.push_back(pItem);
				}
				else if (StoneCode[i][0])
				{
					bValid = false;
					break;
				}
				else break;
			}
		}

		if (bValid)
		{
			// --- INÍCIO DA CORREÇÃO (Baseado no seu Backup) ---
			// Deleta os itens da memória do CLIENTE e subtrai o dinheiro
			// Isso é o que estava faltando e causando o erro no servidor.
			ZeroMemory(pRecipe, sizeof(sITEM));

			for (auto pItem : vRunes)
				ZeroMemory(pItem, sizeof(sITEM));

			sinMinusMoney(Price);
			// --- FIM DA CORREÇÃO ---

			smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);

			Close();
		}
		else
		{
			cMessageBox.ShowMessageEvent("Runas incorretas.");
			return;
		}
	}
}

void CManufactureWindow::OnFrameHover(UIItemFrame* pItemFrame, sITEM* pItem)
{
	if (!pItemFrame || !pItem)
		return;

	bool canPut = false;
	if (pItem->Flag)
	{
		DWORD itemCode = (pItem->CODE & sinITEM_MASK2);

		if (itemCode == sinPR1 || itemCode == sinPR2 || itemCode == sinPR3 || itemCode == sinPR4)
		{
			int frameID = pItemFrame->getID() - 0x100;
			if (!lstrcmpi(pItem->LastCategory, StoneCode[frameID]))
				canPut = true;
		}
	}
	else if (pItemFrame->getItem()->Flag)
		canPut = true;

	pItemFrame->setPutItem(canPut);
}

void CManufactureWindow::OnMainFrameHover(UIItemFrame* pItemFrame, sITEM* pItem)
{
	if (!pItemFrame || !pItem)
		return;

	if (pItem->Flag)
	{
		DWORD itemCode = (pItem->CODE & sinITEM_MASK2);

		if (itemCode == sinWR1 || itemCode == sinDR1)
			pItemFrame->setPutItem(true);
		else
			pItemFrame->setPutItem(false);
	}
	else if (pItemFrame->getItem()->Flag)
		pItemFrame->setPutItem(true);
	else
		pItemFrame->setPutItem(false);
}

void CManufactureWindow::OnPutRecipe(UIItemFrame* pItemFrame)
{
	ResetRuneFrames();

	sITEM* pItem = pItemFrame->getItem();
	PacketGetRecipe sPacket;
	sPacket.size = sizeof(sPacket);
	sPacket.code = OpCode::OPCODE_GET_RECIPE;
	lstrcpy(sPacket.RecipeCode, pItem->LastCategory);
	smWsockServer->Send((char*)&sPacket, sPacket.size, TRUE);
}

void CManufactureWindow::OnPreviewHover(sITEM* pItem)
{
	// --- CORREÇÃO DE CRASH ---
	// Adiciona uma verificação de ponteiro nulo
	if (!pItem)
		return;
	// --- FIM DA CORREÇÃO ---

	int bkpx = pItem->x;
	int bkpy = pItem->y;
	pItem->x = pCursorPos.x;
	pItem->y = pCursorPos.y;
	cItem.ShowItemInfo(pItem, 1);
	sinShowItemInfoFlag = 1;
	pItem->x = bkpx;
	pItem->y = bkpy;
}

// --- FUNÇÃO MODIFICADA (Caminho 2) ---
// --- CORREÇÃO DE SCROLL E MEMORY LEAK ADICIONADA ---
void CManufactureWindow::OnPickRecipe()
{
	// --- INÍCIO DA CORREÇÃO DE SCROLL (Bug de Reset) ---
	// Remove a janela de preview (e sua scrollbar) ao pegar o item
	auto pPreviewWindow = pWindow1->GetElement<UIWindow>(Craft_ReviewItens);
	if (pPreviewWindow)
	{
		pWindow1->RemoveElementByID(Craft_ReviewItens);
	}
	// Recria a janela limpa
	pPreviewWindow = new UIWindow(Craft_ReviewItens, 51, 167, 22 * 12, 22 * 6);
	pWindow1->AddElement(pPreviewWindow);
	// --- FIM DA CORREÇÃO DE SCROLL ---

	auto pChanceText = pWindow1->GetElement<UIText>(Craft_ChanceCraftar);
	auto pPriceText = pWindow1->GetElement<UIText>(Craft_Preco);

	if (pPreviewWindow && pChanceText && pPriceText)
	{
		// Deleta todos os sITEM* que alocamos
		for (auto pItem : vResultItems)
		{
			if (pItem)
				delete pItem;
		}
		vResultItems.clear();

		pChanceText->hide();
		pPriceText->hide();

		// Reseta nosso estado customizado
		bHasUpgradesAvailable = false;
		bUpgradePopupOpen = false;
		SelectedUpgradeLevel = 0;
		BaseChance = 0; // Reseta a chance base

		ResetRuneFrames();
		ZeroMemory(StoneCode, sizeof(StoneCode));
	}
}

void CManufactureWindow::ResetRuneFrames()
{
	for (int i = 0; i < 12; i++)
	{
		auto pItemFrame = pWindow1->GetElement<UIItemFrame>(Craft_Slots + i);
		if (pItemFrame)
		{
			if (pItemFrame->getItem()->Flag)
			{
				sITEM tempItem;
				pItemFrame->pickItem(&tempItem);
				cInvenTory.AutoSetInvenItem(&tempItem);
			}
		}
	}
}

// --- INÍCIO DA CORREÇÃO DE SCROLL (Mouse Wheel) ---
void CManufactureWindow::MouseWheel(short zDelta)
{
	// Se a janela não estiver aberta, não faz nada
	if (!pWindow1 || !pWindow1->isVisible())
		return;

	// Passa o evento de scroll para a janela principal (pWindow1)
	// A pWindow1 (que é uma UIWindow) vai automaticamente
	// passar o evento para seus filhos, incluindo a pPreviewWindow
	// e sua UIVerticalScroll.
	pWindow1->OnMouseScroll(zDelta, 0, 0, WinSizeX, WinSizeY, 0, 0);
}
// --- FIM DA CORREÇÃO ---