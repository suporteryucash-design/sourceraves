#pragma once
#include <d3d9.h>
#include "sinbaram\sinLinkHeader.h" // Header principal do JOGO
#include "smPacket.h"               // Header de pacotes compartilhado

// Estrutura INTERNA do cliente para guardar a imagem
// Ela "herda" a ROULETTE_ITEM do smPacket.h e adiciona coisas do cliente
struct CLIENT_ROULETTE_ITEM : public ROULETTE_ITEM
{
	// Esses campos são SÓ para o cliente
	LPDIRECT3DTEXTURE9 Image;
	int w;
	int h;
};


class Roulette
{
public:
	static Roulette* GetInstance() { static Roulette instance; return &instance; };

	// Funções do Cliente
	void Init();
	void DrawImage(int Image, int x, int y, int w, int h);
	void Main(); // Animação
	void Draw(); // Desenhar
	bool MouseAction(int x, int y, int w, int h);

	// Funções de Rede (Cliente)
	void Open(smTRANS_COMMAND* packet); // Recebe do Servidor
	void Close();
	bool IsOpen() { return fOpen; };
	void SendRequest(); // Envia para o Servidor
	void RecvList(ROULETTE_ITEM* packet); // Recebe do Servidor

private:
	int fOpen;
	int Images[5];
	LPDIRECT3DTEXTURE9 bImages[1];

	// Usamos a nossa nova struct de cliente
	CLIENT_ROULETTE_ITEM RecvItem[100];

	int SelectItem;
	int ItemCount;
	int Opacity;
	int Point;
};