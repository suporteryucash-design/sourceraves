#pragma once

struct PacketPostBox
{
	int size, code;

	DWORD Code, Head, ChkSum;
	char ItemCode[32];
	char ItemName[32];
	
	char NickName[32];
	int Tamanho;

	sITEM pbItem;

};