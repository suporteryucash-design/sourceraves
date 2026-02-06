#include "sinbaram/sinLinkHeader.h"
#include "netplay.h"
#include "cQuestWindow.h"
#include "smLib3d/smTexture.h"
#include "drawsub.h"
#include "field.h"

extern int sinGetKeyClick(int num);
extern bool isMousePos(int x, int y, int w, int h);
extern int WinSizeX;
extern int WinSizeY;
extern int dsDrawColorBoxFloat(DWORD Color, float x, float y, float sizeX, float sizeY);
// Assume-se que as declarações de cMessageBox, OpCode e smWsockServer
// estão nos cabeçalhos já incluídos ou em outros arquivos do projeto.


//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

cQUESTWINDOW cQuestWindow;

void cQUESTWINDOW::ResizeQuickWindow()
{
	// Posição padrão da janela Rápida: canto superior direito com margem
	BaseCurX = WinSizeX - 220;
	BaseCurY = 30;
}

void cQUESTWINDOW::Init()
{
	pCurrentTab = 0;

	// Caminho base para as imagens do HUD Rápido
	const char* QUICK_PATH = "game\\GUI\\Quest\\images\\Current\\";
	char temp_path[256]; // Buffer para construir o caminho completo do arquivo

	Mat[BG] = CreateTextureMaterial("game\\GUI\\Quest\\images\\background.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[CLOSE] = CreateTextureMaterial("game\\GUI\\Quest\\images\\close.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[PROGRESS_TAB] = CreateTextureMaterial("game\\GUI\\Quest\\images\\progress_tab.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[PROGRESS_TAB_] = CreateTextureMaterial("game\\GUI\\Quest\\images\\progress_tab_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[LIST_TAB] = CreateTextureMaterial("game\\GUI\\Quest\\images\\list_tab.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[LIST_TAB_] = CreateTextureMaterial("game\\GUI\\Quest\\images\\list_tab_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[SPOILER_DAILY] = CreateTextureMaterial("game\\GUI\\Quest\\images\\spoiler_daily.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[SPOILER_Repeated] = CreateTextureMaterial("game\\GUI\\Quest\\images\\spoiler_repeat.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[SPOILER_QUESTS] = CreateTextureMaterial("game\\GUI\\Quest\\images\\spoiler_quests.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[SPOILER_PROGRESS] = CreateTextureMaterial("game\\GUI\\Quest\\images\\spoiler_progress.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[SPOILER_FINALIZED] = CreateTextureMaterial("game\\GUI\\Quest\\images\\spoiler_finalized.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[SPOILER_OPEN] = CreateTextureMaterial("game\\GUI\\Quest\\images\\spoiler_open.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[SPOILER_CLOSE] = CreateTextureMaterial("game\\GUI\\Quest\\images\\spoiler_close.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[ACCEPT_QUEST] = CreateTextureMaterial("game\\GUI\\Quest\\images\\accept.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[ACCEPT_QUEST_] = CreateTextureMaterial("game\\GUI\\Quest\\images\\accept_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[CANCEL_QUEST] = CreateTextureMaterial("game\\GUI\\Quest\\images\\cancel.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[CANCEL_QUEST_] = CreateTextureMaterial("game\\GUI\\Quest\\images\\cancel_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[GET_REWARD] = CreateTextureMaterial("game\\GUI\\Quest\\images\\get_reward.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	Mat[GET_REWARD_] = CreateTextureMaterial("game\\GUI\\Quest\\images\\get_reward_.tga", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	// >>> INÍCIO DO CARREGAMENTO DO HUD RÁPIDO

	// Mat[QUICK_BG_TOP]
	wsprintf(temp_path, "%s%s", QUICK_PATH, "bg_top.png");
	Mat[QUICK_BG_TOP] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	// Mat[QUICK_BG_MIDDLE]
	wsprintf(temp_path, "%s%s", QUICK_PATH, "bg_middle.png");
	Mat[QUICK_BG_MIDDLE] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	// Mat[QUICK_BG_BOTTOM]
	wsprintf(temp_path, "%s%s", QUICK_PATH, "bg_bottom.png");
	Mat[QUICK_BG_BOTTOM] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	// Mat[QUICK_REWARD_BUTTON] (concluir.png)
	wsprintf(temp_path, "%s%s", QUICK_PATH, "concluir.png");
	Mat[QUICK_REWARD_BUTTON] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	// Mat[QUICK_REWARD_BUTTON_] (concluir_.png)
	wsprintf(temp_path, "%s%s", QUICK_PATH, "concluir_.png");
	Mat[QUICK_REWARD_BUTTON_] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	// Mat[QUICK_CHECKBOX] (checkbox.png)
	wsprintf(temp_path, "%s%s", QUICK_PATH, "checkbox.png");
	Mat[QUICK_CHECKBOX] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	// Mat[QUICK_CHECKBOX_SUCCESS] (checkbox_Sucess.png)
	wsprintf(temp_path, "%s%s", QUICK_PATH, "checkbox_Sucess.png");
	Mat[QUICK_CHECKBOX_SUCCESS] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	// Mat[QUICK_LINE] (line.png)
	wsprintf(temp_path, "%s%s", QUICK_PATH, "line.png");
	Mat[QUICK_LINE] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	// <<< NOVO: Carregando imagens de Minimizar/Maximizar >>>
	wsprintf(temp_path, "%s%s", QUICK_PATH, "open.png");
	Mat[QUICK_TOGGLE_OPEN] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);

	wsprintf(temp_path, "%s%s", QUICK_PATH, "close.png");
	Mat[QUICK_TOGGLE_CLOSE] = CreateTextureMaterial(temp_path, 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	// <<< FIM DO CARREGAMENTO DO HUD RÁPIDO

	// ######################################################
	// ###              INÍCIO DA CORREÇÃO                ###
	// ######################################################

	// Carregamento do QUICK_INFO_BUTTON foi removido.

	// ######################################################
	// ###               FIM DA CORREÇÃO                  ###
	// ######################################################


	// ######################################################
	// ###              INÍCIO DA CORREÇÃO (Login)        ###
	// ######################################################
	//
	// Movemos a criação das Tabs e Spoilers de Open() para Init()
	// Assim, elas existem desde o login.

	// Cria as Tabs
	sTAB* pProgress = AddTab(PROGRESS_TAB, Mat[PROGRESS_TAB], Mat[PROGRESS_TAB_], 35, 100, 120, 30, false);
	sTAB* pList = AddTab(LIST_TAB, Mat[LIST_TAB], Mat[LIST_TAB_], 156, 100, 121, 30, false);

	// Cria os Spoilers da Tab "List" (pList)
	if (pList)
	{
		AddSpoiler(pList, SPOILER_Repeated, Mat[SPOILER_Repeated]);
		AddSpoiler(pList, SPOILER_DAILY, Mat[SPOILER_DAILY]);
		AddSpoiler(pList, SPOILER_QUESTS, Mat[SPOILER_QUESTS]);
	}

	// Cria os Spoilers da Tab "Progress" (pProgress)
	if (pProgress)
	{
		AddSpoiler(pProgress, SPOILER_PROGRESS, Mat[SPOILER_PROGRESS]);
		AddSpoiler(pProgress, SPOILER_FINALIZED, Mat[SPOILER_FINALIZED]);
	}
	// ######################################################
	// ###               FIM DA CORREÇÃO (Login)          ###
	// ######################################################


	// <<< FIM DA CORREÇÃO
	// Este código abaixo já estava no seu Init() e é importante.
	// Ele pede a lista de quests "Em Progresso" no login.
	// (A função AddSpoiler() acima também faz isso, mas não há problema em chamar duas vezes)
	smTRANS_COMMAND smTransCommand = {};
	smTransCommand.code = OpCode::OPCODE_SPOILER_INFO;
	smTransCommand.size = sizeof(smTRANS_COMMAND);
	smTransCommand.WParam = SPOILER_PROGRESS; // ID 10 (Em Progresso)

	if (smWsockServer)
		smWsockServer->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
	// <<< FIM DA CORREÇÃO
}

void cQUESTWINDOW::AddObject(int ID, int Mat, int Mat_, int x, int y, int w, int h, int Opacity)
{
	sOBJECT* object = new sOBJECT;

	if (object)
	{
		object->ID = ID;
		object->Mat = Mat;
		object->Mat_ = Mat_;
		object->x = x;
		object->y = y;
		object->w = w;
		object->h = h;
		object->Opacity = Opacity;

		vObjects.push_back(object);
	}
}

sTAB* cQUESTWINDOW::AddTab(int ID, int Mat, int Mat_, int x, int y, int w, int h, bool Selected)
{
	sTAB* tab = new sTAB;

	if (tab)
	{
		tab->ID = ID;
		tab->Mat[0] = Mat;
		tab->Mat[1] = Mat_;
		tab->x = x;
		tab->y = y;
		tab->w = w;
		tab->h = h;
		tab->Selected = Selected;

		vTabs.push_back(tab);
		return tab;
	}

	return nullptr;
}

void cQUESTWINDOW::AddSpoiler(sTAB* pTab, int ID, int Mat)
{
	if (!pTab)
		return;

	sSPOILER* spoiler = new sSPOILER;

	if (spoiler)
	{
		spoiler->ID = ID;
		spoiler->Mat = Mat;
		spoiler->State = false;
		spoiler->pQuestWindow = this;

		smTRANS_COMMAND smTransCommand = {};

		pTab->vSpoilers.push_back(spoiler);

		smTransCommand.code = OpCode::OPCODE_SPOILER_INFO;
		smTransCommand.size = sizeof(smTRANS_COMMAND);
		smTransCommand.WParam = ID;

		if (smWsockServer)
			smWsockServer->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
	}
}

void cQUESTWINDOW::SwitchSpoiler(sSPOILER* pSpoiler)
{
	if (!pCurrentTab)
		return;

	if (!pSpoiler || !pSpoiler->State)
	{
		for (auto Spoiler : pCurrentTab->vSpoilers)
		{
			if (Spoiler)
			{
				Spoiler->State = false;
				Spoiler->SetQuest(0);
			}
		}
	}

	if (!pSpoiler)
	{
		pSelectedSpoiler = 0;
		ScrollList = 0;
		return;
	}

	pSpoiler->State = !pSpoiler->State;

	if (pSpoiler->State)
		pSelectedSpoiler = pSpoiler;
	else
		pSelectedSpoiler = 0;

	ScrollList = 0;
}

sSPOILER* cQUESTWINDOW::GetSpoiler(int ID)
{
	for (auto& Tab : vTabs)
	{
		if (Tab)
		{
			for (auto pSpoiler : Tab->vSpoilers)
			{
				if (pSpoiler && pSpoiler->ID == ID)
					return pSpoiler;
			}
		}
	}
	return nullptr;
}

void cQUESTWINDOW::handlePacket(smTRANS_QUEST_INFO* pTransQuestInfo)
{
	sSPOILER* pSpoiler = GetSpoiler(pTransQuestInfo->SpoilerNum);

	if (!pSpoiler)
		return;

	// --- INÍCIO DA LIMPEZA E CORREÇÃO ---

	// 1. Limpa a lista de quests antigas do spoiler
	// (Isso é importante para quando o servidor envia uma lista atualizada)
	if (pSpoiler->ResetQuests || pTransQuestInfo->QuestCount < 0)
	{
		pSpoiler->SetQuest(0);

		for (auto quest : pSpoiler->vQuests)
			if (quest)
				delete quest;

		pSpoiler->vQuests.clear();
		pSpoiler->ResetQuests = false;

		if (pTransQuestInfo->QuestCount < 0)
			return;
	}

	// 2. Adiciona as novas quests que vieram no pacote
	for (int i = 0; i < pTransQuestInfo->QuestCount; i++)
	{
		// Adiciona a quest à lista (ainda sem os detalhes completos)
		pSpoiler->AddQuest(
			pTransQuestInfo->QuestInfo[i].QuestID,
			pTransQuestInfo->QuestInfo[i].QuestKind,
			pTransQuestInfo->QuestInfo[i].QuestName,
			pTransQuestInfo->QuestInfo[i].QuestActive
		);

		// 3. (A GRANDE CORREÇÃO)
		// Se esta quest foi adicionada ao spoiler "Em Progresso"...
		if (pSpoiler->ID == SPOILER_PROGRESS)
		{
			// Pega a quest que acabamos de adicionar (é a última da lista)
			sQUEST* pNewQuest = pSpoiler->vQuests.back();

			if (pNewQuest)
			{
				// ...nós imediatamente pedimos ao servidor os detalhes
				// completos dela (como se tivéssemos clicado nela).
				smTRANS_COMMAND QuestCommand = {};
				QuestCommand.code = OpCode::OPCODE_QUEST_INFO;
				QuestCommand.size = sizeof(smTRANS_COMMAND);
				QuestCommand.WParam = pNewQuest->ID;
				QuestCommand.LParam = pNewQuest->Kind;
				QuestCommand.SParam = pSpoiler->ID; // = SPOILER_PROGRESS

				if (smWsockServer)
					smWsockServer->Send((char*)&QuestCommand, QuestCommand.size, TRUE);
			}
		}
	}

	// 4. A lógica antiga do 'trackedQuestID' e 'CurrentQuickQuest' foi removida
	// pois ela era para o HUD de quest única e não é mais necessária.

	// --- FIM DA LIMPEZA E CORREÇÃO ---
}

// 
// ######################################################################################
// ###                                                                                ###
// ###    Função handlePacket(smTRANS_QUEST_FULL*) - SEM MUDANÇAS DESTA VEZ             ###
// ###                                                                                ###
// ######################################################################################
//
// Esta função é o coração do problema. Ela precisa atualizar o HUD (CurrentQuickQuest)
// mesmo que a lista da janela 'L' (vQuests) não esteja carregada.
//
void cQUESTWINDOW::handlePacket(smTRANS_QUEST_FULL* pTransQuestInfo)
{
	if (!pTransQuestInfo)
		return;

	// Esta é a única lógica que importa:
	sSPOILER* pSpoiler = GetSpoiler(pTransQuestInfo->QuestKind);
	if (!pSpoiler)
	{
		// Se o spoiler não foi encontrado, não há o que fazer.
		return;
	}

	// Encontra a quest correspondente na lista do spoiler
	sQUEST* pQuest = nullptr;
	for (auto quest : pSpoiler->vQuests)
	{
		if (quest && quest->ID == pTransQuestInfo->QuestID)
		{
			pQuest = quest;
			break;
		}
	}

	// Se encontramos a quest na lista, atualizamos ela
	if (pQuest)
	{
		// Copia os detalhes completos (contagem de monstros, etc.)
		// para dentro da nossa quest na lista.
		memcpy(
			&pQuest->QuestInfo,
			&pTransQuestInfo->QuestName,
			sizeof(sFULL_INFO)
		);

		// Atualiza o estado 'Complete'
		bool isComplete = true;

		// ######################################################
		// ###              INÍCIO DA CORREÇÃO                ###
		// ######################################################
		//
		// O erro estava aqui. 
		// Deveria ser 'pQuest->QuestInfo' e não 'pQuestInfo'.
		//
		for (int i = 0; i < pQuest->QuestInfo.MonsterCount; i++)
		{
			if (pQuest->QuestInfo.MonsterKilled[i] < pQuest->QuestInfo.MonsterCounts[i])
			{
				isComplete = false;
				break;
			}
		}
		// ######################################################
		// ###               FIM DA CORREÇÃO                  ###
		// ######################################################

		pQuest->Complete = isComplete;

		// Marca o HUD para ser redesenhado
		bQuickQuestDirty = true;
	}
	// else
	// {
	//   A quest não foi encontrada na lista.
	//   Isso pode acontecer se o pacote FULL chegar antes do pacote INFO.
	//   Mas com a nossa lógica, isso é raro.
	// }
}


void cQUESTWINDOW::SelectTab(int TabID)
{
	if (pCurrentTab && pCurrentTab->ID == TabID)
		return;

	SwitchSpoiler(0);

	for (auto tab : vTabs)
	{
		if (tab)
		{
			if (tab->ID != TabID)
				tab->Selected = false;
			else
			{
				tab->Selected = true;
				pCurrentTab = tab;
			}
		}
	}

	ScrollList = 0;
}



void cQUESTWINDOW::Open()
{
	OpenFlag = true;

	// 1. Adiciona os objetos da janela (botões Fechar, Aceitar, etc.)
	AddObject(CLOSE, Mat[CLOSE], Mat[CLOSE], 559, 13, 20, 19, 200);
	AddObject(ACCEPT_QUEST, Mat[ACCEPT_QUEST], Mat[ACCEPT_QUEST], 455, 367, 101, 43, 200);
	AddObject(CANCEL_QUEST, Mat[CANCEL_QUEST], Mat[CANCEL_QUEST], 455, 367, 101, 43, 200);
	AddObject(GET_REWARD, Mat[GET_REWARD], Mat[GET_REWARD], 455, 367, 101, 43, 200);

	// 2. CORREÇÃO: Re-solicita os dados de todos os spoilers
	// Os spoilers já foram criados em Init(), mas agora
	// pedimos ao servidor para atualizá-los com os dados mais recentes.

	smTRANS_COMMAND smTransCommand = {};
	smTransCommand.code = OpCode::OPCODE_SPOILER_INFO;
	smTransCommand.size = sizeof(smTRANS_COMMAND);

	// Itera por todas as tabs
	for (auto pTab : vTabs)
	{
		if (pTab)
		{
			// Itera por todos os spoilers dentro de cada tab
			for (auto pSpoiler : pTab->vSpoilers)
			{
				if (pSpoiler)
				{
					// Pede a atualização para este spoiler (ex: SPOILER_PROGRESS)
					smTransCommand.WParam = pSpoiler->ID;
					if (smWsockServer)
						smWsockServer->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
				}
			}
		}
	}

	// 3. Define a tab padrão e reseta a seleção
	SelectTab(LIST_TAB);
	pSelectedSpoiler = 0;
}


void cQUESTWINDOW::Close()
{
	OpenFlag = false;

	// Deleta apenas os 'vObjects' (botões da janela L, como "Fechar")
	for (auto object : vObjects)
		if (object)
			delete object;

	vObjects.clear();

	// ######################################################
	// ###              INÍCIO DA CORREÇÃO                ###
	// ######################################################
	//
	// NÃO DEVEMOS limpar as vTabs ou vSpoilers aqui.
	// Se fizermos isso, o HUD parará de funcionar
	// pois ele depende dos dados que estão nessas listas.

	/* <<<<< ISSO DEVE SER REMOVIDO OU COMENTADO
	for (auto tab : vTabs)
		if (tab)
		{
			for (auto spoiler : tab->vSpoilers)
			{
				if (spoiler)
				{
					for (auto quest : spoiler->vQuests)
						if (quest)
							delete quest;

					delete spoiler;
				}
			}

			delete tab;
		}

	vTabs.clear();
	*/

	// Apenas des-selecionamos a tab atual para garantir
	pCurrentTab = 0;
	// ######################################################
	// ###               FIM DA CORREÇÃO                  ###
	// ######################################################
}

int totalY = 0;


// Função auxiliar para desenhar retângulos coloridos (se dsDrawColorBoxFloat não existir)
void DrawBox(int x, int y, int width, int height, int r, int g, int b, int alpha)
{
	DWORD color = D3DCOLOR_RGBA(r, g, b, alpha);
	dsDrawColorBoxFloat(color, (float)x, (float)y, (float)width, (float)height);
}

// Array de nomes dos mapas (copiado da sua função DrawQuest)
char* szFields[] = {
	"Mata das Acácias",
"Floresta Bamboo",
"Jardim da Liberdade",
"Ricartem",
"Refúgio dos Anciões",
"Castelo dos Perdidos",
"Vila Ruinen",
"Terra Maldita",
"Terra Esquecida",
"Navisko",
"Oásis",
"Campo de Batalha dos Anciões",
"Terra Proibida",
"Calabouço Antigo 1º Andar",
"Calabouço Antigo 2º Andar",
"Calabouço Antigo 3º Andar",
"Sala do GM",
"Floresta dos Espíritos",
"Floresta das Ilusões",
"Vale Tranquilo",
"Estrada dos Ventos",
"Pillai",
"Templo Maldito 1º Andar",
"Templo Maldito 2º Andar",
"Caverna dos Cogumelos",
"Caverna das Abelhas",
"Santuario Sombrio",
"Estrada de Ferro do Caos",
"Coração de Perum",
"Eura",
"SoD",
"Vale Galubia",
"Sala de Quest",
"Castelo Antigo (BC)",
"Lago da Ganância",
"Santuario Congelado",
"Caverna do Kelvezu",
"Ilha Perdida",
"Templo Perdido",
"Mapa 2d",
"Torre sem Fim 1º Andar",
"Torre sem Fim 2º Andar",
"Templo Maldito 3º Andar",
"Torre sem Fim 3º Andar",
"Mina de Gelo 1º Andar",
"T.D.P Ardor",
"Laboratorio Secreto",
"Arma Secreto",
"Abismo do Mar 1º Andar",
"Abismo do Mar 2º Andar",
"Arena em Ruinas",
"Ilha Do Desespero",
"Coração de Fogo",
"Floresta Mistica 3º",
"Floresta Mistica 2º",
"Floresta Mistica 1º",
"Atlantis",
"Calabouço Abandonado 1º Andar",
"Calabouço Abandonado 2º Andar",
"Calabouço Abandonado 3º Andar",
"Templo Abandonado 1º Andar",
"Templo Abandonado 2º Andar",
"Nucleo",
"Ninho de Gelo",
};

void cQUESTWINDOW::DrawQuickQuest()
{
	// 1. Pega o spoiler de quests "Em Progresso" (ID 10)
	sSPOILER* pProgressSpoiler = GetSpoiler(SPOILER_PROGRESS);

	// 2. Se não houver spoiler ou não houver quests, não desenha nada.
	if (!pProgressSpoiler || pProgressSpoiler->vQuests.empty())
	{
		// Se o HUD estava ativo (mostrando uma quest que foi completada/cancelada),
		// e a lista agora está vazia, limpa a quest "rastreada".
		if (bIsQuickQuestActive)
		{
			bIsQuickQuestActive = false;
			ZeroMemory(&CurrentQuickQuest, sizeof(sQUEST));
		}
		return;
	}

	// se tava marcado como sujo, vamos desenhar agora
	bQuickQuestDirty = false;

	int DrawX = BaseCurX;
	int DrawY = BaseCurY; // A Posição Y inicial de *todo* o bloco
	int PanelWidth = 220;
	int LineHeight = 16;
	int Padding = 10;

	// 'currentY' vai rastrear a posição de desenho de cima para baixo,
	// começando no topo do bloco.
	int currentY = DrawY;
	char buff[128];

	// ===== LOOP PRINCIPAL DE DESENHO =====
	// Itera por todas as quests na lista "Em Progresso"
	for (sQUEST* pQuest : pProgressSpoiler->vQuests)
	{
		if (!pQuest) continue;

		sFULL_INFO* pQuestInfo = &pQuest->QuestInfo;

		// --- Cálculo de Altura Dinâmica (PARA ESTA QUEST) ---
		int objectivesCount = 0;
		if (!bIsQuickQuestMinimized)
		{
			// Conta quantos objetivos esta quest tem (limitado a 5 para exibição)
			for (int i = 0; i < pQuestInfo->MonsterCount && i < 5; i++)
				objectivesCount++;
		}

		int HeaderHeight = 30;
		int ObjectivesHeight = bIsQuickQuestMinimized ? 0 : (objectivesCount * LineHeight + 5);
		int ButtonHeight = bIsQuickQuestMinimized ? 0 : 35;
		int ThisQuestTotalHeight = HeaderHeight + ObjectivesHeight + ButtonHeight;

		// Salva o Y do topo desta quest específica
		int questTopY = currentY;

		// ===== 1. FUNDO (PARA ESTA QUEST) =====
		DrawBox(DrawX, questTopY, PanelWidth, ThisQuestTotalHeight, 0, 0, 0, 180);
		DrawBox(DrawX, questTopY, PanelWidth, 2, 200, 150, 50, 255);
		DrawBox(DrawX, questTopY + ThisQuestTotalHeight - 2, PanelWidth, 2, 200, 150, 50, 255);
		DrawBox(DrawX, questTopY, 2, ThisQuestTotalHeight, 200, 150, 50, 255);
		DrawBox(DrawX + PanelWidth - 2, questTopY, 2, ThisQuestTotalHeight, 200, 150, 50, 255);


		currentY += 7; // Padding interno

		// ===== 2. HEADER =====
		int ToggleMat = bIsQuickQuestMinimized ? QUICK_TOGGLE_CLOSE : QUICK_TOGGLE_OPEN;
		int ToggleX = DrawX + PanelWidth - Padding - 12;
		int ToggleY = currentY;

		// SÓ desenha o botão de toggle na *primeira* quest da lista
		if (pQuest == pProgressSpoiler->vQuests[0])
		{
			dsDrawTexImage(Mat[ToggleMat], ToggleX, ToggleY, 12, 12, 255);
		}

		// ######################################################
		// ###              INÍCIO DA CORREÇÃO                ###
		// ######################################################

		// Desenho do botão de Informação (ícone 'i') foi REMOVIDO.

		// ######################################################
		// ###               FIM DA CORREÇÃO                  ###
		// ######################################################


		SetFontTextColor(RGB(255, 215, 0));
		dsTextLineOut(DrawX + Padding, currentY, pQuest->szTitle, lstrlen(pQuest->szTitle));
		currentY += HeaderHeight - 5;

		// Se estiver minimizado, pulamos direto para a próxima quest
		if (bIsQuickQuestMinimized)
		{
			// Prepara o 'currentY' para o início da próxima quest
			currentY = questTopY + ThisQuestTotalHeight + 5; // +5 de margem entre quests
			continue; // Pula para o próximo item no loop 'for'
		}

		// Linha separadora
		DrawBox(DrawX + 5, currentY, PanelWidth - 10, 1, 150, 150, 150, 200);
		currentY += 5;

		// ===== 3. OBJETIVOS =====
		for (int i = 0; i < pQuestInfo->MonsterCount && i < 5; i++)
		{
			int lineY = currentY;
			bool isComplete = pQuestInfo->MonsterKilled[i] >= pQuestInfo->MonsterCounts[i];

			int checkMat = isComplete ? QUICK_CHECKBOX_SUCCESS : QUICK_CHECKBOX;
			dsDrawTexImage(Mat[checkMat], DrawX + Padding, lineY, 12, 12, 255);

			COLORREF color = isComplete ? RGB(100, 255, 100) : RGB(220, 220, 220);
			SetFontTextColor(color);

			// Lógica para mostrar nome do monstro ou nome do mapa
			if (pQuestInfo->MonsterMaps[i] < 0)
			{
				wsprintf(buff, "%s (%d/%d)", pQuestInfo->MonsterNames[i], pQuestInfo->MonsterKilled[i], pQuestInfo->MonsterCounts[i]);
			}
			else
			{
				if (pQuestInfo->MonsterMaps[i] >= 0 && pQuestInfo->MonsterMaps[i] < (sizeof(szFields) / sizeof(szFields[0])))
				{
					wsprintf(buff, "%s (%d/%d)", szFields[pQuestInfo->MonsterMaps[i]], pQuestInfo->MonsterKilled[i], pQuestInfo->MonsterCounts[i]);
				}
				else
				{
					wsprintf(buff, "??? (%d/%d)", pQuestInfo->MonsterKilled[i], pQuestInfo->MonsterCounts[i]);
				}
			}

			dsTextLineOut(DrawX + Padding + 16, lineY, buff, lstrlen(buff));
			currentY += LineHeight;
		}

		// ===== 4. BOTÕES =====
		// Recalcula a posição Y do botão baseada no topo da quest + altura do header + altura dos objetivos
		currentY = questTopY + HeaderHeight + ObjectivesHeight + 5;
		int ButtonH = 25;
		int ButtonY = currentY; // Y do botão *desta* quest

		if (pQuest->Complete)
		{
			// ESTADO "COMPLETO"
			// Botão "CONCLUIR" centralizado.

			int ButtonW = 100;
			int ButtonX = DrawX + (PanelWidth - ButtonW) / 2;
			bool isHover = isMousePos(ButtonX, ButtonY, ButtonW, ButtonH);

			// Botão CONCLUIR
			DWORD bgColor = isHover ? RGB(50, 200, 50) : RGB(40, 180, 40);
			DWORD borderColor = RGB(30, 150, 30);
			DrawBox(ButtonX, ButtonY, ButtonW, ButtonH, GetRValue(bgColor), GetGValue(bgColor), GetBValue(bgColor), 255);
			DrawBox(ButtonX, ButtonY, ButtonW, 2, GetRValue(borderColor), GetGValue(borderColor), GetBValue(borderColor), 255);
			DrawBox(ButtonX, ButtonY + ButtonH - 2, ButtonW, 2, GetRValue(borderColor), GetGValue(borderColor), GetBValue(borderColor), 255);
			DrawBox(ButtonX, ButtonY, 2, ButtonH, GetRValue(borderColor), GetGValue(borderColor), GetBValue(borderColor), 255);
			DrawBox(ButtonX + ButtonW - 2, ButtonY, 2, ButtonH, GetRValue(borderColor), GetGValue(borderColor), GetBValue(borderColor), 255);

			SetFontTextColor(RGB(255, 255, 255));
			wsprintf(buff, "CONCLUIR");
			// Fórmula de centralização
			dsTextLineOut(ButtonX + (ButtonW - (lstrlen(buff) * 6)) / 2, ButtonY + 6, buff, lstrlen(buff));
		}
		else
		{
			// ESTADO "EM PROGRESSO"
			// Botões: "Objetivo" e "Cancelar"

			int ButtonW = 80; // Botões menores
			int Spacing = 10; // Espaço entre eles
			int TotalButtonsWidth = (ButtonW * 2) + Spacing; // 80 + 10 + 80 = 170
			int SidePadding = (PanelWidth - TotalButtonsWidth) / 2; // (220 - 170) / 2 = 25

			// --- Botão 1: OBJETIVO (Esquerda) ---
			int ButtonObjetivoX = DrawX + SidePadding;
			bool isHoverObjetivo = isMousePos(ButtonObjetivoX, ButtonY, ButtonW, ButtonH);

			DWORD bgColorObj = isHoverObjetivo ? RGB(50, 100, 200) : RGB(40, 80, 180); // Cor Azul
			DWORD borderColorObj = RGB(30, 60, 150);
			DrawBox(ButtonObjetivoX, ButtonY, ButtonW, ButtonH, GetRValue(bgColorObj), GetGValue(bgColorObj), GetBValue(bgColorObj), 255);
			DrawBox(ButtonObjetivoX, ButtonY, ButtonW, 2, GetRValue(borderColorObj), GetGValue(borderColorObj), GetBValue(borderColorObj), 255);
			DrawBox(ButtonObjetivoX, ButtonY + ButtonH - 2, ButtonW, 2, GetRValue(borderColorObj), GetGValue(borderColorObj), GetBValue(borderColorObj), 255);
			DrawBox(ButtonObjetivoX, ButtonY, 2, ButtonH, GetRValue(borderColorObj), GetGValue(borderColorObj), GetBValue(borderColorObj), 255);
			DrawBox(ButtonObjetivoX + ButtonW - 2, ButtonY, 2, ButtonH, GetRValue(borderColorObj), GetGValue(borderColorObj), GetBValue(borderColorObj), 255);

			SetFontTextColor(RGB(255, 255, 255));
			wsprintf(buff, "OBJETIVO");
			// Fórmula de centralização
			dsTextLineOut(ButtonObjetivoX + (ButtonW - (lstrlen(buff) * 6)) / 2, ButtonY + 6, buff, lstrlen(buff));

			// --- Botão 2: CANCELAR (Direita) ---
			int ButtonCancelarX = ButtonObjetivoX + ButtonW + Spacing;
			bool isHoverCancelar = isMousePos(ButtonCancelarX, ButtonY, ButtonW, ButtonH);

			DWORD bgColorCan = isHoverCancelar ? RGB(200, 50, 50) : RGB(180, 40, 40); // Cor Vermelha
			DWORD borderColorCan = RGB(150, 30, 30);
			DrawBox(ButtonCancelarX, ButtonY, ButtonW, ButtonH, GetRValue(bgColorCan), GetGValue(bgColorCan), GetBValue(bgColorCan), 255);
			DrawBox(ButtonCancelarX, ButtonY, ButtonW, 2, GetRValue(borderColorCan), GetGValue(borderColorCan), GetBValue(borderColorCan), 255);
			DrawBox(ButtonCancelarX, ButtonY + ButtonH - 2, ButtonW, 2, GetRValue(borderColorCan), GetGValue(borderColorCan), GetBValue(borderColorCan), 255);
			DrawBox(ButtonCancelarX, ButtonY, 2, ButtonH, GetRValue(borderColorCan), GetGValue(borderColorCan), GetBValue(borderColorCan), 255);
			DrawBox(ButtonCancelarX + ButtonW - 2, ButtonY, 2, ButtonH, GetRValue(borderColorCan), GetGValue(borderColorCan), GetBValue(borderColorCan), 255);

			SetFontTextColor(RGB(255, 255, 255));
			wsprintf(buff, "CANCELAR");
			// Fórmula de centralização
			dsTextLineOut(ButtonCancelarX + (ButtonW - (lstrlen(buff) * 6)) / 2, ButtonY + 6, buff, lstrlen(buff));
		}

		// Prepara o 'currentY' para o início da próxima quest
		currentY = questTopY + ThisQuestTotalHeight + 5; // +5 de margem entre quests
	}
}



void cQUESTWINDOW::Draw()
{
	// >>> CORREÇÃO: Move ResizeQuickWindow para garantir que BaseCurX/Y estejam corretos
	ResizeQuickWindow();

	if (!OpenFlag)
	{
		DrawQuickQuest(); // Desenha o HUD Rápido se a janela principal estiver FECHADA
	}
	else
	{
		BaseX = (WinSizeX - 586) / 2;
		BaseY = (WinSizeY - 445) / 2;

		dsDrawTexImage(Mat[BG], BaseX, BaseY, 586, 445, 255);

		DrawQuickQuest(); // <<< DESENHA A HUD RÁPIDA MESMO SE A JANELA PRINCIPAL ESTIVER ABERTA

		if (vObjects.size())
		{
			for (auto object : vObjects)
			{
				if (object)
				{
					if (object->ID == ACCEPT_QUEST)
					{
						if (!pSelectedSpoiler || pSelectedSpoiler->ID == SPOILER_PROGRESS || pSelectedSpoiler->ID == SPOILER_FINALIZED || !pSelectedSpoiler->pSelectedQuest || !pSelectedSpoiler->pSelectedQuest->Active)
							continue;
					}
					else if (object->ID == CANCEL_QUEST)
					{
						if (!pSelectedSpoiler || pSelectedSpoiler->ID != SPOILER_PROGRESS || !pSelectedSpoiler->pSelectedQuest || pSelectedSpoiler->pSelectedQuest->Complete)
							continue;
					}
					else if (object->ID == GET_REWARD)
					{
						if (!pSelectedSpoiler || pSelectedSpoiler->ID != SPOILER_PROGRESS || !pSelectedSpoiler->pSelectedQuest || !pSelectedSpoiler->pSelectedQuest->Complete)
							continue;
					}

					if (isMousePos(BaseX + object->x, BaseY + object->y, object->w, object->h))
						dsDrawTexImage(object->Mat_ ? object->Mat_ : object->Mat, BaseX + object->x, BaseY + object->y, object->w, object->h, 255);
					else
						dsDrawTexImage(object->Mat, BaseX + object->x, BaseY + object->y, object->w, object->h, object->Opacity);
				}
			}
		}

		if (vTabs.size())
		{
			for (auto tab : vTabs)
			{
				if (tab)
				{
					if (tab->Selected)
						dsDrawTexImage(tab->Mat[1], BaseX + tab->x, BaseY + tab->y, tab->w, tab->h, 255);
					else
						dsDrawTexImage(tab->Mat[0], BaseX + tab->x, BaseY + tab->y, tab->w, tab->h, 255);
				}
			}

			if (pCurrentTab)
			{
				int iX = BaseX + 33;
				int iY = BaseY + 130 + ScrollList;
				int iTopLimit = BaseY + 120;
				int iBotLimit = BaseY + 423;

				for (auto pSpoiler : pCurrentTab->vSpoilers)
				{
					if (pSpoiler)
					{
						if (iY < iTopLimit && (iTopLimit - iY) < 21)
						{
							dsDrawTexImage(pSpoiler->Mat, iX, iTopLimit > iY ? iTopLimit : iY, 217, 22 - (iTopLimit > iY ? iTopLimit - iY : 0), 217, 22, 0, iTopLimit > iY ? iTopLimit - iY : 0, 217, 22, 255);
							iY += 4;

							if (iY > iTopLimit || (iTopLimit - iY) < 11)
								dsDrawTexImage(Mat[pSpoiler->State ? SPOILER_OPEN : SPOILER_CLOSE], iX + 13, (iTopLimit > iY ? iTopLimit : iY), 14, 12 - (iTopLimit > iY ? iTopLimit - iY : 0), 14, 12, 0, iTopLimit > iY ? iTopLimit - iY : 0, 14, 12, 255);
						}
						else if (iY >= iTopLimit && iY < iBotLimit - 21)
						{
							dsDrawTexImage(pSpoiler->Mat, iX, iY, 217, 22, 255);
							iY += 4;

							dsDrawTexImage(Mat[pSpoiler->State ? SPOILER_OPEN : SPOILER_CLOSE], iX + 13, iY, 14, 12, 255);
						}
						else if (iY > iTopLimit && iY > iBotLimit - 21 && iY < iBotLimit)
						{
							dsDrawTexImage(pSpoiler->Mat, iX, iY, 217, 22 - (iY - (iBotLimit - 21)), 217, 22, 0, 0, 217, 22 - (iY - (iBotLimit - 21)), 255);
							iY += 4;

							if (iY > iBotLimit - 11 && iY < iBotLimit)
								dsDrawTexImage(Mat[pSpoiler->State ? SPOILER_OPEN : SPOILER_CLOSE], iX + 14, iY, 14, 12 - (iY - (iBotLimit - 11)), 14, 12, 0, 0, 14, 12 - (iY - (iBotLimit - 11)), 255);
							else if (iY < iBotLimit)
								dsDrawTexImage(Mat[pSpoiler->State ? SPOILER_OPEN : SPOILER_CLOSE], iX + 13, iY, 14, 12, 255);
						}
						else
							iY += 4;

						iY += 19;

						if (pSpoiler->State && pSpoiler->vQuests.size())
						{
							for (auto pQuest : pSpoiler->vQuests)
							{
								if (pQuest)
								{
									if (isMousePos(iX + 10, iY, 205, 20) || pQuest->Selected)
										SetFontTextColor(RGB(255, 100, 45));
									else if (pQuest->Active)
										SetFontTextColor(RGB(240, 240, 240));
									else
										SetFontTextColor(RGB(150, 150, 150));

									if (iY > iTopLimit - 5 && iY < iBotLimit - 19)
										dsTextLineOut(iX + 10, iY + 1, pQuest->szTitle, lstrlen(pQuest->szTitle));

									iY += 20;
								}
							}

							pSpoiler->DrawQuest(BaseX, BaseY);
						}
					}
				}
				totalY = iY;
			}
		}
	}

	// ######################################################
	// ###              INÍCIO DA CORREÇÃO (Cancel)       ###
	// ######################################################
	//
	// Se a flag de confirmação estiver ativa, desenha nossa caixa por cima de tudo
	if (bShowCancelConfirmation)
	{
		// Desenha a caixa no centro da tela
		int boxW = 300;
		int boxH = 120;
		int boxX = (WinSizeX - boxW) / 2;
		int boxY = (WinSizeY - boxH) / 2;

		// Fundo escuro
		DrawBox(boxX, boxY, boxW, boxH, 20, 20, 20, 220);
		// Borda
		DrawBox(boxX, boxY, boxW, 2, 200, 150, 50, 255);
		DrawBox(boxX, boxY + boxH - 2, boxW, 2, 200, 150, 50, 255);
		DrawBox(boxX, boxY, 2, boxH, 200, 150, 50, 255);
		DrawBox(boxX + boxW - 2, boxY, 2, boxH, 200, 150, 50, 255);

		// Texto
		SetFontTextColor(RGB(255, 255, 255));
		char* msg = "Tem certeza que quer cancelar esta quest?";
		dsTextLineOut(boxX + (boxW - lstrlen(msg) * 6) / 2, boxY + 30, msg, lstrlen(msg));

		// Botão "SIM" (Cancelar)
		int btnW = 80;
		int btnH = 25;
		int btnY = boxY + 70;
		int btnSimX = boxX + (boxW / 2) - btnW - 10; // 10 de espaço

		bool hoverSim = isMousePos(btnSimX, btnY, btnW, btnH);
		DWORD colorSim = hoverSim ? RGB(200, 50, 50) : RGB(180, 40, 40);
		DrawBox(btnSimX, btnY, btnW, btnH, GetRValue(colorSim), GetGValue(colorSim), GetBValue(colorSim), 255);
		SetFontTextColor(RGB(255, 255, 255));
		dsTextLineOut(btnSimX + (btnW - lstrlen("SIM") * 6) / 2, btnY + 6, "SIM", lstrlen("SIM"));

		// Botão "NÃO" (Manter)
		int btnNaoX = boxX + (boxW / 2) + 10;
		bool hoverNao = isMousePos(btnNaoX, btnY, btnW, btnH);
		DWORD colorNao = hoverNao ? RGB(80, 80, 80) : RGB(50, 50, 50);
		DrawBox(btnNaoX, btnY, btnW, btnH, GetRValue(colorNao), GetGValue(colorNao), GetBValue(colorNao), 255);
		SetFontTextColor(RGB(255, 255, 255));
		dsTextLineOut(btnNaoX + (btnW - lstrlen("NAO") * 6) / 2, btnY + 6, "NAO", lstrlen("NAO"));
	}
	// ######################################################
	// ###               FIM DA CORREÇÃO (Cancel)         ###
	// ######################################################


	// ######################################################
	// ###       INÍCIO DA CORREÇÃO (Janela Info)         ###
	// ###    (Correção de Espaçamento e ZeroMemory)      ###
	// ######################################################

	// Se uma quest foi selecionada para Info, desenha a janela
	if (pQuestInfoToShow)
	{
		// Pega as infos da quest
		sFULL_INFO* pInfo = &pQuestInfoToShow->QuestInfo;

		// 1. --- Definições (Cores, Dimensões, Padding, Espaçamento) ---

		// Point 4: Hierarquia de Cor
		COLORREF clrTitle = RGB(255, 209, 102);     // #FFD166 (Dourado)
		COLORREF clrSubtitle = RGB(255, 112, 67);  // #FF7043 (Laranja Queimado)
		COLORREF clrText = RGB(221, 221, 221);     // #DDDDDD (Cinza Claro)
		COLORREF clrProgress = RGB(255, 241, 118); // #FFF176 (Amarelo)
		DWORD clrSeparator = D3DCOLOR_RGBA(136, 136, 136, 64); // #888888 @ 25% Opacity

		// Dimensões da caixa
		int boxW = 400;
		int boxH = 450;
		int boxX = (WinSizeX - boxW) / 2;
		int boxY = (WinSizeY - boxH) / 2;

		// Point 6 & 1: Padding (Margem Interna)
		int paddingX = 15;
		int lineX_Title = boxX + paddingX; // Posição X dos Subtítulos (sem recuo)

		// Point 2: Recuo
		int indentX = 15;
		int lineX_Content = lineX_Title + indentX; // Posição X do conteúdo (com recuo)

		// Point 1: Espaçamento vertical
		int lineY = boxY + 15; // Margem superior (10px) + 5px

		// Point 1 & 2: Espaçamento
		int spaceLine = 14;  // Altura de uma linha de texto (ajuste se a fonte for maior)
		int spaceTitleContent = 4; // Espaço PÓS-subtítulo (3-4px)
		int spaceSection = 8; // Espaço entre seções (6-8px)

		char buff[512];
		SIZE size;

		// --- Fundo e Borda ---
		DrawBox(boxX, boxY, boxW, boxH, 20, 20, 20, 230);
		DrawBox(boxX, boxY, boxW, 2, 200, 150, 50, 255);
		DrawBox(boxX, boxY + boxH - 2, boxW, 2, 200, 150, 50, 255);
		DrawBox(boxX, boxY, 2, boxH, 200, 150, 50, 255);
		DrawBox(boxX + boxW - 2, boxY, 2, boxH, 200, 150, 50, 255);

		// --- TÍTULO DA QUEST (Centralizado, como no mockup - Point 4) ---
		SetFontTextColor(clrTitle);
		GetTextExtentPoint(0, pInfo->QuestTitle, lstrlen(pInfo->QuestTitle), &size);
		dsTextLineOut(boxX + (boxW - size.cx) / 2, lineY, pInfo->QuestTitle, lstrlen(pInfo->QuestTitle));
		lineY += spaceLine + 4; // Avança a altura de uma linha + 4px

		// --- Separador 1 (Point 3) ---
		lineY += spaceSection; // Adiciona 8px de espaço
		dsDrawColorBoxFloat(clrSeparator, (float)lineX_Title, (float)lineY, (float)(boxW - (paddingX * 2)), 1.0f);
		lineY += 2; // Espaço para não grudar no separador
		lineY += spaceSection; // Adiciona mais 8px de espaço

		// --- Nível e Tipo (Alinhados à Esquerda) ---
		SetFontTextColor(clrText);
		if (pInfo->LevelMin > 0)
		{
			wsprintf(buff, "Nível: %d-%d", pInfo->LevelMin, pInfo->LevelMax);
			dsTextLineOut(lineX_Title, lineY, buff, lstrlen(buff));
			lineY += spaceLine; // Avança 1 linha
		}

		char* type = (pInfo->PartyFlag) ? "Party" : "Solo";
		wsprintf(buff, "Tipo: %s", type);
		dsTextLineOut(lineX_Title, lineY, buff, lstrlen(buff));
		lineY += spaceLine; // Avança 1 linha

		// --- 1. HISTÓRIA ---
		lineY += spaceSection; // Adiciona 8px de espaço
		SetFontTextColor(clrSubtitle);
		dsTextLineOut(lineX_Title, lineY, "História:", lstrlen("História:"));
		lineY += spaceLine + spaceTitleContent; // Avança 1 linha + 4px

		SetFontTextColor(clrText);
		int descLinesDrawn = 0;
		for (int i = 0; i < 5; i++)
		{
			if (pInfo->QuestDesc[0 + (i * 34)])
			{
				char* descLine = &pInfo->QuestDesc[0 + (i * 34)];
				int len = lstrlen(descLine);
				if (len > 34) len = 34;

				strncpy_s(buff, sizeof(buff), descLine, len);
				buff[len] = '\0';

				dsTextLineOut(lineX_Content, lineY, buff, len);
				lineY += spaceLine; // Avança 1 linha
				descLinesDrawn++;
			}
		}
		if (descLinesDrawn == 0)
		{
			dsTextLineOut(lineX_Content, lineY, "...", lstrlen("..."));
			lineY += spaceLine; // Avança 1 linha
		}

		// --- Separador 2 (Point 3) ---
		lineY += spaceSection; // Adiciona 8px
		dsDrawColorBoxFloat(clrSeparator, (float)lineX_Title, (float)lineY, (float)(boxW - (paddingX * 2)), 1.0f);
		lineY += 2;
		lineY += spaceSection; // Adiciona 8px

		// --- 2. OBJETIVOS ---
		SetFontTextColor(clrSubtitle);
		dsTextLineOut(lineX_Title, lineY, "Objetivos:", lstrlen("Objetivos:"));
		lineY += spaceLine + spaceTitleContent; // Avança 1 linha + 4px

		int objectivesDrawn = 0;
		for (int i = 0; i < pInfo->MonsterCount; i++)
		{
			bool isObjectiveComplete = pInfo->MonsterKilled[i] >= pInfo->MonsterCounts[i];
			SetFontTextColor(isObjectiveComplete ? clrText : clrProgress);

			wsprintf(buff, "%s (%d/%d)",
				pInfo->MonsterMaps[i] < 0 ? pInfo->MonsterNames[i] : szFields[pInfo->MonsterMaps[i]],
				pInfo->MonsterKilled[i],
				pInfo->MonsterCounts[i]);
			dsTextLineOut(lineX_Content, lineY, buff, lstrlen(buff));
			lineY += spaceLine; // Avança 1 linha
			objectivesDrawn++;
		}
		if (objectivesDrawn == 0)
		{
			SetFontTextColor(clrText);
			dsTextLineOut(lineX_Content, lineY, "Nenhum.", lstrlen("Nenhum."));
			lineY += spaceLine; // Avança 1 linha
		}

		// --- Separador 3 (Point 3) ---
		lineY += spaceSection; // Adiciona 8px
		dsDrawColorBoxFloat(clrSeparator, (float)lineX_Title, (float)lineY, (float)(boxW - (paddingX * 2)), 1.0f);
		lineY += 2;
		lineY += spaceSection; // Adiciona 8px

		// --- 3. RECOMPENSAS ---
		SetFontTextColor(clrSubtitle);
		dsTextLineOut(lineX_Title, lineY, "Recompensas:", lstrlen("Recompensas:"));
		lineY += spaceLine + spaceTitleContent; // Avança 1 linha + 4px

		SetFontTextColor(clrText);
		int rewardCount = 0;

		// (Removido Nível Requerido daqui, pois já está no topo com Nível/Tipo)

		if (pInfo->RewardCount)
		{
			for (int i = 0; i < pInfo->RewardCount; i++)
			{
				wsprintf(buff, "%dx %s", pInfo->RewardCounts[i], pInfo->RewardNames[i]);
				dsTextLineOut(lineX_Content, lineY, buff, lstrlen(buff));
				lineY += spaceLine; // Avança 1 linha
				rewardCount++;
			}
		}
		if (pInfo->RewardGold)
		{
			// CORREÇÃO: Usando ZeroMemory no lugar de std::memset
			ZeroMemory(buff, sizeof(buff));
			NumLineComa(pInfo->RewardGold, buff);
			wsprintf(buff, "%s Gold", buff);
			dsTextLineOut(lineX_Content, lineY, buff, lstrlen(buff));
			lineY += spaceLine; // Avança 1 linha
			rewardCount++;
		}
		if (pInfo->RewardExp)
		{
			// CORREÇÃO: Usando ZeroMemory no lugar de std::memset
			ZeroMemory(buff, sizeof(buff));
			NumLineComa64(pInfo->RewardExp, buff);
			wsprintf(buff, "%s Exp", buff);
			dsTextLineOut(lineX_Content, lineY, buff, lstrlen(buff));
			lineY += spaceLine; // Avança 1 linha
			rewardCount++;
		}
		if (pInfo->RewardClanExp)
		{
			// CORREÇÃO: Usando ZeroMemory no lugar de std::memset
			ZeroMemory(buff, sizeof(buff));
			NumLineComa64(pInfo->RewardClanExp, buff);
			wsprintf(buff, "%s ClanExp", buff);
			dsTextLineOut(lineX_Content, lineY, buff, lstrlen(buff));
			lineY += spaceLine; // Avança 1 linha
			rewardCount++;
		}
		if (pInfo->RewardCoin)
		{
			// CORREÇÃO: Usando ZeroMemory no lugar de std::memset
			ZeroMemory(buff, sizeof(buff));
			NumLineComa(pInfo->RewardCoin, buff);
			wsprintf(buff, "%s Coin", buff);
			dsTextLineOut(lineX_Content, lineY, buff, lstrlen(buff));
			lineY += spaceLine; // Avança 1 linha
			rewardCount++;
		}
		if (pInfo->RewardTCoin)
		{
			// CORREÇÃO: Usando ZeroMemory no lugar de std::memset
			ZeroMemory(buff, sizeof(buff));
			NumLineComa(pInfo->RewardTCoin, buff);
			wsprintf(buff, "%s TCoin", buff);
			dsTextLineOut(lineX_Content, lineY, buff, lstrlen(buff));
			lineY += spaceLine; // Avança 1 linha
			rewardCount++;
		}

		if (rewardCount == 0)
		{
			wsprintf(buff, "Nenhuma recompensa.");
			dsTextLineOut(lineX_Content, lineY, buff, lstrlen(buff));
			lineY += spaceLine; // Avança 1 linha
		}
	}
	// ######################################################
	// ###        FIM DA CORREÇÃO (Janela Info)           ###
	// ######################################################
}

void cQUESTWINDOW::MouseWheel(short zDelta)
{
	if (!OpenFlag)
		return;

	// Define o retângulo da área de objetivos (os mesmos valores do DrawQuest)
	int objectivesAreaX = BaseX + 320;
	int objectivesAreaY = BaseY + 240;
	int objectivesAreaW = 240; // Largura da área direita
	int objectivesAreaH = 80;  // Altura da área visível

	// Verifica se o mouse está sobre a área de objetivos E se existe uma quest selecionada
	if (pSelectedSpoiler && pSelectedSpoiler->pSelectedQuest && isMousePos(objectivesAreaX, objectivesAreaY, objectivesAreaW, objectivesAreaH))
	{
		sQUEST* pQuest = pSelectedSpoiler->pSelectedQuest;
		int lineHeight = 14;
		int totalObjectivesHeight = pQuest->QuestInfo.MonsterCount * lineHeight;
		int visibleHeight = objectivesAreaH;

		if (zDelta >= 0) // Roda do mouse para cima
		{
			pQuest->ObjectivesScrollY += 10;
			// Não deixa o scroll subir mais que o início (posição 0)
			if (pQuest->ObjectivesScrollY > 0)
				pQuest->ObjectivesScrollY = 0;
		}
		else // Roda do mouse para baixo
		{
			// Só permite rolar para baixo se a lista for maior que a área visível
			if (totalObjectivesHeight > visibleHeight)
			{
				pQuest->ObjectivesScrollY -= 10;
				// Limite para não rolar para baixo infinitamente
				int scrollLimit = -(totalObjectivesHeight - visibleHeight);
				if (pQuest->ObjectivesScrollY < scrollLimit)
					pQuest->ObjectivesScrollY = scrollLimit;
			}
		}
	}
	else // Se o mouse não estiver na área de objetivos, faz o scroll da lista principal de quests
	{
		if (zDelta >= 0)
		{
			if (ScrollList < 0)
				ScrollList += 5;
		}
		else
		{
			int iBotLimit = BaseY + 410;
			if (totalY > iBotLimit)
				ScrollList -= 5;
		}
	}
}




void cQUESTWINDOW::KeyDown()
{
	if (sinGetKeyClick('L'))
	{
		if (OpenFlag)
			Close();
		else
			Open();
	}
}

void cQUESTWINDOW::LButtonDownQuickQuest()
{
	// 1. Pega o spoiler de quests "Em Progresso" (ID 10)
	sSPOILER* pProgressSpoiler = GetSpoiler(SPOILER_PROGRESS);

	// 2. Se não houver spoiler ou não houver quests, não faz nada
	if (!pProgressSpoiler || pProgressSpoiler->vQuests.empty())
		return;

	int DrawX = BaseCurX;
	int DrawY = BaseCurY;
	int PanelWidth = 220;
	int LineHeight = 16;
	int Padding = 10;

	// 1. Verifica clique no botão Minimizar (Sempre no topo)
	int ToggleX_ = DrawX + PanelWidth - Padding - 12;
	int ToggleY_ = DrawY + 7; // Posição Y do toggle é sempre fixa no topo
	if (isMousePos(ToggleX_, ToggleY_, 12, 12))
	{
		bIsQuickQuestMinimized = !bIsQuickQuestMinimized;
		return; // O clique foi tratado
	}

	// Se estiver minimizado, não verifica os botões de baixo
	if (bIsQuickQuestMinimized)
		return;

	// 2. Verifica clique nos botões Concluir/Cancelar/Objetivo (Loop)
	// 'currentY' vai rastrear o topo de cada bloco de quest
	int currentY = DrawY;

	for (sQUEST* pQuest : pProgressSpoiler->vQuests)
	{
		if (!pQuest) continue;

		int questTopY = currentY; // Pega o Y do topo desta quest

		sFULL_INFO* pQuestInfo = &pQuest->QuestInfo;

		// --- Cálculo de Altura (copiado do Draw) ---
		int objectivesCount = 0;
		for (int i = 0; i < pQuestInfo->MonsterCount && i < 5; i++) objectivesCount++;

		int HeaderHeight = 30;
		int ObjectivesHeight = objectivesCount * LineHeight + 5;
		int ButtonHeight = 35;
		int ThisQuestTotalHeight = HeaderHeight + ObjectivesHeight + ButtonHeight;


		// ######################################################
		// ###              INÍCIO DA CORREÇÃO                ###
		// ######################################################

		// Verificação de clique no Botão de Informação (ícone 'i') foi REMOVIDA.

		// ######################################################
		// ###               FIM DA CORREÇÃO                  ###
		// ######################################################


		// --- Cálculo da Posição dos Botões (Cancelar/Concluir/Objetivo) ---
		int ButtonH = 25;
		int ButtonY = questTopY + HeaderHeight + ObjectivesHeight + 5;


		if (pQuest->Complete)
		{
			// ESTADO "COMPLETO": Checa o botão "CONCLUIR" central
			int ButtonW = 100;
			int ButtonX = DrawX + (PanelWidth - ButtonW) / 2;

			if (isMousePos(ButtonX, ButtonY, ButtonW, ButtonH))
			{
				// CLICOU EM "CONCLUIR"
				smTRANS_COMMAND smTransCommand = {};
				smTransCommand.size = sizeof(smTRANS_COMMAND);
				smTransCommand.WParam = pQuest->ID;
				smTransCommand.LParam = pQuest->Kind;
				smTransCommand.SParam = pQuest->QuestInfo.QuestType;
				smTransCommand.code = OpCode::OPCODE_GET_REWARD;

				if (smWsockServer)
				{
					smWsockServer->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
					if (bIsQuickQuestActive && pQuest->ID == CurrentQuickQuest.ID)
					{
						bIsQuickQuestActive = false;
						ZeroMemory(&CurrentQuickQuest, sizeof(sQUEST));
					}
				}
				return; // Clique tratado
			}
		}
		else
		{
			// ESTADO "EM PROGRESSO": Checa os botões "OBJETIVO" e "CANCELAR"
			int ButtonW = 80;
			int Spacing = 10;
			int SidePadding = (PanelWidth - (ButtonW * 2) - Spacing) / 2; // 25

			int ButtonObjetivoX = DrawX + SidePadding;
			int ButtonCancelarX = ButtonObjetivoX + ButtonW + Spacing;

			// Checa clique no Botão 1: OBJETIVO
			if (isMousePos(ButtonObjetivoX, ButtonY, ButtonW, ButtonH))
			{
				// CLICOU EM "OBJETIVO"
				// Abre a janela de informação
				pQuestInfoToShow = pQuest;
				return; // Clique tratado
			}

			// Checa clique no Botão 2: CANCELAR
			if (isMousePos(ButtonCancelarX, ButtonY, ButtonW, ButtonH))
			{
				// CLICOU EM "CANCELAR"
				// Abre a confirmação
				memcpy(&CurrentQuickQuest, pQuest, sizeof(sQUEST));
				bIsQuickQuestActive = true;
				bShowCancelConfirmation = true;
				return; // Clique tratado
			}
		}

		// Prepara o Y para a próxima quest do loop
		currentY = questTopY + ThisQuestTotalHeight + 5; // +5 de margem
	}
}

void cQUESTWINDOW::UpdateQuestProgressLocal(smCHAR* Monster)
{
	// 1. Pega o spoiler "Em Progresso"
	sSPOILER* pProgressSpoiler = GetSpoiler(SPOILER_PROGRESS);

	// 2. Se o spoiler não existir ou não tiver quests, não faz nada
	if (!pProgressSpoiler || pProgressSpoiler->vQuests.empty())
		return;

	// Verifica se o monstro é válido
	if (!Monster || Monster == nullptr)
		return;

	// Pega o nome do monstro morto e o mapa atual
	char monsterName[32] = { 0 };
	sprintf_s(monsterName, sizeof(monsterName), Monster->smCharInfo.szName);
	int currentMapCode = StageField[lpCurPlayer->OnStageField]->FieldCode;

	// Flag para saber se atualizou ALGO
	bool bAnyUpdateOccurred = false;

	// 3. LOOP PRINCIPAL - Itera por TODAS as quests ativas
	for (sQUEST* pQuest : pProgressSpoiler->vQuests)
	{
		if (!pQuest || pQuest->Complete) // Pula quests nulas ou já completas
			continue;

		sFULL_INFO* pQuestInfo = &pQuest->QuestInfo;
		bool bThisQuestWasUpdated = false;

		// 4. LOOP SECUNDÁRIO - Itera por TODOS os objetivos desta quest
		for (int i = 0; i < pQuestInfo->MonsterCount && i < 8; i++)
		{
			// Pula objetivos já completos
			if (pQuestInfo->MonsterKilled[i] >= pQuestInfo->MonsterCounts[i])
				continue;

			// Verifica se este mob é um dos objetivos
			if (lstrcmpi(pQuestInfo->MonsterNames[i], monsterName) == 0)
			{
				int requiredMap = pQuestInfo->MonsterMaps[i];
				bool canUpdate = false;

				if (requiredMap < 0) // Qualquer mapa serve (map == -1)
				{
					canUpdate = true;
				}
				else // Precisa estar no mapa específico
				{
					if (currentMapCode == requiredMap)
						canUpdate = true;
				}

				if (canUpdate)
				{
					// >>> ATUALIZAÇÃO INSTANTÂNEA! <<<
					pQuestInfo->MonsterKilled[i]++;
					bThisQuestWasUpdated = true; // Marca que ESTA quest mudou
					bAnyUpdateOccurred = true; // Marca que o HUD precisa redesenhar

					// Mostra mensagem no chat (Opcional)
					// char msg[256];
					// wsprintf(msg, "> %s: %d/%d Restantes",
					// 	monsterName,
					// 	pQuestInfo->MonsterKilled[i],
					// 	pQuestInfo->MonsterCounts[i]);
					// AddChatBuff(msg); 

					// 5. IMPORTANTE: Sai do loop de OBJETIVOS
					// (Não queremos contar o mesmo monstro 2x para a mesma quest
					// se ele aparecer 2x nos objetivos)
					break;
				}
			}
		} // Fim do loop de OBJETIVOS

		// 6. Se esta quest foi atualizada, recalcula se ela está completa
		if (bThisQuestWasUpdated)
		{
			bool isComplete = true;
			for (int i = 0; i < pQuestInfo->MonsterCount; i++)
			{
				if (pQuestInfo->MonsterKilled[i] < pQuestInfo->MonsterCounts[i])
				{
					isComplete = false;
					break;
				}
			}
			pQuest->Complete = isComplete;
		}
	} // Fim do loop de QUESTS

	// 7. Se QUALQUER quest foi atualizada, marca o HUD para redesenhar
	if (bAnyUpdateOccurred)
	{
		bQuickQuestDirty = true;
	}
}

void cQUESTWINDOW::UpdateFromServerQuickCount(const char* mobName, int killed, int need)
{
	// 1. Pega o spoiler "Em Progresso"
	sSPOILER* pProgressSpoiler = GetSpoiler(SPOILER_PROGRESS);

	// 2. Se o spoiler não existir ou não tiver quests, não faz nada
	if (!pProgressSpoiler || pProgressSpoiler->vQuests.empty())
		return;

	if (!mobName || mobName[0] == '\0')
		return;

	bool bAnyUpdateOccurred = false;

	// 3. LOOP PRINCIPAL - Itera por TODAS as quests ativas
	for (sQUEST* pQuest : pProgressSpoiler->vQuests)
	{
		if (!pQuest) // Pula quests nulas
			continue;

		sFULL_INFO* pQuestInfo = &pQuest->QuestInfo;
		bool bThisQuestWasUpdated = false;

		// 4. LOOP SECUNDÁRIO - Itera por TODOS os objetivos desta quest
		for (int i = 0; i < pQuestInfo->MonsterCount && i < 8; i++)
		{
			// Verifica se este mob é um dos objetivos
			if (_stricmp(pQuestInfo->MonsterNames[i], mobName) == 0)
			{
				// Atualiza os dados vindos do servidor
				pQuestInfo->MonsterKilled[i] = killed;
				if (need > 0)
					pQuestInfo->MonsterCounts[i] = need;

				bThisQuestWasUpdated = true; // Marca que ESTA quest mudou
				bAnyUpdateOccurred = true; // Marca que o HUD precisa redesenhar

				// Sai do loop de OBJETIVOS
				break;
			}
		} // Fim do loop de OBJETIVOS

		// 6. Se esta quest foi atualizada, recalcula se ela está completa
		if (bThisQuestWasUpdated)
		{
			// ######################################################
			// ###              INÍCIO DA CORREÇÃO                ###
			// ######################################################

			// 1. Declara a variável que eu tinha esquecido
			bool isComplete = true;

			for (int j = 0; j < pQuestInfo->MonsterCount && j < 8; j++)
			{
				if (pQuestInfo->MonsterKilled[j] < pQuestInfo->MonsterCounts[j])
				{
					// 2. Usa a variável correta (isComplete)
					isComplete = false;
					break;
				}
			}
			// 3. Atribui o resultado usando a variável correta
			pQuest->Complete = isComplete;

			// ######################################################
			// ###               FIM DA CORREÇÃO                  ###
			// ######################################################
		}
	} // Fim do loop de QUESTS

	// 7. Se QUALQUER quest foi atualizada, marca o HUD para redesenhar
	if (bAnyUpdateOccurred)
	{
		bQuickQuestDirty = true;
	}
}



void cQUESTWINDOW::LButtonDown()
{
	// ######################################################
	// ###       INÍCIO DA CORREÇÃO (Janela Info)         ###
	// ######################################################

	// Se a janela de Informação está aberta, ela tem prioridade total
	if (pQuestInfoToShow)
	{
		// Calcula a área da caixa (deve ser igual à do Draw())
		int boxW = 400;
		int boxH = 400;
		int boxX = (WinSizeX - boxW) / 2;
		int boxY = (WinSizeY - boxH) / 2;

		// Se clicou DENTRO da caixa...
		if (isMousePos(boxX, boxY, boxW, boxH))
		{
			// ...consome o clique e não faz nada.
			// (Isto impede o personagem de andar)
			return;
		}

		// Se clicou FORA da caixa...
		pQuestInfoToShow = nullptr; // Fecha a janela
		return; // ...e consome o clique.
	}

	// ######################################################
	// ###        FIM DA CORREÇÃO (Janela Info)           ###
	// ######################################################


	// ######################################################
	// ###              INÍCIO DA CORREÇÃO (Cancel)       ###
	// ######################################################
	//
	// Se a caixa de confirmação está aberta, ela tem prioridade total de clique
	if (bShowCancelConfirmation)
	{
		int boxW = 300;
		int boxH = 120;
		int boxX = (WinSizeX - boxW) / 2;
		int boxY = (WinSizeY - boxH) / 2;
		int btnW = 80;
		int btnH = 25;
		int btnY = boxY + 70;
		int btnSimX = boxX + (boxW / 2) - btnW - 10;
		int btnNaoX = boxX + (boxW / 2) + 10;

		// Clicou em "SIM" (Cancelar)
		if (isMousePos(btnSimX, btnY, btnW, btnH))
		{
			// Monta o pacote e envia (lógica do "Cancelar" instantâneo)
			// A 'CurrentQuickQuest' foi setada pela LButtonDownQuickQuest
			smTRANS_COMMAND smTransCommand = {};
			smTransCommand.size = sizeof(smTRANS_COMMAND);
			smTransCommand.WParam = CurrentQuickQuest.ID;
			smTransCommand.LParam = CurrentQuickQuest.Kind;
			smTransCommand.SParam = CurrentQuickQuest.QuestInfo.QuestType;
			smTransCommand.code = OpCode::OPCODE_CANCEL_QUEST;

			if (smWsockServer)
			{
				smWsockServer->Send((char*)&smTransCommand, smTransCommand.size, TRUE);
			}

			bIsQuickQuestActive = false; // Fecha HUD
			ZeroMemory(&CurrentQuickQuest, sizeof(sQUEST));
			bShowCancelConfirmation = false; // Fecha caixa
			return; // Importante: consome o clique
		}

		// Clicou em "NÃO" (Manter)
		if (isMousePos(btnNaoX, btnY, btnW, btnH))
		{
			bShowCancelConfirmation = false; // Apenas fecha a caixa
			return; // Importante: consome o clique
		}

		// Clicou DENTRO da caixa (mas não nos botões)
		if (isMousePos(boxX, boxY, boxW, boxH))
		{
			return; // Consome o clique, não faz nada
		}

		// Clicou FORA da caixa
		bShowCancelConfirmation = false;
		return; // Consome o clique (para não andar) e fecha a caixa
	}
	// ######################################################
	// ###               FIM DA CORREÇÃO (Cancel)         ###
	// ######################################################


	// >>> CORREÇÃO SIMPLIFICADA: 
	// 1. Se a janela principal está FECHADA, deixa LButtonDownQuickQuest() tratar tudo
	// 2. Se a janela principal está ABERTA, verifica área do Quick Quest primeiro

	if (!OpenFlag)
	{
		// Janela FECHADA: Quick Quest trata todos os cliques
		LButtonDownQuickQuest();
		return;
	}

	// >>> Janela ABERTA: Verifica se clicou no Quick Quest primeiro
	// (Esta parte precisa recalcular a altura total do HUD)

	sSPOILER* pProgressSpoiler = GetSpoiler(SPOILER_PROGRESS);

	if (pProgressSpoiler && !pProgressSpoiler->vQuests.empty())
	{
		int DrawX = BaseCurX;
		int DrawY = BaseCurY;
		int PanelWidth = 220;

		// --- Cálculo de Altura TOTAL (copiado do Draw/Click) ---
		// Precisamos saber a altura total do bloco do HUD para
		// não deixar o clique "atravessar" ele.
		int TotalPanelHeight = 0;
		int LineHeight = 16;
		int HeaderHeight = 30;
		int ButtonHeight = 35;

		for (sQUEST* pQuest : pProgressSpoiler->vQuests)
		{
			if (!pQuest) continue;

			int ThisQuestTotalHeight = HeaderHeight;

			if (!bIsQuickQuestMinimized)
			{
				sFULL_INFO* pQuestInfo = &pQuest->QuestInfo;
				int objectivesCount = 0;
				for (int i = 0; i < pQuestInfo->MonsterCount && i < 5; i++) objectivesCount++;
				int ObjectivesHeight = (objectivesCount * LineHeight + 5);
				ThisQuestTotalHeight += ObjectivesHeight + ButtonHeight;
			}
			TotalPanelHeight += ThisQuestTotalHeight + 5; // +5 de margem
		}
		// --- Fim do Cálculo de Altura ---

		// Se clicou dentro da área *total* do Quick Quest
		if (isMousePos(DrawX, DrawY, PanelWidth, TotalPanelHeight))
		{
			LButtonDownQuickQuest(); // Deixa ele tratar o clique
			return; // Não processa a janela principal
		}
	}
	// <<< FIM DA CORREÇÃO

	// O resto da função continua para tratar cliques na janela 'L'
	for (auto object : vObjects)
	{
		if (object)
		{
			if (object->ID == ACCEPT_QUEST)
			{
				if (!pSelectedSpoiler || pSelectedSpoiler->ID == SPOILER_PROGRESS || pSelectedSpoiler->ID == SPOILER_FINALIZED || !pSelectedSpoiler->pSelectedQuest || !pSelectedSpoiler->pSelectedQuest->Active)
					continue;
			}
			else if (object->ID == CANCEL_QUEST)
			{
				if (!pSelectedSpoiler || pSelectedSpoiler->ID != SPOILER_PROGRESS || !pSelectedSpoiler->pSelectedQuest || pSelectedSpoiler->pSelectedQuest->Complete)
					continue;
			}
			else if (object->ID == GET_REWARD)
			{
				if (!pSelectedSpoiler || pSelectedSpoiler->ID != SPOILER_PROGRESS || !pSelectedSpoiler->pSelectedQuest || !pSelectedSpoiler->pSelectedQuest->Complete)
					continue;
			}

			if (isMousePos(BaseX + object->x, BaseY + object->y, object->w, object->h))
			{
				switch (object->ID)
				{
				case CLOSE:
					Close();
					break;
				case ACCEPT_QUEST:
					pSelectedSpoiler->StartQuest(true);
					break;
				case CANCEL_QUEST:
					pSelectedSpoiler->CancelQuest(true);
					break;
				case GET_REWARD:
					pSelectedSpoiler->GetReward();
					break;
				}
				break;
			}
		}
	}

	for (auto tab : vTabs)
	{
		if (tab)
		{
			if (isMousePos(BaseX + tab->x, BaseY + tab->y, tab->w, tab->h))
			{
				switch (tab->ID)
				{
				case PROGRESS_TAB:
				case LIST_TAB:
					SelectTab(tab->ID);
					break;
				}
				break;
			}
		}
	}

	if (pCurrentTab)
	{
		int iX = BaseX + 33;
		int iY = BaseY + 130 + ScrollList;

		for (auto pSpoiler : pCurrentTab->vSpoilers)
		{
			if (pSpoiler)
			{
				if (isMousePos(iX, iY, 215, 20))
				{
					SwitchSpoiler(pSpoiler);
					break;
				}
				iY += 24;

				if (pSpoiler->State)
				{
					for (auto& quest : pSpoiler->vQuests)
					{
						if (quest)
						{
							if (!quest->Selected && isMousePos(iX + 10, iY, 205, 20))
							{
								pSpoiler->SetQuest(quest);
							}
						}
						iY += 20;
					}
				}

				int iBotLimit = BaseY + 410;

				if (iY > iBotLimit)
					break;
			}
		}
	}
}


//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------//

extern int AddChatBuff(char* szMsg);

void sSPOILER::AddQuest(int ID, int Kind, char* szTitle, bool Active)
{
	sQUEST* quest = new sQUEST;

	if (quest)
	{
		ZeroMemory(quest, sizeof(sQUEST));

		quest->ID = ID;
		quest->Kind = Kind;
		lstrcpy(quest->szTitle, szTitle);
		quest->Selected = false;
		quest->Active = Active;


		vQuests.push_back(quest);
	}
}

bool sSPOILER::SetQuest(sQUEST* pQuest)
{
	for (auto& quest : vQuests)
	{
		if (quest && quest->Selected)
			quest->Selected = false;
	}

	pSelectedQuest = pQuest;

	if (!pQuest)
		return false;

	// Resetar a posição do scroll dos objetivos para a nova quest selecionada
	pQuest->ObjectivesScrollY = 0;

	pQuest->Selected = true;

	smTRANS_COMMAND QuestCommand = {};

	QuestCommand.code = OpCode::OPCODE_QUEST_INFO;
	QuestCommand.size = sizeof(smTRANS_COMMAND);
	QuestCommand.WParam = pQuest->ID;
	QuestCommand.LParam = pQuest->Kind;
	QuestCommand.SParam = ID;


	if (smWsockServer)
		smWsockServer->Send((char*)&QuestCommand, QuestCommand.size, TRUE);

	return true;
}

void sSPOILER::StartQuest(bool ok)
{
	if (!pSelectedQuest)
		return;

	if (!ok)
	{
		cMessageBox.ShowMessage3(MESSAGE_QUEST_START, "");
		return;
	}

	smTRANS_COMMAND smTransCommand = {};

	smTransCommand.code = OpCode::OPCODE_START_QUEST;
	smTransCommand.size = sizeof(smTRANS_COMMAND);
	smTransCommand.WParam = pSelectedQuest->ID;
	smTransCommand.LParam = ID;
	smTransCommand.SParam = pSelectedQuest->QuestInfo.QuestType;
	smTransCommand.EParam = pSelectedQuest->QuestInfo.PartyFlag;

	if (smWsockServer)
		smWsockServer->Send((char*)&smTransCommand, smTransCommand.size, TRUE);

	// >>> CORREÇÃO: Copia os dados da quest para o objeto local do HUD
	memcpy(&pQuestWindow->CurrentQuickQuest, pSelectedQuest, sizeof(sQUEST));
	pQuestWindow->bIsQuickQuestActive = true;
	pQuestWindow->bIsQuickQuestMinimized = false; // Garante que a janela abra
	// <<< FIM DA CORREÇÃO

	ResetQuests = true;
	pQuestWindow->GetSpoiler(10)->ResetQuests = true;
}

void sSPOILER::CancelQuest(bool ok)
{
	if (!ok)
	{
		cMessageBox.ShowMessage3(MESSAGE_QUEST_CANCEL, "");
		return;
	}

	smTRANS_COMMAND smTransCommand = {};

	smTransCommand.code = OpCode::OPCODE_CANCEL_QUEST;
	smTransCommand.size = sizeof(smTRANS_COMMAND);
	smTransCommand.WParam = pSelectedQuest->ID;
	smTransCommand.LParam = pSelectedQuest->Kind;
	smTransCommand.SParam = pSelectedQuest->QuestInfo.QuestType;

	if (smWsockServer)
		smWsockServer->Send((char*)&smTransCommand, smTransCommand.size, TRUE);

	// >>> CORREÇÃO: Limpa o HUD se a quest cancelada for a quest rastreada
	if (pQuestWindow->bIsQuickQuestActive && pSelectedQuest->ID == pQuestWindow->CurrentQuickQuest.ID)
	{
		pQuestWindow->bIsQuickQuestActive = false;
		ZeroMemory(&pQuestWindow->CurrentQuickQuest, sizeof(sQUEST));
	}
	// <<< FIM DA CORREÇÃO

	ResetQuests = true;
	pQuestWindow->GetSpoiler(pSelectedQuest->Kind)->ResetQuests = true;
}

void sSPOILER::GetReward()
{
	smTRANS_COMMAND smTransCommand = {};

	smTransCommand.code = OpCode::OPCODE_GET_REWARD;
	smTransCommand.size = sizeof(smTRANS_COMMAND);
	smTransCommand.WParam = pSelectedQuest->ID;
	smTransCommand.LParam = pSelectedQuest->Kind;
	smTransCommand.SParam = pSelectedQuest->QuestInfo.QuestType;

	if (smWsockServer)
		smWsockServer->Send((char*)&smTransCommand, smTransCommand.size, TRUE);

	// >>> CORREÇÃO: Limpa o HUD se a quest concluída for a quest rastreada
	if (pQuestWindow->bIsQuickQuestActive && pSelectedQuest->ID == pQuestWindow->CurrentQuickQuest.ID)
	{
		pQuestWindow->bIsQuickQuestActive = false;
		ZeroMemory(&pQuestWindow->CurrentQuickQuest, sizeof(sQUEST));
	}
	// <<< FIM DA CORREÇÃO

	ResetQuests = true;
	pQuestWindow->GetSpoiler(pSelectedQuest->Kind)->ResetQuests = true;
	pQuestWindow->GetSpoiler(11)->ResetQuests = true;
}

// >>> NOVA FUNÇÃO PARA ATUALIZAÇÃO EM TEMPO REAL
void cQUESTWINDOW::RequestQuickQuestUpdate()
{
	char debugMsg[256];

	if (!bIsQuickQuestActive)
	{
		wsprintf(debugMsg, "[DEBUG] RequestUpdate: Quest não ativa!");
		// Mostrar no chat
		return;
	}

	wsprintf(debugMsg, "[DEBUG] Enviando OPCODE_QUEST_INFO para ID=%d, Kind=%d",
		CurrentQuickQuest.ID, CurrentQuickQuest.Kind);
	// Mostrar no chat

	smTRANS_COMMAND cmd = {};
	cmd.code = OpCode::OPCODE_QUEST_INFO;
	cmd.size = sizeof(smTRANS_COMMAND);
	cmd.WParam = CurrentQuickQuest.ID;
	cmd.LParam = CurrentQuickQuest.Kind;
	cmd.SParam = 10;

	if (smWsockServer)
		smWsockServer->Send((char*)&cmd, cmd.size, TRUE);
}
// <<< FIM DA NOVA FUNÇÃO

void sSPOILER::DrawQuest(int BaseX, int BaseY)
{

	if (!pSelectedQuest)
		return;

	COLORREF Orange = RGB(255, 100, 45);
	COLORREF White = RGB(240, 240, 240);

	sFULL_INFO* pQuestInfo = &pSelectedQuest->QuestInfo;
	SIZE size = {};
	SIZE size2 = {};
	char buff[500];
	int iY = 140;

	if (pQuestInfo->QuestTitle[0])
	{
		SetFontTextColor(Orange);
		GetTextExtentPoint(0, pSelectedQuest->QuestInfo.QuestTitle, lstrlen(pSelectedQuest->QuestInfo.QuestTitle), &size);
		dsTextLineOut(BaseX + 428 - (size.cx / 2), BaseY + 94, pSelectedQuest->QuestInfo.QuestTitle, lstrlen(pSelectedQuest->QuestInfo.QuestTitle));

		SetFontTextColor(White);
		char* type = "Solo";
		if (pQuestInfo->PartyFlag)
			type = "Party";

		SetFontTextColor(RGB(240, 240, 240));
		GetTextExtentPoint(0, type, lstrlen(type), &size2);
		dsTextLineOut(BaseX + 495, BaseY + 135, type, lstrlen(type));

		DrawFontText(BaseX + 460, BaseY + 135, "Type: ", Orange, 0);
	}


	SetFontTextColor(RGB(240, 240, 240));

	if (pQuestInfo->LevelMin > 0)
	{

		wsprintf(buff, "%d-%d", pQuestInfo->LevelMin, pQuestInfo->LevelMax);
		dsTextLineOut(BaseX + 411, BaseY + 135, buff, lstrlen(buff));

		DrawFontText(BaseX + 322, BaseY + 135, "Level Requerido:", Orange, 0);
	}

	if (pQuestInfo->QuestDesc[0])
	{
		SetFontTextColor(RGB(240, 240, 240));

		for (int i = 0; i < 5; i++)
		{
			if (pQuestInfo->QuestDesc[0 + (i * 34)])
			{
				dsTextLineOut(BaseX + 322, BaseY + iY + 20, &pQuestInfo->QuestDesc[0 + (i * 34)], lstrlen(&pQuestInfo->QuestDesc[0 + (i * 34)]) > 34 ? 34 : lstrlen(&pQuestInfo->QuestDesc[0 + (i * 34)]));
				iY += 14;
			}
		}

		iY += 5;
	}

	if (pQuestInfo->MonsterCount)
	{
		// Define a área visível para a lista de objetivos
		int objectivesTopY = BaseY + 240;
		int objectivesBottomY = BaseY + 320; // Dando um espaço de 80 pixels de altura
		int lineHeight = 14; // Altura de cada linha de texto

		bool isComplete = true;

		DrawFontText(BaseX + 320, BaseY + 225, "Objetivo: ", Orange, 0);

		SetFontTextColor(RGB(240, 240, 240));

		// Variável para calcular a altura total da lista, se toda ela fosse desenhada
		// int totalObjectivesHeight = 0; 

		for (int i = 0; i < pQuestInfo->MonsterCount; i++)
		{
			// Calcula a posição Y onde o texto DEVERIA ser desenhado, incluindo o scroll
			int currentLineY = objectivesTopY + (i * lineHeight) + pSelectedQuest->ObjectivesScrollY;

			// Só desenha a linha se ela estiver dentro da área visível
			if (currentLineY >= objectivesTopY && currentLineY < objectivesBottomY)
			{
				wsprintf(buff, "%d/%d %s", pQuestInfo->MonsterKilled[i], pQuestInfo->MonsterCounts[i], pQuestInfo->MonsterMaps[i] < 0 ? pQuestInfo->MonsterNames[i] : szFields[pQuestInfo->MonsterMaps[i]]);
				dsTextLineOut(BaseX + 320, currentLineY, buff, lstrlen(buff));
			}

			if (pQuestInfo->MonsterKilled[i] < pQuestInfo->MonsterCounts[i])
				isComplete = false;

			// Incrementa a altura total
			// totalObjectivesHeight += lineHeight; 
		}

		pSelectedQuest->Complete = isComplete;

		// Guarda a altura total na struct da quest para usar no MouseWheel.
		// Assim não precisamos recalcular toda vez.
		// (O ideal seria criar um membro na struct sQUEST para isso, mas vamos usar um truque)
		// Para simplificar, faremos o cálculo de limite dentro do MouseWheel.
	}

	if (pQuestInfo->RewardCount || pQuestInfo->RewardGold || pQuestInfo->RewardExp || pQuestInfo->RewardClanExp || pQuestInfo->RewardCoin || pQuestInfo->RewardTCoin)
	{
		iY = 340;

		DrawFontText(BaseX + 320, BaseY + iY - 15, "Recompensa: ", Orange, 0);

		SetFontTextColor(RGB(240, 240, 240));

		if (pQuestInfo->RewardCount)
		{
			for (int i = 0; i < pQuestInfo->RewardCount; i++)
			{
				wsprintf(buff, "%dx %s", pQuestInfo->RewardCounts[i], pQuestInfo->RewardNames[i]);
				dsTextLineOut(BaseX + 320, BaseY + iY, buff, lstrlen(buff));
				iY += 14;
			}
		}

		if (pQuestInfo->RewardGold)
		{
			ZeroMemory(buff, sizeof(buff));
			NumLineComa(pQuestInfo->RewardGold, buff);
			wsprintf(buff, "%s Gold", buff);
			dsTextLineOut(BaseX + 320, BaseY + iY, buff, lstrlen(buff));
			iY += 14;
		}

		if (pQuestInfo->RewardExp)
		{
			ZeroMemory(buff, sizeof(buff));
			NumLineComa64(pQuestInfo->RewardExp, buff);
			wsprintf(buff, "%s Exp", buff);
			dsTextLineOut(BaseX + 320, BaseY + iY, buff, lstrlen(buff));
			iY += 14;
		}

		if (pQuestInfo->RewardClanExp)
		{
			ZeroMemory(buff, sizeof(buff));
			NumLineComa64(pQuestInfo->RewardClanExp, buff);
			wsprintf(buff, "%s ClanExp", buff);
			dsTextLineOut(BaseX + 320, BaseY + iY, buff, lstrlen(buff));
			iY += 14;
		}

		if (pQuestInfo->RewardCoin)
		{
			ZeroMemory(buff, sizeof(buff));
			NumLineComa(pQuestInfo->RewardCoin, buff);
			wsprintf(buff, "%s Coin", buff);
			dsTextLineOut(BaseX + 320, BaseY + iY, buff, lstrlen(buff));
			iY += 14;
		}

		if (pQuestInfo->RewardTCoin)
		{
			ZeroMemory(buff, sizeof(buff));
			NumLineComa(pQuestInfo->RewardTCoin, buff);
			wsprintf(buff, "%s TCoin", buff);
			dsTextLineOut(BaseX + 320, BaseY + iY, buff, lstrlen(buff));
			iY += 14;
		}
	}

	if (pQuestInfo->EndTime.wDay)
	{
		iY = 406;
		DrawFontText(BaseX + 320, BaseY + iY - 15, "Concluido em: ", Orange, 0);

		SetFontTextColor(RGB(240, 240, 240));



		SetFontTextColor(RGB(240, 240, 240));

		wsprintf(buff, "%02d/%02d/%02d - %02d:%02d:%02d", pQuestInfo->EndTime.wDay, pQuestInfo->EndTime.wMonth, pQuestInfo->EndTime.wYear, pQuestInfo->EndTime.wHour, pQuestInfo->EndTime.wMinute, pQuestInfo->EndTime.wSecond);
		dsTextLineOut(BaseX + 400, BaseY + iY - 15, buff, lstrlen(buff));

	}
}