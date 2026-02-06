#include "CLI.h"
#include <iostream>
#include <Windows.h>
#include "SocketServer/smwsock.h"
#include "Server\onserver.h"
#include "smPacket.h"
#include "GameMasters\GameMasters.h"

using namespace std;

extern int OpenBossTimeMin;
extern int rsRefreshConfig();

CLI commandLine;

CLI::CLI()
{
	done = nullptr;
}

CLI::~CLI()
{
}

bool CLI::run(bool *done)
{
	this->done = done;

	std::string input;

	cout << "Seja bem vindo(a) ao console do server." << endl;
	cout << "O servidor funciona na chave 0xB4 e na porta " << SERVER_TCP_PORT << endl;
	cout << "Os comandos terminam com ';'" << endl;
	cout << "Digite: 'help;' para ter ajuda e 'exit;' para desligar o servidor." << endl;
	cout << "SourceCode by B4ruc" << endl << endl;

	while(!(*this->done))
	{
		cout << "server> ";
		cin >> input;

		if(input.back() != ';')
		{
			cout << "Comandos precisam terminar com ;" << endl;
		}
		else
		{
			process(input);
		}
	}


	return true;
}

bool CLI::process(const std::string &cmd)
{
	
	if(cmd.compare("help;") == 0)
		handleHelpCommand();
	else if(cmd.compare("exit;") == 0)
		handleExitCommand();
	else if(cmd.compare("shutdown;") == 0)
		handleShutdownCommand();
	else if(cmd.compare("clear;") == 0)
		system("cls");
	else if(cmd.compare("online;") == 0)
		handleConnectedCommand();
	else if(cmd.compare(0, 4, "kick") == 0)
		handleKickCommand(cmd);
	else if (cmd.compare("reload;") == 0)
		handleReloadHotuk();
	else if(cmd.compare("reloadGMS;") == 0)
		handleReloadGMSCommand();
	else if(cmd.compare("showGMS;") == 0)
		handlePrintGMSCommand();
	else if (cmd.compare("boss;") == 0)
		handleBossTIME();
	else if (cmd.compare("bosschange;") == 0)
		handleBossTIMEChange();
	else
		cout << "Comando invalido. Digite help; para ajuda" << endl;




	return false;
}

void CLI::handleHelpCommand()
{
	cout << "Comandos terminam em ;" << endl;
	cout << "Comando: help; <Exibe mensagens para auxiliar o administrador>" << endl;
	cout << "Comando: exit; <Fecha o servidor>" << endl;
	cout << "Comando: shutdown; <Fecha o servidor em 3 minutos>" << endl;
	cout << "Comando: clear; <Limpa a tela de comandos>" << endl;
	cout << "Comando: online; <Exibe todos os usuarios conectados ao servidor>" << endl;
	cout << "Comando: kick(player name); <Kika um player do servidor> ex: kick(player1);" << endl;
	cout << "Comando: reload; <Recarrega as configurações>" << endl;
	cout << "Comando: reloadGMS; <Recarrega os Game Masters do servidor>" << endl;
	cout << "Comando: showGMS; <Exibe todos os Game Masters ativados>" << endl;
	cout << "Comando: boss; <Exibe o Boss Time do servidor atual>" << endl;
	cout << "Comando: bosschange; <Muda o horario do boss aleatoriamente>" << endl;
}

void CLI::handleExitCommand()
{
	*this->done = true;
}

void CLI::handleShutdownCommand()
{
	rsShutDown();
	cout << "O servidor sera desligado em 3 minutos" << endl;
}

void CLI::handleConnectedCommand()
{
	int count = 0;

	for(int cnt = 0; cnt < CONNECTMAX; cnt++)
	{
		if(rsPlayInfo[cnt].lpsmSock)
		{
			rsPLAYINFO& player = rsPlayInfo[cnt];

			cout << "Id: " << player.getAccount() << " - Name: " << player.getName() << " - IP: " << player.lpsmSock->szIP << " - Stage: " << player.Position.Area << endl;
			count++;
		}
	}

	cout << "Usuarios conectados: " << count << endl;
}

void CLI::handleKickCommand(const std::string & cmd)
{
	if(cmd.length() < 6)
		return;

	std::string name;
	bool flag = false;

	for(auto it = cmd.begin() + 5; it != cmd.end(); ++it)
	{
		if(*it == ')')
		{
			flag = true;
			break;
		}

		name += *it;
		
	}

	if(!flag) return;

	rsPLAYINFO* player = FindUserFromName(const_cast<char*>(name.c_str()));

	if(!player)
	{
		player = FindUserFromName2(const_cast<char*>(name.c_str()));
	}

	if(player)
	{
		DISCONNECTUSER(player->lpsmSock);
	}
}

void CLI::handlePrintGMSCommand()
{
	GameMasters::getInstance()->print();
}

void CLI::handleReloadGMSCommand()
{
	GameMasters::getInstance()->readFromDatabase();
	cout << "GMS Recarregados" << endl;
}

CLI* CLI::getInstance()
{
	return &commandLine;
}

void CLI::handleBossTIME()
{
	printf("Boss Time: xx:%02d\n", OpenBossTimeMin);
}

void CLI::handleBossTIMEChange()
{
	OpenBossTimeMin = (rand() % 45) + 1;
	printf("Boss Time alterado para: xx:%02d\n", OpenBossTimeMin);
}

void CLI::handleReloadHotuk()
{
	rsRefreshConfig();
	cout << "Configurações recarregadas!" << endl;
}