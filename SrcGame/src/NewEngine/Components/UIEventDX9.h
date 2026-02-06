#pragma once

#include "UIElementDX9.h"
#include <functional>
#include <memory>

struct UIEventArgs {};

namespace UI
{
	typedef std::shared_ptr<class EventDX9> Event_ptr;
	class EventDX9 : public ElementDX9
	{
	public:
		//Constructor
		EventDX9();
		virtual ~EventDX9();

		//Setters and Getters
		void SetEventID(int iEvent);

		static int Build(std::function<void(UIEventArgs const&)> const& f);
		static void Invoke(int iHandle);

		//Events Handlers
		void OnClick(EButton eButton);

	private:
		int iEventID = 0;
	};
}