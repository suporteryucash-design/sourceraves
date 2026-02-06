#pragma once
class TCORE {
public:
	static TCORE* GetInstance() { static TCORE instance; return &instance; };
	void tcoreOpen() { this->Open = 1; };
	void tcoreClose() { this->Open = 0; };
	void tcoreVeriflevel(int lvl);
	bool IsOpen() { return Open; };
	void init();
	void Draw();
	void DrawImage(int Mat, int x, int y, int w, int h);
	int DrawMultilineText(int x, int y, const char* text, DWORD color, int lineHeight);
	bool MouseIn();
	enum img { JANELA, BTNTELEPORT, BTNTELEPORT_, BTNCLOSE, BTNCLOSE_, EXP, HUNT, GOLD, HARD, SHELTONS, PVP, HUNTPVP };
	int imagens[20];
	int imgs[48];
	//enum maps{};
private:
	int Open;
};