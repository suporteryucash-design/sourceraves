
#include "UIDropdownMenuDX9.h"
#include "UIImageLoaderDX9.h"
#include "UIImageRenderDX9.h"
#include "UITextDX9.h"
#include "UIEventDX9.h"
#include "Mouse/Mouse.h"
#include "Utils/Geometry.h"
#include <string>

namespace UI
{
	DropdownMenuDX9::DropdownMenuDX9()
	{
	}

	DropdownMenuDX9::DropdownMenuDX9(Rectangle2D sBox) : ElementDX9(sBox)
	{
		bShow = FALSE;
	}

	DropdownMenuDX9::~DropdownMenuDX9()
	{
	}

	void DropdownMenuDX9::Open()
	{
		bAnimate = TRUE;
		bOpen = TRUE;
		bClose = FALSE;
		fProgress = 0.0f;
		bShow = TRUE;

		if (pGroup)
			pGroup->SetIndexObject(GetID());

		if (ePosition == DROPDOWNPOSITION_Left)
			sAnimateBox = Point2D(-GetWidth(), 0);
	}

	void DropdownMenuDX9::Close()
	{
		bAnimate = TRUE;
		bOpen = FALSE;
		bClose = TRUE;
		fProgress = 1.0f;
	}

	void DropdownMenuDX9::Clear()
	{
		for (size_t i = 0; i < vOptions.size(); i++)
		{
			vOptions[i].pText->Clear();
			vOptions[i].pText.reset();
		}

		vOptions.clear();
		iHeightMenu = 0;
	}

	void DropdownMenuDX9::SetMenuBackground(std::string strImageTop, std::string strImageMiddle, std::string strImageBottom, std::string strImageMain)
	{
		pImageTop = UI::ImageLoaderDX9::LoadImage(strImageTop.c_str());
		pImageMiddle = UI::ImageLoaderDX9::LoadImage(strImageMiddle.c_str());
		pImageBottom = UI::ImageLoaderDX9::LoadImage(strImageBottom.c_str());
		pImageMain = UI::ImageLoaderDX9::LoadImage(strImageMain.c_str());
	}

	Text_ptr DropdownMenuDX9::MakeOption(const std::string& strText, const Rectangle2D& rBox, BOOL bBold, const DWORD dwColor, const DWORD dwHoverColor)
	{
		Text_ptr pText = std::make_shared<TextDX9>(strText, rBox, bBold, dwColor);
		pText->SetNoClip(TRUE);
		pText->SetColorHover(dwHoverColor);
		pText->SetSelectType(TRUE);

		return pText;
	}

	void DropdownMenuDX9::AddOption(Text_ptr p, BOOL bChild)
	{
		p->SetBox(Rectangle2D(p->GetX(), p->GetY() + (iHeightMenu), p->GetWidth(), p->GetHeight()));
		p->SetID(vOptions.size() + 1);
		p->SetHorizontalAlign(ALIGN_Center);
		p->SetVerticalAlign(ALIGN_Middle);

		Option sOption;
		sOption.bChild = bChild;
		sOption.pText = p;

		vOptions.push_back(sOption);

		iHeightMenu += p->GetHeight();
	}

	void DropdownMenuDX9::AddOption(Text_ptr p, BOOL bChild, int iID)
	{
		p->SetBox(Rectangle2D(p->GetX(), p->GetY() + (iHeightMenu), p->GetWidth(), p->GetHeight()));
		p->SetID(iID);
		p->SetHorizontalAlign(ALIGN_Center);
		p->SetVerticalAlign(ALIGN_Middle);

		Option sOption;
		sOption.bChild = bChild;
		sOption.pText = p;

		vOptions.push_back(sOption);

		iHeightMenu += p->GetHeight();
	}

	void DropdownMenuDX9::RemoveOption(int iID)
	{
		for (size_t i = 0; i < vOptions.size(); i++)
		{
			if (vOptions[i].pText->GetID() == iID)
			{
				iHeightMenu -= vOptions[i].pText->GetHeight();
				vOptions[i].pText->Clear();
				vOptions[i].pText.reset();
				vOptions.erase(vOptions.begin() + i);
				break;
			}
		}
	}

	void DropdownMenuDX9::Animate()
	{
		if (bAnimate)
		{
			if (bOpen)
			{
				if (ePosition == DROPDOWNPOSITION_Left)
					sAnimateBox.iX += 5;

				if (sAnimateBox.iX > 0 || sAnimateBox.iY > 0)
				{
					bAnimate = FALSE;
					bOpen = TRUE;
					bClose = FALSE;
				}

				fProgress += 0.05f;
				if (fProgress > 1.0f)
					fProgress = 1.0f;
			}
			else if (bClose)
			{
				if (ePosition == DROPDOWNPOSITION_Left)
					sAnimateBox.iX -= 5;

				if (sAnimateBox.iX < -GetWidth())
				{
					bAnimate = FALSE;
					bOpen = FALSE;
					bClose = FALSE;
					bShow = FALSE;
				}

				fProgress -= 0.05f;
				if (fProgress < 0.0f)
					fProgress = 0.0f;
			}
		}
	}

	void DropdownMenuDX9::Render(int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		int iRenderX = GetX() + iX;
		int iRenderY = GetY() + iY;
		int iRenderWidth = low(GetWidth(), iWidth);
		int iRenderHeight = low(GetHeight(), iHeight);

		if (pImageTop && pImageMiddle && pImageBottom && pImageMain && IsOpen() && vOptions.size() > 0)
		{
			Animate();

			if (vOptions.size() == 1)
				UI::ImageRenderDX9::Render(pImageMain, iRenderX + sAnimateBox.iX, iRenderY + sAnimateBox.iY, pImageMain->GetWidth(), pImageMain->GetHeight(), iSourceX, iSourceY, D3DCOLOR_ARGB((int)(float)(fProgress * 255), 255, 255, 255));
			else
			{
				UI::ImageRenderDX9::Render(pImageTop, iRenderX + sAnimateBox.iX, iRenderY + sAnimateBox.iY, iRenderWidth, iRenderHeight, iSourceX, iSourceY, D3DCOLOR_ARGB((int)(float)(fProgress * 255), 255, 255, 255));
				UI::ImageRenderDX9::Render(pImageMiddle, iRenderX + sAnimateBox.iX, iRenderY + sAnimateBox.iY + iRenderHeight, iRenderWidth, iHeightMenu - iRenderHeight + vOptions[0].pText->GetY() + 7 - pImageBottom->GetHeight(), iSourceX, iSourceY, D3DCOLOR_ARGB((int)(float)(fProgress * 255), 255, 255, 255));
				UI::ImageRenderDX9::Render(pImageBottom, iRenderX + sAnimateBox.iX, iRenderY + sAnimateBox.iY + iHeightMenu - iRenderHeight + vOptions[0].pText->GetY() + 7, iRenderWidth, iRenderHeight, iSourceX, iSourceY, D3DCOLOR_ARGB((int)(float)(fProgress * 255), 255, 255, 255));
			}

			for (auto& v : vOptions)
			{
				D3DXCOLOR c = v.pText->GetColor();
				c.a = fProgress;

				v.pText->SetColor(c);
				v.pText->Render(iRenderX + sAnimateBox.iX, iRenderY + sAnimateBox.iY, iWidth, iHeight, iSourceX, iSourceY);
			}
		}
	}

	void DropdownMenuDX9::Update(float fTime)
	{
		if (bShow && bOpen && !bClose && !bAnimate)
		{
			if (pGroup)
				if (pGroup->GetIndexObject() != GetID())
					Close();
		}
	}

	BOOL DropdownMenuDX9::OnMouseClick(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen())
			return FALSE;

		if (pcMouse->GetEvent() != ClickDownL && pcMouse->GetEvent() != ClickDownR)
			return FALSE;

		int iRenderX = GetX() + iX;
		int iRenderY = GetY() + iY;
		int iRenderWidth = low(GetWidth(), iWidth);
		int iRenderHeight = low(GetHeight(), iHeight);

		for (auto& v : vOptions)
		{
			if (v.pText->OnMouseClick(pcMouse, iRenderX, iRenderY, iWidth, iHeight, iSourceX, iSourceY))
			{
				iSelectedOptionID = v.pText->GetID();
				UI::EventDX9::Invoke(iEventID);
				iSelectedOptionID = -1;

				if (iEventID)
					Close();

				return TRUE;
			}
		}

		if (bShow && bOpen && !bClose && !bAnimate)
		{
			Close();
			return TRUE;
		}

		return FALSE;
	}

	void DropdownMenuDX9::OnMouseMove(CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY)
	{
		if (!IsOpen())
			return;

		int iRenderX = GetX() + iX;
		int iRenderY = GetY() + iY;
		int iRenderWidth = low(GetWidth(), iWidth);
		int iRenderHeight = low(GetHeight(), iHeight);

		for (auto& v : vOptions)
			v.pText->OnMouseMove(pcMouse, iRenderX, iRenderY, iWidth, iHeight, iSourceX, iSourceY);
	}
}