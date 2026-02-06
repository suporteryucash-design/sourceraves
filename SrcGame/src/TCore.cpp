#include "sinbaram/sinLinkHeader.h"
#include "TCore.h"
#include "field.h"
char Text[38][32];
//Original
/*const char* InfoMapa[38] = {
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Drop de gold e Mana",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
	"Drops e Exp",
	"Drops e Exp",
	"Drops e Exp",
	"Drops e Exp",
	"Drops e Exp",
	"Drops",
	"Drops",
	"Mapa Vazio",
	"Mapa Vazio",
	"Mapa Vazio",
};*/


const char* InfoMapa[9] = {
	"Gold Iniciante",
	"Quest de Gold",
	"Quest 80 ao 85\n Itens 80b\n Receitas\n Fragmentos de Craft",
	"Quest 85 ao 90\nItens 80b\nItens 80c\n Receitas\n Fragmentos de Craft",
	"Quest 90 ao 95\n Itens 80b\nItens 80c\nItens 80d\n Receitas\n Fragmentos de Craft",
	"Quest 95 ao 100\n Itens 80b\nItens 80c\nItens 80d\n Receitas\n Fragmentos de Craft",
	"Quest 100 ao 105\n Itens 80b\nItens 80c\nItens 80d\n Itens 100a\n Receitas\n Fragmentos de Craft",
	"Quest 105 ao 110\n Itens 80b\nItens 80c\nItens 80d\n Itens 100a\n Itens 102\n Receitas\n Fragmentos de Craft",
	"Quests\nCelesto até Bellum",
};

const char* FieldNum[9][4] = {
	//Nº  	Field	Level  	Nome
	{ "0","2",		"1",	"Jardim da Liberdade"},
	{ "1","6",		"1",	"Vila Ruinem"},
	{ "2","27",		"80",	"Estrada de Ferro do Caos"},
	{ "3","28",	"85",	"Coração de Perum"},
	{ "4","37",	"90",	"Ilha Perdida"},
	{ "5","38",	"95",	"Templo Perdido"},
	{ "6","40",	"100",	"Torre sem Fim 1º Andar"},
	{ "7","41",	"105",	"Torre sem Fim 2º Andar"},
	{ "8","11",	"80",	"Campo de Batalha"},
};

//Orginal
/*const char* FieldNum[38][4] = {
	//Nº   Field	Level   Nome
	{ "0","20",		"0",	"Estrada dos Ventos"},
	{ "1","19",		"0",	"Vale Tranquilo"},
	{ "2","17",		"0",	"Floresta dos Espíritos"},
	{ "3","0",		"0",	"Mata das Acácias"},
	{ "4","2",		"0",	"Jardim da Liberdade"},
	{ "5","4",		"0",	"Refugio dos Ancioes"},
	{ "6","5",		"0",	"Castelo dos Perdidos"},
	{ "7","7",		"0",	"Terra Maldita"},
	{ "8","8",		"0",	"Terra Esquecida"},
	{ "9","10",		"0",	"Oasis"},
	{ "10","11",	"55",	"Campo de Batalha"},
	{ "11","12",	"55",	"Terra Proibida"},
	{ "12","25",	"55",	"Caverna das Abelhas"},
	{ "13","24",	"55",	"Caverna dos Cogumelos"},
	{ "14","26",	"65",	"Santuário Sombrio"},
	{ "15","13",	"40",	"Calabouço Antigo 1º Andar"},
	{ "16","14",	"50",	"Calabouço Antigo 2º Andar"},
	{ "17","15",	"60",	"Calabouço Antigo 3º Andar"},
	{ "18","22",	"70",	"Templo Maldito 1º Andar"},
	{ "19","23",	"75",	"Templo Maldito 2º Andar"},
	{ "20","42",	"80",	"Templo Maldito 3º Andar"},
	{ "21","34",	"70",	"Lago da Ganância"},
	{ "22","27",	"80",	"Estrada de Ferro do Caos"},
	{ "23","28",	"85",	"Coração de Perum"},
	{ "24","29",	"90",	"Eura"},
	{ "25","31",	"90",	"Vale Gallubia"},
	{ "26","35",	"90",	"Santuário Congelado"},
	{ "27","36",	"90",	"Covil de Kelvezu"},
	{ "28","37",	"95",	"Ilha Perdida"},
	{ "29","38",	"100",	"Templo Perdido"},
	{ "30","40",	"105",	"Torre Sem Fim 1o Andar"},
	{ "31","41",	"110",	"Torre Sem Fim 2º Andar"},
	{ "32","43",	"121",	"Torre Sem Fim 3º Andar"},
	{ "33","44",	"125",	"Mina de Gelo 1º Andar"},
	{ "34","46",	"132",	"Laboratório Secreto"},
	{ "35","47",	"150",	"Arma Secreta"},
	{ "36","48",	"132",	"Abismo do Mar 1º Andar"},
	{ "37","49",	"132",	"Abismo do Mar 2º andar"}
};*/


int mapa, index = 1, click, lvl, imagemapa;
BOOL stop;
int basex = 450;
int basey = 90;
SIZE size4[9] = {};
extern bool isMousePos(int x, int y, int w, int h);

void TCORE::init() {

	imagens[JANELA] = CreateTextureMaterial("game\\images\\teleport\\window.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[BTNTELEPORT] = CreateTextureMaterial("game\\images\\teleport\\btnteleport.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[BTNTELEPORT_] = CreateTextureMaterial("game\\images\\teleport\\btnteleport_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[BTNCLOSE] = CreateTextureMaterial("game\\images\\teleport\\close.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[BTNCLOSE_] = CreateTextureMaterial("game\\images\\teleport\\close_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[EXP] = CreateTextureMaterial("game\\images\\teleport\\exp.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[HUNT] = CreateTextureMaterial("game\\images\\teleport\\hunt.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[GOLD] = CreateTextureMaterial("game\\images\\teleport\\gold.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[HARD] = CreateTextureMaterial("game\\images\\teleport\\hard.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[SHELTONS] = CreateTextureMaterial("game\\images\\teleport\\sheltons.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[PVP] = CreateTextureMaterial("game\\images\\teleport\\pvp.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[HUNTPVP] = CreateTextureMaterial("game\\images\\teleport\\huntpvp.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[12] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\border.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[13] = CreateTextureMaterial("game\\images\\teleport\\page1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[14] = CreateTextureMaterial("game\\images\\teleport\\page1_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[15] = CreateTextureMaterial("game\\images\\teleport\\page2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[16] = CreateTextureMaterial("game\\images\\teleport\\page2_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[17] = CreateTextureMaterial("game\\images\\teleport\\page3.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[18] = CreateTextureMaterial("game\\images\\teleport\\page3_.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imagens[19] = CreateTextureMaterial("game\\images\\teleport\\expdrop.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[0] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\jardim-liberdade.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[1] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\vila-ruinem.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[2] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\iron1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[3] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\iron2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[4] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\lost1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[5] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\lost2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[6] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\et1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[7] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\et2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[8] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\cba.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[9] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\mine-ice.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[10] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\kcave.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[11] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\kcave.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[12] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\gl.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[13] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\kcave.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[14] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\kcave.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[15] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\oasis.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[16] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\dun2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[17] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\dun3.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[18] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\s1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[19] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\s2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[20] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\s3.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[21] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\gl.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[22] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\iron1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[23] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\iron2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[24] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\eura.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[25] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\ice1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[26] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\ice2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[27] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\kcave.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[28] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\lost1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[29] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\lost2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[30] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\et1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[31] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\et2.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[32] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\et3.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[33] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\mine-ice.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[34] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\lost1.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[35] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\AncientW.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[36] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\SeaA.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[37] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\Stemple.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);
	imgs[38] = CreateTextureMaterial("game\\images\\teleport\\Mapas\\HeartOfFire.png", 0, 0, 0, 0, SMMAT_BLEND_ALPHA);


	for (int i = 0; i < 9; i++) {
		wsprintf(Text[i], "%d. %s", atoi(FieldNum[i][0]), FieldNum[i][3]);
		GetFontTextExtentPoint(Text[i], lstrlen(Text[i]), &size4[i]);
	}
	//AddChatBuff("testaa");

};


void TCORE::DrawImage(int Mat, int x, int y, int w, int h)
{
	HoDrawTexImage(Mat, x, y, w, h, w, h, 255);
}

// Função auxiliar para desenhar texto multilinha
// (Esta função está correta como na última versão, retornando 'int')
int TCORE::DrawMultilineText(int x, int y, const char* text, DWORD color, int lineHeight) {
	char buffer[512];
	// Usar strncpy é mais seguro para evitar estouro de buffer
	strncpy(buffer, text, sizeof(buffer) - 1);
	buffer[sizeof(buffer) - 1] = '\0'; // Garante que a string termina com null

	int currentY = y;
	char* line = strtok(buffer, "\n");

	while (line != NULL) {
		SIZE tempSize = {};
		GetFontTextExtentPoint(line, lstrlen(line), &tempSize);
		// Centralizar cada linha
		int centeredX = x - (tempSize.cx / 2);
		DrawFontText(centeredX, currentY, line, color, 1);
		currentY += lineHeight;
		line = strtok(NULL, "\n");
	}

	// Retorna a posição Y onde o próximo texto deve começar
	return currentY;
}

void TCORE::Draw() {
	if (Open) {

		DWORD CORSELECT = RGB(255, 191, 89);
		DWORD COR = RGB(255, 255, 255);
		DWORD COR1 = RGB(255, 100, 0);
		int cd = (smScreenWidth / 2) - 180;
		stop = TRUE;
		DrawImage(imagens[JANELA], smScreenWidth / 2 - 250, 80, 480, 500);
		DrawImage(imgs[click], smScreenWidth / 2 + 60, 136, 119, 119);

		DrawImage(imagens[12], smScreenWidth / 2 + 50, 130, 145, 130);
		if (index == 1) {
			DrawImage(imagens[13], cd + 44, basey + 400, 26, 26);
		}
		else {
			DrawImage(imagens[14], cd + 44, basey + 400, 26, 26);
		}
		if (index == 2) {
			DrawImage(imagens[15], cd + 74, basey + 400, 26, 26);
		}
		else {
			DrawImage(imagens[16], cd + 74, basey + 400, 26, 26);
		}
		if (index == 3) {
			DrawImage(imagens[17], cd + 104, basey + 400, 26, 26);
		}
		else {
			DrawImage(imagens[18], cd + 104, basey + 400, 26, 26);
		}
		SIZE tempSize = {};
		GetFontTextExtentPoint(FieldNum[click][3], lstrlen(FieldNum[click][3]), &tempSize);
		DrawFontText((smScreenWidth / 2 + 115) - (tempSize.cx / 2), basey + 170, FieldNum[click][3], CORSELECT, 1);


		// Título "Guia de Equipamentos"
		const char* guiaTitulo = "Guia de Equipamentos";
		SIZE tituloSize = {};
		GetFontTextExtentPoint(guiaTitulo, lstrlen(guiaTitulo), &tituloSize);

		int xCentroInfo = smScreenWidth / 2 + 115;
		int yTituloGuia = basey + 200;

		DrawFontText(xCentroInfo - (tituloSize.cx / 2), yTituloGuia, guiaTitulo, CORSELECT, 1);


		// Lista de itens (InfoMapa)
		int proximoY = DrawMultilineText(xCentroInfo, yTituloGuia + 19, InfoMapa[click], COR, 14);


		char LvlReq[32];
		wsprintf(LvlReq, "Level Requerido %d.", atoi(FieldNum[click][2]));
		tempSize = {};
		GetFontTextExtentPoint(LvlReq, lstrlen(LvlReq), &tempSize);

		// Texto "Level Requerido"
		DrawFontText(xCentroInfo - (tempSize.cx / 2), proximoY + 10, LvlReq, CORSELECT, 1);


		// <-- ALTERAÇÃO TAMANHO DO BOTÃO AQUI -->
		if (isMousePos(smScreenWidth / 2 + 35, 450, 182, 48)) {
			// Correção: de (..., 126, 54) para (..., 182, 48)
			DrawImage(imagens[BTNTELEPORT_], smScreenWidth / 2 + 35, 450, 182, 48);
		}
		else {
			// Correção: de (..., 126, 54) para (..., 182, 48)
			DrawImage(imagens[BTNTELEPORT], smScreenWidth / 2 + 35, 450, 182, 48);
		}
		// <-- FIM DA ALTERAÇÃO TAMANHO DO BOTÃO -->

		if (isMousePos(smScreenWidth / 2 + 210, 82, 26, 26)) {
			DrawImage(imagens[BTNCLOSE_], smScreenWidth / 2 + 210, 82, 23, 26);
		}
		else {
			DrawImage(imagens[BTNCLOSE], smScreenWidth / 2 + 210, 82, 23, 26);
		}

		if (index == 1) {


			DrawImage(imagens[GOLD], smScreenWidth / 2 - 223, basey + 42, 40, 13);
			DrawImage(imagens[GOLD], smScreenWidth / 2 - 223, basey + 62, 40, 13);
			DrawImage(imagens[HUNT], smScreenWidth / 2 - 223, basey + 82, 40, 13);
			DrawImage(imagens[HUNT], smScreenWidth / 2 - 223, basey + 102, 40, 13);
			DrawImage(imagens[HUNT], smScreenWidth / 2 - 223, basey + 122, 40, 13);
			DrawImage(imagens[HUNT], smScreenWidth / 2 - 223, basey + 142, 40, 13);
			DrawImage(imagens[HUNT], smScreenWidth / 2 - 223, basey + 162, 40, 13);
			DrawImage(imagens[HUNT], smScreenWidth / 2 - 223, basey + 182, 40, 13);
			DrawImage(imagens[SHELTONS], smScreenWidth / 2 - 223, basey + 202, 40, 13);



			tempSize = {};
			GetFontTextExtentPoint(Text[0], lstrlen(Text[0]), &tempSize);
			if (isMousePos(cd, basey + 40, tempSize.cx + 13, 15)) {

				DrawFontText(cd, basey + 40, Text[0], COR1, 1);
			}
			else if (click == 0) {
				DrawFontText(cd, basey + 40, Text[0], COR1, 1);


			}
			else {
				DrawFontText(cd, basey + 40, Text[0], COR, 1);
			}

			//
			tempSize = {};
			GetFontTextExtentPoint(Text[1], lstrlen(Text[1]), &tempSize);
			if (isMousePos(cd, basey + 60, tempSize.cx + 13, 15)) {
				DrawFontText(cd, basey + 60, Text[1], COR1, 1);
			}
			else if (click == 1) {
				DrawFontText(cd, basey + 60, Text[1], COR1, 1);
			}
			else {
				DrawFontText(cd, basey + 60, Text[1], COR, 1);
			}
			//
			tempSize = {};
			GetFontTextExtentPoint(Text[2], lstrlen(Text[2]), &tempSize);
			if (isMousePos(cd, basey + 80, tempSize.cx + 13, 15)) {
				DrawFontText(cd, basey + 80, Text[2], COR1, 1);
			}
			else if (click == 2) {
				DrawFontText(cd, basey + 80, Text[2], COR1, 1);
			}
			else {
				DrawFontText(cd, basey + 80, Text[2], COR, 1);
			}
			//
			tempSize = {};
			GetFontTextExtentPoint(Text[3], lstrlen(Text[3]), &tempSize);
			if (isMousePos(cd, basey + 100, tempSize.cx + 13, 15)) {
				DrawFontText(cd, basey + 100, Text[3], COR1, 1);
			}
			else if (click == 3) {
				DrawFontText(cd, basey + 100, Text[3], COR1, 1);
			}
			else {
				DrawFontText(cd, basey + 100, Text[3], COR, 1);
			}
			//
			tempSize = {};
			GetFontTextExtentPoint(Text[4], lstrlen(Text[4]), &tempSize);
			if (isMousePos(cd, basey + 120, tempSize.cx + 13, 15)) {
				DrawFontText(cd, basey + 120, Text[4], COR1, 1);
			}
			else if (click == 4) {
				DrawFontText(cd, basey + 120, Text[4], COR1, 1);
			}
			else {
				DrawFontText(cd, basey + 120, Text[4], COR, 1);
			}
			//
			tempSize = {};
			GetFontTextExtentPoint(Text[5], lstrlen(Text[5]), &tempSize);
			if (isMousePos(cd, basey + 140, tempSize.cx + 13, 15)) {
				DrawFontText(cd, basey + 140, Text[5], COR1, 1);
			}
			else if (click == 5) {
				DrawFontText(cd, basey + 140, Text[5], COR1, 1);
			}
			else {
				DrawFontText(cd, basey + 140, Text[5], COR, 1);
			}
			tempSize = {};
			GetFontTextExtentPoint(Text[6], lstrlen(Text[6]), &tempSize);
			if (isMousePos(cd, basey + 160, tempSize.cx + 13, 15)) {
				DrawFontText(cd, basey + 160, Text[6], COR1, 1);
			}
			else if (click == 6) {
				DrawFontText(cd, basey + 160, Text[6], COR1, 1);
			}
			else {
				DrawFontText(cd, basey + 160, Text[6], COR, 1);
			}
			tempSize = {};
			GetFontTextExtentPoint(Text[7], lstrlen(Text[7]), &tempSize);
			if (isMousePos(cd, basey + 180, tempSize.cx + 13, 15)) {
				DrawFontText(cd, basey + 180, Text[7], COR1, 1);
			}
			else if (click == 7) {
				DrawFontText(cd, basey + 180, Text[7], COR1, 1);
			}
			else {
				DrawFontText(cd, basey + 180, Text[7], COR, 1);
			}
			tempSize = {};
			GetFontTextExtentPoint(Text[8], lstrlen(Text[8]), &tempSize);
			if (isMousePos(cd, basey + 200, tempSize.cx + 13, 15)) {
				DrawFontText(cd, basey + 200, Text[8], COR1, 1);
			}
			else if (click == 8) {
				DrawFontText(cd, basey + 200, Text[8], COR1, 1);
			}
			else {
				DrawFontText(cd, basey + 200, Text[8], COR, 1);
			}
		}
		else if (index == 2) {
			// ... (Seu código para a página 2 vai aqui) ...
		}
		else if (index == 3) {
			// ... (Seu código para a página 3 vai aqui) ...
		}
	}

}

bool TCORE::MouseIn() {
	int cd = (smScreenWidth / 2) - 180;
	DWORD COR = RGB(255, 100, 0);
	if (Open) {
		if (isMousePos((smScreenWidth / 2) - 180 + 44, basey + 400, 26, 26)) {
			index = 1;
		}

		if (isMousePos((smScreenWidth / 2) - 180 + 74, basey + 400, 26, 26)) {
			index = 2;
		}
		if (isMousePos((smScreenWidth / 2) - 180 + 104, basey + 400, 26, 26)) {
			index = 3;
		}
		if (isMousePos(smScreenWidth / 2 + 210, 82, 26, 26)) {
			tcoreClose();
			stop = FALSE;
		}
		if (index == 1) {
			if (isMousePos(cd, basey + 40, size4[0].cx + 13, 15)) {

				mapa = atoi(FieldNum[0][1]);
				click = atoi(FieldNum[0][0]);
				lvl = atoi(FieldNum[0][2]);

			}
			if (isMousePos(cd, basey + 60, size4[1].cx + 13, 15)) {
				mapa = atoi(FieldNum[1][1]);
				click = atoi(FieldNum[1][0]);
				lvl = atoi(FieldNum[1][2]);
			}
			if (isMousePos(cd, basey + 80, size4[2].cx + 13, 15)) {
				mapa = atoi(FieldNum[2][1]);
				click = atoi(FieldNum[2][0]);
				lvl = atoi(FieldNum[2][2]);
			}
			if (isMousePos(cd, basey + 100, size4[3].cx + 13, 15)) {
				mapa = atoi(FieldNum[3][1]);
				click = atoi(FieldNum[3][0]);
				lvl = atoi(FieldNum[3][2]);

			}
			if (isMousePos(cd, basey + 120, size4[4].cx + 13, 15)) {
				mapa = atoi(FieldNum[4][1]);
				click = atoi(FieldNum[4][0]);
				lvl = atoi(FieldNum[4][2]);
			}
			if (isMousePos(cd, basey + 140, size4[5].cx + 13, 15)) {
				mapa = atoi(FieldNum[5][1]);
				click = atoi(FieldNum[5][0]);
				lvl = atoi(FieldNum[5][2]);
			}
			if (isMousePos(cd, basey + 160, size4[6].cx + 13, 15)) {
				mapa = atoi(FieldNum[6][1]);
				click = atoi(FieldNum[6][0]);
				lvl = atoi(FieldNum[6][2]);
			}
			if (isMousePos(cd, basey + 180, size4[7].cx + 13, 15)) {
				mapa = atoi(FieldNum[7][1]);
				click = atoi(FieldNum[7][0]);
				lvl = atoi(FieldNum[7][2]);
			}
			if (isMousePos(cd, basey + 200, size4[8].cx + 13, 15)) {
				mapa = atoi(FieldNum[8][1]);
				click = atoi(FieldNum[8][0]);
				lvl = atoi(FieldNum[8][2]);
			}
		}
		else if (index == 2) {
			////////////
			// ... (Seu código de mouse para a página 2 vai aqui) ...
		}

		//////////////////
		else if (index == 3) {
			// ... (Seu código de mouse para a página 3 vai aqui) ...
		}


		// <-- ALTERAÇÃO TAMANHO DO BOTÃO AQUI -->
		// O 'isMousePos' já estava correto (182, 48), então não precisa mexer aqui.
		// Apenas o clique do botão de teleporte.
		if (isMousePos(smScreenWidth / 2 + 35, 450, 182, 48)) {


			if (lpCurPlayer->smCharInfo.Level < lvl) {
				char buff[255];
				wsprintfA(buff, "Level Necessário : %d", lvl);
				cMessageBox.ShowMessage(buff);
				return FALSE;
			}
			else if (StageField[lpCurPlayer->OnStageField]->FieldCode == 16 || StageField[lpCurPlayer->OnStageField]->FieldCode == 30) {
				cMessageBox.ShowMessage(81);
				return FALSE;
			}
			WarpField2(mapa);
			tcoreClose();
			stop = FALSE;
			//sinThrowItemToFeild(&cInvenTory.InvenItem[chaPremiumitem.TelePortCore.ItemIndex]);
			if (lpCurPlayer->PlayerVip <= 0) {
				cInvenTory.InvenItem[chaPremiumitem.TelePortCore.ItemIndex].Flag = 0;
				cInvenTory.CheckWeight();
				cInvenTory.ReFormInvenItem();
			}
		}

	}
	return TRUE;
}