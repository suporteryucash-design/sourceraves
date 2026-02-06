
#include "UIWindowDX9.h"
#include "UIImageLoaderDX9.h"
#include "UIImageRenderDX9.h"
#include "UIEventDX9.h"
#include "UIScrollDX9.h"
#include "UIGroup.h"
#include "NewEngine/DirectX/DXGraphicEngine.h"
#include "Keyboard/Keyboard.h"
#include "Mouse/Mouse.h"
#include <vector>


namespace UI
{
	WindowDX9::WindowDX9(Rectangle2D rRectangle) : ElementDX9(rRectangle), rRectViewPort(rRectangle)
	{
	}

	WindowDX9::~WindowDX9()
	{
	}

	void WindowDX9::Clear()
	{
		for (std::vector<Element_ptr>::iterator it = vElementsChild.begin(); it != vElementsChild.end(); it++)
		{
			Element_ptr p = *it;
			p->Clear();
			p.reset();
		}

		vElementsChild.clear();

		UI::ImageLoaderDX9::DeleteImage(pImage);

		pImage = NULL;
	}

	void WindowDX9::SetBox(Rectangle2D sBox)
	{
		rRectViewPort = sBox;
		rRect = sBox;
	}

	BOOL WindowDX9::IsHover()
	{
		if (!IsOpen())
			bIsHover = FALSE;

		return bIsHover;
	}

	void WindowDX9::Update(float fTime)
	{
		if (IsOpen())
		{
			// Render Objects
			for (auto& v : vElementsChild)
			{
				if (v->GetType() == TYPE_Window)
					v->Update(fTime);
				else
					v->Update(fTime);
			}
		}
	}

	void WindowDX9::Render(int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY, int iSourceWidth, int iSourceHeight)
	{
		if (IsOpen())
		{
			//Fix Source iWidth and iHeight
			if (iSourceWidth == -1)
				iSourceWidth = GetWidth();
			if (iSourceHeight == -1)
				iSourceHeight = GetHeight();

			if (iWidth <= 0)
				return;

			if (iHeight <= 0)
				return;

			int iRenderX = GetX() + iX;
			int iRenderY = GetY() + iY;
			int iRenderWidth = low(GetWidth(), iWidth);
			int iRenderHeight = low(GetHeight(), iHeight);

			if (cColorBackground.Get() != 0)
				GRAPHICENGINE->DrawRectangle2D(Rectangle2D(iRenderX, iRenderY, iRenderWidth, iRenderHeight), cColorBackground.Get(), cColorBackground.Get());

			if (pImage)
				UI::ImageRenderDX9::Render(pImage, iRenderX, iRenderY, pImage->GetWidth(), pImage->GetHeight(), iSourceX, iSourceY, -1);

			// Render Objects
			for (const auto& v : vElementsChild)
			{
				if (v->IsParentChild())
				{
					if (v->GetType() == TYPE_Window)
						v->Render(iRenderX, iRenderY, iRenderWidth, iRenderHeight, iSourceX, iSourceY, iSourceWidth, iSourceHeight);
					else
						v->Render(iRenderX, iRenderY, iRenderWidth, iRenderHeight, iSourceX, iSourceY);
				}
				else
				{
					if (v->GetType() == TYPE_Window)
						v->Render(iRenderX, iRenderY, iRenderWidth, iRenderHeight, 0, 0, iSourceWidth, iSourceHeight);
					else
						v->Render(iRenderX, iRenderY, iRenderWidth, iRenderHeight, 0, 0);
				}
			}

			// Scroll
			if (pScrollMain)
				pScrollMain->Render(iRenderX, iRenderY, iRenderWidth, iRenderHeight, iSourceX, iSourceY);

			ElementDX9::Render(iRenderX, iRenderY, iRenderWidth, iRenderHeight, iSourceX, iSourceY);
		}
	}


	BOOL WindowDX9::OnMouseClick(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen())
			return FALSE;

		Point2D* psPosition = pcMouse->GetPosition();

		BOOL bRet = FALSE;

		if (IsHover() && bFocusWindow)
			bRet = TRUE;

		int iRenderX = GetX() + iX;
		int iRenderY = GetY() + iY;
		int iRenderWidth = low(GetWidth(), iWidth);
		int iRenderHeight = low(GetHeight(), iHeight);
		Rectangle2D rBox = { iRenderX, iRenderY, iRenderWidth, iRenderHeight };
		Rectangle2D rSelBox = { iRenderX + rRectSelectMove.iX, iRenderY + rRectSelectMove.iY, rRectSelectMove.iWidth, rRectSelectMove.iHeight };

		//Event
		if (pcMouse->GetEvent() == eMouseEvent && rBox.Inside_(psPosition))
			UI::EventDX9::Invoke(iEventID);

		for (UINT u = vElementsChild.size(); u > 0; u--)
		{
			const auto& v = vElementsChild[u - 1];
			if (v->OnMouseClick(pcMouse, iRenderX, iRenderY, iRenderWidth, iRenderHeight, 0, 0))
			{
				bRet = TRUE;
				break;
			}
		}

		if (pScrollMain)
			bRet = pScrollMain->OnMouseClick(pcMouse, iRenderX, iRenderY, iWidth, iHeight, 0, 0);

		if (bCanMove)
		{
			if (bSelected)
			{
				if (pcMouse->GetEvent() == ClickUpL)
					bSelected = FALSE;
			}
			else if (rSelBox.Inside_(psPosition))
			{
				if (pcMouse->GetEvent() == ClickDownL)
				{
					bSelected = TRUE;
					sPointMouse.iX = abs(pcMouse->GetPosition()->iX - GetX());
					sPointMouse.iY = abs(pcMouse->GetPosition()->iY - GetY());
					bRet = TRUE;
				}
			}
		}

		return bRet;
	}

	BOOL WindowDX9::OnMouseScroll(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen())
			return FALSE;

		//Compute iWidth and iHeight
		iWidth -= GetX();
		iHeight -= GetY();

		int iRenderX = GetX() + iX;
		int iRenderY = GetY() + iY;
		int iRenderWidth = low(GetWidth(), iWidth);
		int iRenderHeight = low(GetHeight(), iHeight);

		for (UINT u = vElementsChild.size(); u > 0; u--)
		{
			const auto& v = vElementsChild[u - 1];
			if (v->OnMouseScroll(pcMouse, iRenderX + iSourceX, iRenderY + iSourceY, iRenderWidth - iSourceX, iRenderHeight - iSourceY, iSourceX, iSourceY))
				return TRUE;
		}

		return FALSE;
	}

	void WindowDX9::OnMouseMove(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen())
			return;

		//Compute iWidth and iHeight
		iWidth -= GetX();
		iHeight -= GetY();

		int iRenderX = GetX() + iX;
		int iRenderY = GetY() + iY;
		int iRenderWidth = low(GetWidth(), iWidth);
		int iRenderHeight = low(GetHeight(), iHeight);

		BOOL bOldHover = bIsHover;

		if (Rectangle2D(iRenderX, iRenderY, iRenderWidth, iRenderHeight).Inside_(pcMouse->GetPosition()))
			bIsHover = TRUE;
		else
			bIsHover = FALSE;

		for (UINT u = vElementsChild.size(); u > 0; u--)
		{
			const auto& v = vElementsChild[u - 1];
			if (v->IsParentChild())
			{
				v->OnMouseMove(pcMouse, iRenderX + iSourceX, iRenderY + iSourceY, iRenderWidth - iSourceX, iRenderHeight - iSourceY, iSourceX, iSourceY);
			}
			else
			{
				v->OnMouseMove(pcMouse, iRenderX, iRenderY, iWidth, iWidth, 0, 0);
			}
		}

		if (pScrollMain)
			pScrollMain->OnMouseMove(pcMouse, iRenderX, iRenderY, iWidth, iWidth, 0, 0);

		if (bSelected)
		{
			int iX = pcMouse->GetPosition()->iX - sPointMouse.iX;
			int iY = pcMouse->GetPosition()->iY - sPointMouse.iY;

			SetPosition(iX < 0 ? 0 : iX, iY < 0 ? 0 : iY);
		}

		if (bIsHover != bOldHover && (iHoverEventID != (-1)))
		{
			UI::EventDX9::Invoke(iHoverEventID);
		}
	}

	BOOL WindowDX9::OnKeyChar(class CKeyboard* pcKeyboard)
	{
		if (!IsOpen())
			return FALSE;

		for (UINT u = vElementsChild.size(); u > 0; u--)
		{
			const auto& v = vElementsChild[u - 1];
			if (v->OnKeyChar(pcKeyboard))
				return TRUE;
		}
		return FALSE;
	}

	BOOL WindowDX9::OnKeyPress(class CKeyboard* pcKeyboard)
	{
		if (!IsOpen())
			return FALSE;

		BOOL bRet = FALSE;

		for (UINT u = vElementsChild.size(); u > 0; u--)
		{
			const auto& v = vElementsChild[u - 1];
			if (v->OnKeyPress(pcKeyboard))
				bRet = TRUE;
		}

		return bRet;
	}

	void WindowDX9::AddElement(Element_ptr pElement)
	{
		vElementsChild.push_back(pElement);
	}
	BOOL WindowDX9::DelElement(Element_ptr pElement)
	{
		for (std::vector<Element_ptr>::iterator it = vElementsChild.begin(); it != vElementsChild.end(); )
		{
			Element_ptr p = (*it);
			if (p == pElement)
			{
				p->Clear();
				p.reset();
				it = vElementsChild.erase(it);
				return TRUE;
			}
			else
				it++;
		}

		return FALSE;
	}
}