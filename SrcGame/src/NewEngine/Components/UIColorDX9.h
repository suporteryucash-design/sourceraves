#pragma once

#include <d3dx9.h>

namespace UI
{
	class ColorDX9
	{
	public:
		ColorDX9() { d3dColor = D3DCOLOR_ARGB(255, 255, 255, 255); }
		ColorDX9(D3DCOLOR c) { d3dColor = c; }
		ColorDX9(int a, int r, int g, int b) { d3dColor = D3DCOLOR_ARGB(a, r, g, b); }
		ColorDX9(const ColorDX9& c) { d3dColor = c.d3dColor; }

		D3DCOLOR Get() { return d3dColor; }

		void SetAlpha(int i) { a = i; }
	protected:
		union
		{
			struct
			{
				BYTE a, r, g, b;
			};
			D3DCOLOR d3dColor;
		};
	};
}