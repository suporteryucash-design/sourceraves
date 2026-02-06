#pragma once

#include "..\\Shared\\ChangeClass.h"

class cChangeClass
{
public:
	static cChangeClass * getInstance() { static cChangeClass instance; return &instance; };


	void OpenNpc(rsPLAYINFO* lpPlayInfo);
	void RecvChange(rsPLAYINFO* lpPlayInfo, ChangeClassPlayer * psPacket);
	void ChangeClass(char * ID);
	void DBS(char * Nick, char * ID, int Class);
	void SetDbTopLevel(char * Nick);

};

#define ChangeClassHandler cChangeClass::getInstance()

