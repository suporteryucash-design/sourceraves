#include "News.h"
#include "File\File.h"
#include "smPacket.h"
#include <string>
#include <iostream>
#include "SocketServer/smwsock.h"

using namespace std;

extern int OpenBossTimeMin;

void News::welcome()
{
	try
	{
		File file("cServer\\Welcome.ini");

		int bosstime = file.readInt("Welcome", "bosstime");
		std::string message = file.readString("Welcome", "message");

		if(player && player->lpsmSock)
		{
			TRANS_CHATMESSAGE packet;

			packet.code = OpCode::OPCODE_WHISPERMESSAGE;

			strcpy_s(packet.szMessage, sizeof(packet.szMessage), message.c_str());

			packet.size = 32 + lstrlen(packet.szMessage);
			packet.dwIP = 3;
			packet.dwObjectSerial = 0;

			player->lpsmSock->Send((char *)&packet, packet.size, TRUE);

			if(bosstime)
			{
				memset(packet.szMessage, 0, sizeof(packet.szMessage));

				wsprintf(packet.szMessage, "> Boss Time: xx:%02d", OpenBossTimeMin);

				player->lpsmSock->Send((char *)&packet, packet.size, TRUE);
			}

		}
	}
	catch(FileException &e)
	{
		cerr << "News::welcome() - " << e.what() << endl;
	}
}

