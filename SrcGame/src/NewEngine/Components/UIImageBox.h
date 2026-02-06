#pragma once

#include "UIElementDX9.h"
#include "UIImageDX9.h"
#include "Utils/Geometry.h"
#include <utility>
#include <memory>

namespace UI
{
	typedef std::shared_ptr<class ImageBox> ImageBox_ptr;
	class ImageBox : public ElementDX9
	{
	public:
		//Constructor
		ImageBox(class Rectangle2D rRectangle);
		virtual ~ImageBox();

		void Clear();

		//Setters and Getters
		void SetImage(class ImageDX9* pImage);
		void SetActiveImage(std::pair<class ImageDX9*, class ImageDX9*> pPair);
		void SetGroup(std::shared_ptr<class Group> pGroupMain);
		void SetColor(DWORD _dwColor) { dwColor = _dwColor; }
		void Swap();
		void Swap(BOOL bActiveImage);
		void SetSourceBox(Rectangle2D sBox) { sSourceBox = sBox; }
		void SetTexture(LPDIRECT3DTEXTURE9 ps) { psTexture = ps; }
		void SetScale(float f) { fScale = f; }

		ImageDX9* GetImage() { return pImage; }
		ImageDX9* GetImageActive1() { return pImage; }
		ImageDX9* GetImageActive2() { return pImage; }

		//Render
		void Render(int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY);
	private:
		class ImageDX9* pImage = NULL;
		class ImageDX9* pImageActive1 = NULL;
		class ImageDX9* pImageActive2 = NULL;

		std::shared_ptr<class Group> pGroup = NULL;

		DWORD dwColor = -1;

		LPDIRECT3DTEXTURE9 psTexture = NULL;

		float fScale = 1.0f;

		Rectangle2D sSourceBox;
	};
}