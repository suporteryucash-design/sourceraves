
#include "UIButtonDX9.h"
#include "UIElementDX9.h"
#include "UITextDX9.h"
#include "UIImageRenderDX9.h"
#include "UIImageLoaderDX9.h"
#include "UIEventDX9.h"
#include "Mouse/Mouse.h"
#include "Utils/Geometry.h"
#include "Utils/FileReader.h"
#include "Utils/String.h"
#include "Utils/Macros.h"

namespace UI
{
	ButtonDx9::ButtonDx9(Rectangle2D rRectangle) : ElementDX9(rRectangle)
	{

	}

	ButtonDx9::~ButtonDx9()
	{
	}

	void ButtonDx9::Clear()
	{
		CLEARPTR(pImage);
		CLEARPTR(pImageActive);
		CLEARPTR(pImageDisable);
		UI::ImageLoaderDX9::DeleteImage(pImage);
		UI::ImageLoaderDX9::DeleteImage(pImageActive);
		UI::ImageLoaderDX9::DeleteImage(pImageDisable);
	}

	void ButtonDx9::SetActiveImage(std::pair<class UI::ImageDX9*, class UI::ImageDX9*> pPair)
	{
		pImage = pPair.first;
		pImageActive = pPair.second;
	}

	void ButtonDx9::Render(int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (IsOpen())
		{
			if ((iWidth - GetX()) <= 0)
				return;

			if ((iHeight - GetY()) <= 0)
				return;

			int iRenderX = GetX() + iX;
			int iRenderY = GetY() + iY;
			int iRenderWidth = low(GetWidth(), iWidth - GetX());
			int iRenderHeight = low(GetHeight(), iHeight - GetY());

			if (bDisable)
			{
				UI::ImageRenderDX9::Render(pImageDisable, iRenderX, iRenderY, iRenderWidth, iRenderHeight, iSourceX, iSourceY, -1);
				bHover = FALSE;
				bSelect = FALSE;
				return;
			}

			if (bCanHold && bHolding)
				UI::EventDX9::Invoke(iEventID);

			if (bHover || bSelect)
			{
				if (pGroupMain)
				{
					if (pGroupMain->GetIndexObject() != GetID())
						bSelect = FALSE;
				}
				UI::ImageRenderDX9::Render(pImageActive, iRenderX, iRenderY, iRenderWidth, iRenderHeight, iSourceX, iSourceY, -1);
			}
			else
				UI::ImageRenderDX9::Render(pImage, iRenderX, iRenderY, iRenderWidth, iRenderHeight, iSourceX, iSourceY, -1);

			ElementDX9::Render(iRenderX, iRenderY, iRenderWidth, iRenderHeight, iSourceX, iSourceY);
		}
	}



	BOOL ButtonDx9::OnMouseClick(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen() || bDisable)
			return FALSE;

		Point2D* psPosition = pcMouse->GetPosition();

		int iRenderX = GetX() + iX + iSourceX;
		int iRenderY = GetY() + iY + iSourceY;
		int iRenderWidth = low(GetWidth(), iWidth);
		int iRenderHeight = low(GetHeight(), iHeight);

		if (bCanHold && bHolding && (pcMouse->GetEvent() == ClickUpL || pcMouse->GetEvent() == ClickUpR))
			bHolding = FALSE;

		// Inside X?
		if ((psPosition->iX >= iRenderX) && (psPosition->iX <= (iRenderX + iRenderWidth - iSourceX)))
		{
			// Inside Y?
			if ((psPosition->iY >= iRenderY) && (psPosition->iY <= (iRenderY + iRenderHeight - iSourceY)))
			{
				//Dropdown Menu
				if ((pDropdownMenu) && !pDropdownMenu->IsOpen() && pDropdownMenu->GetMouseEvent() == pcMouse->GetEvent())
				{
					pDropdownMenu->Open();
					return TRUE;
				}
				else if ((pDropdownMenu) && pDropdownMenu->IsOpen() && pDropdownMenu->GetMouseEvent() == pcMouse->GetEvent())
				{
					pDropdownMenu->Close();
					return TRUE;
				}

				if (bSelectType)
				{
					if (pGroupMain)
					{
						if (!bSelect)
							pGroupMain->SetIndexObject(GetID());

						bSelect = TRUE;
					}
					else
						bSelect = bSelect ? FALSE : TRUE;
				}

				if (iEventID && eMouseEvent == pcMouse->GetEvent() || bHolding)
				{
					if (bCanHold)
						bHolding = TRUE;

					UI::EventDX9::Invoke(iEventID);
					return TRUE;
				}
			}
		}

		return FALSE;
	}

	void ButtonDx9::OnMouseMove(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen() || bDisable)
			return;

		Point2D* psPosition = pcMouse->GetPosition();

		int iRenderX = GetX() + iX + iSourceX;
		int iRenderY = GetY() + iY + iSourceY;
		int iRenderWidth = low(GetWidth(), iWidth);
		int iRenderHeight = low(GetHeight(), iHeight);

		bHover = FALSE;
		// Inside X?
		if ((psPosition->iX >= iRenderX) && (psPosition->iX <= (iRenderX + iRenderWidth - iSourceX)))
		{
			// Inside Y?
			if ((psPosition->iY >= iRenderY) && (psPosition->iY <= (iRenderY + iRenderHeight - iSourceY)))
			{
				bHover = TRUE;
			}
		}
	}
}