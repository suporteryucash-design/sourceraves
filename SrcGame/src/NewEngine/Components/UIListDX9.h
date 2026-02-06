#pragma once

#include "UIElementDX9.h"
#include "UIScrollDX9.h"
#include "UIColorDX9.h" 
#include "UIWindowDX9.h"
#include "Utils/Geometry.h"
#include <memory>
#include <deque>
#include <string>

namespace UI
{
	typedef std::shared_ptr<class List> List_ptr;
	class ListDX9 : public ElementDX9
	{
	public:
		//Constructor
		ListDX9();
		ListDX9(Rectangle2D rRect);
		virtual ~ListDX9();

		void Clear();
		Scroll_ptr MakeScrollBar(Rectangle2D sBox, std::string strScrollBarPath, std::string strScrollerPath);

		//Getters and Setters
		int GetCountItemsList() { return vWindows.size(); };

		int GetListWidth();
		int GetListHeight();
		int GetPaddingSeparator() { return iPaddingSeparator; }
		void SetPaddingSeparator(int i) { iPaddingSeparator = i; }

		void SetCountAxisHidden(BOOL b) { bCountAxisHidden = b; }
		void SetForceDown(BOOL b);
		void SetNoUpdatePosition(BOOL b) { bNoUpdatePosition = b; }

		void SetHorizontal(BOOL b) { bHorizontalPadding = b; };

		void SetNoClip(BOOL b) { bNoClip = b; }

		void AddWindow(Window_ptr pWindow);
		void SetScrollBar(Scroll_ptr p) { pScrollBar = p; }
		void SetScrollFirst(BOOL b) { bScrollFirst = b; }
		void SetColorBackground(ColorDX9 c) { cColorBackground = c; }

		void AddAxis(int iX, int iY);
		void SetAxis(int iX, int iY);

		//Render
		void Render(int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY);

		void Update(float fTime);

		//Events Handlers
		BOOL OnMouseClick(class CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY);
		BOOL OnMouseScroll(class CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY);
		void OnMouseMove(class CMouse* pcMouse, int iX, int iY, int iWidth, int iHeight, int iSourceX, int iSourceY);
		BOOL OnKeyChar(class CKeyboard* pcKeyboard);
		BOOL OnKeyPress(class CKeyboard* pcKeyboard);

		UI::Scroll_ptr GetScrollBar() { return pScrollBar; }

		UI::Window_ptr GetWindow(int iIDObject)
		{
			// Find object and return pointer to this
			for (UINT u = 0; u < vWindows.size(); u++)
			{
				if (vWindows[u]->GetID() == iIDObject)
				{
					return vWindows[u];
				}
			}
			return NULL;
		};

		std::deque<UI::Window_ptr>& GetWindowList() { return vWindows; }

	protected:
		std::deque<UI::Window_ptr> vWindows;

		Scroll_ptr pScrollBar;

		BOOL bHorizontalPadding = FALSE;

		int iAddAxisX = 0;
		int iAddAxisY = 0;
		int iPaddingSeparator = 0;

		BOOL bCountAxisHidden = FALSE;

	private:
		int iScroll;
		BOOL bForceDown = FALSE;

		BOOL bScrollFirst = FALSE;
		BOOL bNoClip = FALSE;

		BOOL bNoUpdatePosition = FALSE;

		ColorDX9 cColorBackground = 0;

		BOOL IsForceDown() { return ((bForceDown == TRUE) && (bHorizontalPadding == FALSE)); }
	};
}
