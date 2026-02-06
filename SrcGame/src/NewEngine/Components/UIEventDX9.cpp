
#include "UIEventDX9.h"
#include <vector>
#include <functional>
#include <algorithm>

std::vector<std::pair<std::function<void(UIEventArgs const&)>, int>> vEventsHandler;

int iEventHandlerIDS = 0;

struct CompareSecondEventHandler
{
	CompareSecondEventHandler(int val) : _valo(val) {}

	bool operator()(const std::pair<std::function<void(UIEventArgs const&)>, int>& elem) const
	{
		return _valo == elem.second;
	}

private:
	int _valo;
};

namespace UI
{
	EventDX9::EventDX9()
	{
	}

	EventDX9::~EventDX9()
	{
	}

	void EventDX9::SetEventID(int iEvent)
	{
		iEventID = iEvent;
	}

	int EventDX9::Build(std::function<void(UIEventArgs const&)> const& f)
	{
		iEventHandlerIDS++;

		vEventsHandler.push_back(std::make_pair(f, iEventHandlerIDS));

		return iEventHandlerIDS;
	}

	void EventDX9::Invoke(int iHandle)
	{
		auto it = std::find_if(vEventsHandler.begin(), vEventsHandler.end(), CompareSecondEventHandler(iHandle));

		if (it != vEventsHandler.end())
			it->first(UIEventArgs{});
	}

	void EventDX9::OnClick(EButton eButton)
	{
		if (eButton == WM_LBUTTONDOWN)
		{
		}
	}
}
