
#include "UIScrollDX9.h"
#include "UIElementDX9.h"
#include "UIImageLoaderDX9.h"
#include "UIImageRenderDX9.h"
#include "Utils/Macros.h"
#include "Utils/Geometry.h"

namespace UI
{
	ScrollDX9::ScrollDX9(Rectangle2D rRectangle) : ElementDX9(rRectangle)
	{
		rScroll = new Rectangle2D(0, 0, 0, 0);
	}

	ScrollDX9::~ScrollDX9()
	{
		DELET(rScroll);
	}

	void ScrollDX9::Clear()
	{
		CLEARPTR(pImage);
		CLEARPTR(pImageScroller);
		CLEARPTR(pImageBackground);
		UI::ImageLoaderDX9::DeleteImage(pImage);
		UI::ImageLoaderDX9::DeleteImage(pImageScroller);
		UI::ImageLoaderDX9::DeleteImage(pImageBackground);

		DELET(rScroll);
	}

	void ScrollDX9::Render(int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (IsOpen())
		{
			int iRenderX = GetX() + iX;
			int iRenderY = GetY() + iY;
			int iRenderWidth = GetWidth();
			int iRenderHeight = GetHeight();

			UI::ImageRenderDX9::Render(pImage, iRenderX + iSourceX, iRenderY + iSourceY, iRenderWidth, iRenderHeight, iSourceX, iSourceY, -1);

			int iPercent = (bVertical ? rScroll->iY : rScroll->iX);

			// Background render?
			if (pImageBackground)
			{
				int iWidthBackground = bVertical ? iRenderWidth : (iPercent + (iWidthScroller >> 1));
				int iHeightBackground = bVertical ? (iPercent + (iHeightScroller >> 1)) : iRenderHeight;
				UI::ImageRenderDX9::Render(pImageBackground, iRenderX + iSourceX, iRenderY + iSourceY, iWidthBackground, iHeightBackground, iSourceX, iSourceY, -1);
			}

			// Scroller render?
			if (pImageScroller)
			{
				int iXScroller = bVertical ? ((iRenderWidth >> 1) - (iWidthScroller >> 1)) : 0;
				int iYScroller = bVertical ? 0 : ((iRenderHeight >> 1) - (iHeightScroller >> 1));
				UI::ImageRenderDX9::Render(pImageScroller, iRenderX + iSourceX + iXScroller + rScroll->iX, iRenderY + iSourceY + iYScroller + rScroll->iY, iWidthScroller, iHeightScroller, iSourceX, iSourceY, -1);
			}

			ElementDX9::Render(iRenderX, iRenderY, iWidth, iHeight, iSourceX, iSourceY);
		}
	}

	BOOL ScrollDX9::OnMouseClick(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen())
			return FALSE;

		EMouseEvent eEvent = pcMouse->GetEvent();

		if (EMouseEvent::ClickDownL != eEvent && EMouseEvent::ClickUpL != eEvent)
			return FALSE;
		if (eEvent == EMouseEvent::ClickUpL && bScrollable)
		{
			bScrollable = FALSE;
			return TRUE;
		}

		Point2D* psPosition = pcMouse->GetPosition();

		int iRenderX = GetX() + iX + iSourceX;
		int iRenderY = GetY() + iY + iSourceX;
		int iRenderWidth = GetWidth();
		int iRenderHeight = GetHeight();

		// Inside X?
		if ((psPosition->iX >= iRenderX) && (psPosition->iX <= (iRenderX + iRenderWidth - iSourceX)))
		{
			// Inside Y?
			if ((psPosition->iY >= iRenderY) && (psPosition->iY <= (iRenderY + iRenderHeight - iSourceY)))
			{
				if (eEvent == ClickDownL)
					bScrollable = TRUE;
				return TRUE;
			}
		}
		return FALSE;
	}

	BOOL ScrollDX9::OnMouseScroll(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen())
			return FALSE;

		Point2D* psPosition = pcMouse->GetPosition();

		int iRenderX = GetX() + iX + iSourceX;
		int iRenderY = GetY() + iY + iSourceX;

		int iXScrollBar = iRenderX + (iWidthScroller >> 1);
		int iYScrollBar = iRenderY + (iHeightScroller >> 1);

		if (bVertical)
		{
			rScroll->iY = rScroll->iY - (pcMouse->GetDistance() * 16);
			if (rScroll->iY > (GetHeight() - (iHeightScroller >> 1)))
				rScroll->iY = (int)((float)GetHeight() - (float)(iHeightScroller >> 1));
			else if (rScroll->iY < 0)
				rScroll->iY = 0;
		}

		return TRUE;
	}

	void ScrollDX9::OnMouseMove(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen() || !bScrollable)
			return;

		Point2D* psPosition = pcMouse->GetPosition();

		int iRenderX = GetX() + iX + iSourceX;
		int iRenderY = GetY() + iY + iSourceX;

		int iXScrollBar = iRenderX + (iWidthScroller >> 1);
		int iYScrollBar = iRenderY + (iHeightScroller >> 1);

		if (bVertical)
		{
			rScroll->iY = psPosition->iY - iYScrollBar;
			if (rScroll->iY > (GetHeight() - (iHeightScroller >> 1)))
				rScroll->iY = (int)((float)GetHeight() - (float)(iHeightScroller >> 1));
			else if (rScroll->iY < 0)
				rScroll->iY = 0;
		}
		else
		{
			rScroll->iX = psPosition->iX - iXScrollBar;
			if (rScroll->iX > (GetWidth() - (iWidthScroller >> 1)))
				rScroll->iX = (int)((float)GetWidth() - (float)(iWidthScroller >> 1));
			else if (rScroll->iX < 0)
				rScroll->iX = 0;
		}
	}

	int ScrollDX9::GetPercent()
	{
		float fMinMax = fMaxScroll - fMinScroll;

		float fRet = 0;

		if (bVertical)
			fRet = (((float)rScroll->iY * fMinMax) / ((float)GetHeight() - (float)(iHeightScroller >> 1))) + fMinScroll;
		else
			fRet = (((float)rScroll->iX * fMinMax) / ((float)GetWidth() - (float)(iWidthScroller >> 1))) + fMinScroll;

		return (int)round(fRet);
	}

	void ScrollDX9::SetPercent(int iCur)
	{
		float fMinMax = fMaxScroll - fMinScroll;
		if (iCur >= (int)fMinScroll && iCur <= (int)fMaxScroll)
		{
			iCurrentPercent = iCur;
			if (bVertical)
			{
				rScroll->iY = (int)round(abs((((float)GetHeight() - (float)(iHeightScroller >> 1))* (float)iCur) / fMinMax) + fMinScroll);
				if (rScroll->iY < 0)
					rScroll->iY = 0;
			}
			else
			{
				rScroll->iX = (int)round(abs((((float)GetWidth() - (float)(iWidthScroller >> 1))* (float)iCur) / fMinMax) + fMinScroll);
				if (rScroll->iX < 0)
					rScroll->iX = 0;
			}
		}
	}
}