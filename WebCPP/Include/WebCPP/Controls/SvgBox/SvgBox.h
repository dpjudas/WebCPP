#pragma once

#include "../../Core/View.h"

namespace web
{
	class SvgElement : public Element
	{
	public:
		SvgElement(JSValue handle) : Element(handle) {}
		SvgElement(std::string elementType) : Element(xmlns, elementType) {}

		void clear();
		void addElement(std::string tag, std::map<std::string, std::string> attributes);
		void addElement(std::string tag, std::string text, std::map<std::string, std::string> attributes);

		using Element::appendChild;

		template<typename T>
		std::shared_ptr<T> appendChild()
		{
			auto element = std::make_shared<T>();
			appendChild(element.get());
			return element;
		}

	private:
		JSValue createElement(std::string tag, std::map<std::string, std::string> attributes);
		JSValue createElement(std::string tag, std::string text, std::map<std::string, std::string> attributes);

		static const std::string xmlns;
	};

	class SvgBox : public View
	{
	public:
		SvgBox();

		void setViewbox(double x, double y, double width, double height);
		SvgElement* documentElement() const { return static_cast<SvgElement*>(element.get()); }
	};

	enum class SvgFillRule
	{
		nonzero,
		evenodd
	};

	class SvgAnchor : public SvgElement
	{
	public:
		SvgAnchor() : SvgElement("a") {}

		void setDownload(const std::string& url) { setAttribute("download", url); }
		void setHref(const std::string& url) { setAttribute("href", url); }
		void setTarget(const std::string& target) { setAttribute("target", target); }
		void setReferrerPolicy(const std::string& policy) { setAttribute("referrerpolicy", policy); }
	};

	class SvgAnimate : public SvgElement
	{
	public:
		SvgAnimate() : SvgElement("animate") {}
	};

	class SvgAnimateMotion : public SvgElement
	{
	public:
		SvgAnimateMotion() : SvgElement("animateMotion") {}
	};

	class SvgAnimateTransform : public SvgElement
	{
	public:
		SvgAnimateTransform() : SvgElement("animateTransform") {}
	};

	class SvgCircle : public SvgElement
	{
	public:
		SvgCircle() : SvgElement("circle") {}

		void setX(const std::string& x) { setAttribute("cx", x); }
		void setX(double x) { setX(std::to_string(x)); }
		void setY(const std::string& y) { setAttribute("cy", y); }
		void setY(double y) { setY(std::to_string(y)); }
		void setRadius(const std::string& radius) { setAttribute("r", radius); }
		void setRadius(double radius) { setRadius(std::to_string(radius)); }
		void setPathLength(double length) { setAttribute("pathLength", std::to_string(length)); }

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }

		void setFill(const std::string& value) { setAttribute("fill", value); }
	};

	class SvgClipPath : public SvgElement
	{
	public:
		SvgClipPath() : SvgElement("clipPath") {}
	};

	class SvgDefs : public SvgElement
	{
	public:
		SvgDefs() : SvgElement("defs") {}
	};

	class SvgDesc : public SvgElement
	{
	public:
		SvgDesc() : SvgElement("desc") {}
	};

	class SvgEllipse : public SvgElement
	{
	public:
		SvgEllipse() : SvgElement("ellipse") {}

		void setX(const std::string& x) { setAttribute("cx", x); }
		void setX(double x) { setX(std::to_string(x)); }
		void setY(const std::string& y) { setAttribute("cy", y); }
		void setY(double y) { setY(std::to_string(y)); }
		void setRadiusX(const std::string& radius) { setAttribute("rx", radius); }
		void setRadiusX(double radius) { setRadiusX(std::to_string(radius)); }
		void setRadiusY(const std::string& radius) { setAttribute("ry", radius); }
		void setRadiusY(double radius) { setRadiusY(std::to_string(radius)); }
		void setPathLength(double length) { setAttribute("pathLength", std::to_string(length)); }

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }

		void setFill(const std::string& value) { setAttribute("fill", value); }
	};

	class SvgForeignObject : public SvgElement
	{
	public:
		SvgForeignObject() : SvgElement("foreignObject") {}
	};

	class SvgGroup : public SvgElement
	{
	public:
		SvgGroup() : SvgElement("g") {}
	};

	class SvgImage : public SvgElement
	{
	public:
		SvgImage() : SvgElement("image") {}

		void setX(const std::string& x) { setAttribute("x", x); }
		void setX(double x) { setX(std::to_string(x)); }
		void setY(const std::string& y) { setAttribute("y", y); }
		void setY(double y) { setY(std::to_string(y)); }

		void setWidth(const std::string& width) { setAttribute("width", width); }
		void setWidth(double width) { setWidth(std::to_string(width)); }
		void setHeight(const std::string& height) { setAttribute("height", height); }
		void setHeight(double height) { setHeight(std::to_string(height)); }

		void setHref(const std::string& url) { setAttribute("href", url); }
		void setPreserveAspectRatio(const std::string& value) { setAttribute("preserveAspectRatio", value); }
		void setCrossOrigin(const std::string& value) { setAttribute("crossorigin", value); }
		void setDecoding(const std::string& value) { setAttribute("decoding", value); }
	};

	class SvgLine : public SvgElement
	{
	public:
		SvgLine() : SvgElement("line") {}

		void setX1(const std::string& x) { setAttribute("x1", x); }
		void setX1(double x) { setX1(std::to_string(x)); }
		void setX2(const std::string& x) { setAttribute("x2", x); }
		void setX2(double x) { setX2(std::to_string(x)); }
		void setY1(const std::string& y) { setAttribute("y1", y); }
		void setY1(double y) { setY1(std::to_string(y)); }
		void setY2(const std::string& y) { setAttribute("y2", y); }
		void setY2(double y) { setY2(std::to_string(y)); }
		void setPathLength(double length) { setAttribute("pathLength", std::to_string(length)); }

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }
	};

	class SvgLinearGradient : public SvgElement
	{
	public:
		SvgLinearGradient() : SvgElement("linearGradient") {}
	};

	class SvgMarker : public SvgElement
	{
	public:
		SvgMarker() : SvgElement("marker") {}
	};

	class SvgMask : public SvgElement
	{
	public:
		SvgMask() : SvgElement("mask") {}
	};

	class SvgMotionPath : public SvgElement
	{
	public:
		SvgMotionPath() : SvgElement("mpath") {}
	};

	class SvgPath : public SvgElement
	{
	public:
		SvgPath() : SvgElement("path") {}

		void setData(const std::string& d) { setAttribute("d", d); }
		void setPathLength(double length) { setAttribute("pathLength", std::to_string(length)); }

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }

		void setFill(const std::string& value) { setAttribute("fill", value); }
		void setFillRule(SvgFillRule rule) { setAttribute("fill-rule", rule == SvgFillRule::evenodd ? "evenodd" : "nonzero"); }
	};

	class SvgPattern : public SvgElement
	{
	public:
		SvgPattern() : SvgElement("pattern") {}
	};

	class SvgPolygon : public SvgElement
	{
	public:
		SvgPolygon() : SvgElement("polygon") {}

		void setPoints(const std::string& points) { setAttribute("points", points); }
		void setPathLength(double length) { setAttribute("pathLength", std::to_string(length)); }

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }

		void setFill(const std::string& value) { setAttribute("fill", value); }
		void setFillRule(SvgFillRule rule) { setAttribute("fill-rule", rule == SvgFillRule::evenodd ? "evenodd" : "nonzero"); }
	};

	class SvgPolyline : public SvgElement
	{
	public:
		SvgPolyline() : SvgElement("polyline") {}

		void setPoints(const std::string& points) { setAttribute("points", points); }
		void setPathLength(double length) { setAttribute("pathLength", std::to_string(length)); }

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }

		void setFill(const std::string& value) { setAttribute("fill", value); }
		void setFillRule(SvgFillRule rule) { setAttribute("fill-rule", rule == SvgFillRule::evenodd ? "evenodd" : "nonzero"); }
	};

	class SvgRadialGradient : public SvgElement
	{
	public:
		SvgRadialGradient() : SvgElement("radialGradient") {}
	};

	class SvgRect : public SvgElement
	{
	public:
		SvgRect() : SvgElement("rect") {}

		void setX(const std::string& x) { setAttribute("x", x); }
		void setX(double x) { setX(std::to_string(x)); }
		void setY(const std::string& y) { setAttribute("y", y); }
		void setY(double y) { setY(std::to_string(y)); }

		void setWidth(const std::string& width) { setAttribute("width", width); }
		void setWidth(double width) { setWidth(std::to_string(width)); }
		void setHeight(const std::string& height) { setAttribute("height", height); }
		void setHeight(double height) { setHeight(std::to_string(height)); }

		void setCornerRadiusX(const std::string& x) { setAttribute("rx", x); }
		void setCornerRadiusX(double x) { setCornerRadiusX(std::to_string(x)); }
		void setCornerRadiusY(const std::string& y) { setAttribute("ry", y); }
		void setCornerRadiusY(double y) { setCornerRadiusY(std::to_string(y)); }

		void setPathLength(double length) { setAttribute("pathLength", std::to_string(length)); }

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }

		void setFill(const std::string& value) { setAttribute("fill", value); }
	};

	class SvgSet : public SvgElement
	{
	public:
		SvgSet() : SvgElement("set") {}
	};

	class SvgStop : public SvgElement
	{
	public:
		SvgStop() : SvgElement("stop") {}
	};

	class SvgSymbol : public SvgElement
	{
	public:
		SvgSymbol() : SvgElement("symbol") {}
	};

	enum class SvgLengthAdjust
	{
		spacing,
		spacingAndGlyphs
	};

	enum class SvgTextAlignment
	{
		start,
		middle,
		end
	};

	class SvgText : public SvgElement
	{
	public:
		SvgText() : SvgElement("text") {}

		void setX(const std::string& x) { setAttribute("x", x); }
		void setX(double x) { setX(std::to_string(x)); }
		void setY(const std::string& y) { setAttribute("y", y); }
		void setY(double y) { setY(std::to_string(y)); }

		void setDeltaX(const std::string& dx) { setAttribute("dx", dx); }
		void setDeltaX(double dx) { setDeltaX(std::to_string(dx)); }
		void setDeltaY(const std::string& dy) { setAttribute("dy", dy); }
		void setDeltaY(double dy) { setDeltaY(std::to_string(dy)); }

		void setRotate(const std::string& glyphRotateList) { setAttribute("rotate", glyphRotateList); }

		void setLengthAdjust(SvgLengthAdjust v) { setAttribute("textLength", v == SvgLengthAdjust::spacing ? "spacing" : "spacingAndGlyphs"); }
		void setTextLength(double length) { setAttribute("textLength", std::to_string(length)); }

		void setText(const std::string& text) { clear(); handle.call<void>("appendChild", JSValue::global("document").call<JSValue>("createTextNode", text)); }

		void setTextAnchor(SvgTextAlignment value) { setAttribute("text-anchor", value == SvgTextAlignment::start ? "start" : (value == SvgTextAlignment::middle) ? "middle" : "end"); }
		void setAlignmentBaseline(SvgTextAlignment value) { setAttribute("alignment-baseline", value == SvgTextAlignment::start ? "start" : (value == SvgTextAlignment::middle) ? "middle" : "end"); }

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }

		void setFill(const std::string& value) { setAttribute("fill", value); }
		void setFillRule(SvgFillRule rule) { setAttribute("fill-rule", rule == SvgFillRule::evenodd ? "evenodd" : "nonzero"); }
	};

	class SvgTextPath : public SvgElement
	{
	public:
		SvgTextPath() : SvgElement("textPath") {}

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }

		void setFill(const std::string& value) { setAttribute("fill", value); }
		void setFillRule(SvgFillRule rule) { setAttribute("fill-rule", rule == SvgFillRule::evenodd ? "evenodd" : "nonzero"); }
	};

	class SvgTitle : public SvgElement
	{
	public:
		SvgTitle() : SvgElement("title") {}

		void setText(const std::string& text) { clear(); handle.call<void>("appendChild", JSValue::global("document").call<JSValue>("createTextNode", text)); }
	};

	class SvgTextSpan : public SvgElement
	{
	public:
		SvgTextSpan() : SvgElement("tspan") {}

		void setStroke(const std::string& value) { setAttribute("stroke", value); }
		void setStrokeDashArray(const std::string& value) { setAttribute("stroke-dasharray", value); }
		void setStrokeLineCap(const std::string& value) { setAttribute("stroke-linecap", value); }
		void setStrokeLineJoin(const std::string& value) { setAttribute("stroke-linejoin", value); }
		void setStrokeMiterLimit(const std::string& value) { setAttribute("stroke-miterlimit", value); }
		void setStrokeWidth(const std::string& value) { setAttribute("stroke-width", value); }
		void setStrokeWidth(double value) { setStrokeWidth(std::to_string(value)); }

		void setFill(const std::string& value) { setAttribute("fill", value); }
		void setFillRule(SvgFillRule rule) { setAttribute("fill-rule", rule == SvgFillRule::evenodd ? "evenodd" : "nonzero"); }
	};

	class SvgUse : public SvgElement
	{
	public:
		SvgUse() : SvgElement("use") {}
	};
}
