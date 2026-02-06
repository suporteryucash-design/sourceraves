#pragma once

struct PacketSendRemoveSkin
{

	int size, code;
	int Coins;
	bool SucessoCoins;

	sITEMINFO vInfoSkin;

};


class cRemoveSkinHandler
{
public:
	static cRemoveSkinHandler* getInstance() { static cRemoveSkinHandler instance; return &instance; };

	void SendOpenRemoveSkin(rsPLAYINFO* lpPlayInfo);

	void HandlePacket(rsPLAYINFO* lpPlayInfo, PacketSendRemoveSkin* psPacket);

private:
	int PriceCoinsRemoveSkins = 3000;
};

#define REMOVESKINHANDLER cRemoveSkinHandler::getInstance()