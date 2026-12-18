#pragma once

#include "JSValue.h"

namespace web
{
	class Event
	{
	public:
		Event(JSValue handle);

		double clientX();
		double clientY();
		double offsetX();
		double offsetY();
		JSValue getPointerId();

		int getKeyCode();
		bool getAltKey();
		bool getCtrlKey();
		bool getMetaKey();
		bool getShiftKey();
		std::string getKey();
		int getButton();

		void stopPropagation();
		void stopImmediatePropagation();
		void preventDefault();

		JSValue pointerId() const;

		JSValue target() const;

		JSValue handle;
	};
}
