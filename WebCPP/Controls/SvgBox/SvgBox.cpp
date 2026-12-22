
#include "WebCPP/Controls/SvgBox/SvgBox.h"

namespace web
{
	const std::string SvgElement::xmlns = "http://www.w3.org/2000/svg";

	void SvgElement::clear()
	{
		while (true)
		{
			auto child = handle["lastChild"];
			if (child.isNull()) break;
			handle.call<void>("removeChild", child);
		}
	}

	void SvgElement::addElement(std::string tag, std::map<std::string, std::string> attributes)
	{
		handle.call<void>("appendChild", createElement(tag, attributes));
	}

	void SvgElement::addElement(std::string tag, std::string text, std::map<std::string, std::string> attributes)
	{
		handle.call<void>("appendChild", createElement(tag, text, attributes));
	}

	JSValue SvgElement::createElement(std::string tag, std::map<std::string, std::string> attributes)
	{
		auto svgelement = JSValue::global("document").call<JSValue>("createElementNS", xmlns, tag);
		for (auto& it : attributes)
		{
			svgelement.call<void>("setAttribute", it.first, it.second);
		}
		return svgelement;
	}

	JSValue SvgElement::createElement(std::string tag, std::string text, std::map<std::string, std::string> attributes)
	{
		auto document = JSValue::global("document");
		auto svgelement = document.call<JSValue>("createElementNS", xmlns, tag);
		for (auto& it : attributes)
		{
			svgelement.call<void>("setAttribute", it.first, it.second);
		}
		svgelement.call<void>("appendChild", document.call<JSValue>("createTextNode", text));
		return svgelement;
	}

	/////////////////////////////////////////////////////////////////////////////

	SvgBox::SvgBox() : View(std::make_unique<SvgElement>("svg"))
	{
		addClass("svgbox");
	}

	void SvgBox::setViewbox(double x, double y, double width, double height)
	{
		documentElement()->setAttribute("viewBox", std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(width) + " " + std::to_string(height));
	}
}
