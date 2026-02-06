#pragma once

struct TRANS_MIXINFO
{
	int size, code;

	sCRAFTITEM_INFO sCraftItemInfoList[16];
	bool resetflag;
	int index;
};

class cMIX
{
public:
	void LoadMix();
	void SendMixToUser(rsPLAYINFO* lpPlayInfo);

private:
	DWORD GetMainCodeByItemCode(char* mainCode);
	int GetPlusElementCodeByAddCode(char* addCode);
	int mixcount;
};

extern cMIX cMix;