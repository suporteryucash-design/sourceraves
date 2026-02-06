#pragma once

struct PacketChangeItem
{
	int size, code;
	int Count;
	int Coins;

	struct Info
	{
		sITEMINFO ResultItem;

	} InfoChangeItem[11];


	struct GetItem
	{
		char ItemCode[32];
		sITEMINFO vInfoItem;

	} GetChangeItem;
};


struct PacketCreateChangeItem
{

	int size, code;


	struct GetItem
	{
		char ItemCode[32];

		bool Sucesso;


	} GetChangeItem;

};

class cChangeItem
{
public:
	static cChangeItem* getInstance() { static cChangeItem instance; return &instance; };

	void SendOpenChangeItemWindow(rsPLAYINFO* lpPlayInfo);

	void HandlePacket(rsPLAYINFO* lpPlayInfo, PacketChangeItem* psPacket);
	void HandlePacket(rsPLAYINFO* lpPlayInfo, PacketCreateChangeItem* psPacket);


	sITEMINFO InfoItem;

private:
	int PriceChangeItem = 5000;

};

#define CHANGEITEMHANDLER cChangeItem::getInstance()
