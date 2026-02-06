#pragma once


class cREI
{
public:

	int cnt;
	int State;

	void ReiPvPreset();
	void UpdateCoin(char* ID, int Coins);
};

extern cREI cRei;