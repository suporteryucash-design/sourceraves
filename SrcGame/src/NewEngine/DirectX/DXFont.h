#pragma once

#include <string>
#include <vector>
#include <d3dx9.h>
#include <Windows.h>

#define FontTam17  FONTHANDLER->CreateFont("Comic Sans Ms", 17, 0, FALSE, FALSE, -1);
#define FontDefault  FONTHANDLER->CreateFont("Comic Sans Ms", 16, 0, FALSE, FALSE, -1);

struct stFontStructure
{
	std::string fname;
	ID3DXFont* hFont;
	int Width;
	int Height;
	BOOL italic;
	BOOL bold;
	UINT uWidthWhitespace;
};

namespace DX
{
	typedef std::shared_ptr<class DXFont> LPFONT;

	class DXFont
	{
	private:
		std::vector<stFontStructure> vFontResource;

	public:
		static DXFont* getInstance()
		{
			static DXFont inst;
			return &inst;
		}
		void Init();
		int CreateFont(const char* FontName, int iHeight, int iWidth, BOOL Italic, BOOL Bold, int MemValue);
		int GetWidthText(int FontObject, const char* Text, INT Size);
		int GetHeightText(int FontObject, const char* Text, RECT rRect);
		int GetHeightText(int FontObject, UINT uFormat, const char* Text, RECT rRect);
		int GetHeightText(int iFontID);
		void Draw(int FontObject, int x, int y, const std::string& pText, UINT uFormat, D3DCOLOR Color);
		void Draw(int FontObject, RECT& rRect, LPCTSTR Text, INT Count, UINT uFormat, D3DCOLOR Color);
		void Draw(int FontObject, RECT& rRect, const std::string& strText, UINT uFormat, D3DCOLOR Color);
		void DrawBellatraFont(int x, int y, float Size, DWORD Color, const char* Text, ...);
		void OnResetDevice();
		void OnLostDevice();
		void ReCreateFontDevice();
		virtual ~DXFont();
	};

	BOOL GetTextExtentPoint(LPCTSTR lpString, int c, LPSIZE  lpSize, int fontObject = 0);
	void SetTextColor(COLORREF crColor);
	int DrawText(int x, int y, LPCTSTR lpszString, int nCount);
	int DrawFontText(int x, int y, LPCTSTR lpszString, int nCount);
}
#define FONTHANDLER (DX::DXFont::getInstance())