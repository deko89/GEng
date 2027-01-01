#include "Shapes.h"
#include <type_traits>
#include <algorithm>
#include "imgui.h"

const ImGuiDataType ValIdImGui	= ImGuiDataType_Float;	///< Код типа Val (для ImGui).
const ImGuiDataType ValNIdImGui	= ImGuiDataType_U32;	///< Код типа ValN (для ImGui).
const ImGuiDataType ValIIdImGui	= ImGuiDataType_S32;	///< Код типа ValI (для ImGui).

namespace GEng
{

ImDrawList* gDrawL;
/// Позиция начала View (0,0 - с учётом полей и т.п.). Глобальные координаты.
Vec2 gViewBegPos;

/// Координаты из логических в глобальные.
Vec2 ToGlobC(const Vec2& p)
{
	return gViewBegPos + p;
}

// SameLine //////////////////////////////////////////////////////////
void SameLine::Draw() const
{
	ImGui::SameLine();
}
// Separator /////////////////////////////////////////////////////////
void Separator::Draw() const
{
	ImGui::Separator();
}
// Line //////////////////////////////////////////////////////////////
void Line::Draw() const
{
	gDrawL->AddLine(ToGlobC(a), ToGlobC(b), c, w);
}
// ShPath ////////////////////////////////////////////////////////////
void ShPath::Draw() const
{
	using namespace Svg;
	auto Draw = [this](int flag = 0)
	{	if (style.col)
		{	gDrawL->PathFillConvex(style.col);
		} else
			gDrawL->PathStroke(style.colStroke, flag, style.w);
	};
	for (size_t pos = 0; pos < aCmd.size();)
	{	CmdType type = aCmd.Read<CmdType>(pos);
		switch (type)
		{
			case CmdType::cmdM:
			{	Draw();
				CmdM& c = aCmd.Read<CmdM>(pos);
				gDrawL->PathLineTo( ToGlobC(c.p) );
			}	break;
			case CmdType::cmdL:
			{	CmdL& c = aCmd.Read<CmdL>(pos);
				gDrawL->PathLineTo( ToGlobC(c.p) );
			}	break;
			case CmdType::cmdC:
			{	CmdC& c = aCmd.Read<CmdC>(pos);
				gDrawL->PathBezierCubicCurveTo( ToGlobC(c.a),
												ToGlobC(c.b),
												ToGlobC(c.c) );
			}	break;
			case CmdType::cmdZ:
			{	Draw(ImDrawFlags_Closed);
			}	break;
		}
	}
	Draw();
}
// Menu //////////////////////////////////////////////////////////////
void Menu::Draw() const
{	if ( ImGui::BeginMenuBar() )
    {	for (const Fold& f : aFold)
			f.Draw();
        ImGui::EndMenuBar();
    }
}
void Menu::Fold::Draw() const
{	if ( ImGui::BeginMenu( name.c_str() ) )
    {	for (const auto& v : aItem)
		{	if ( std::holds_alternative<Separator>(v) )
			{	ImGui::Separator();
			} else if ( std::holds_alternative<Item>(v) )
			{	const Item& i = std::get<Item>(v);
				if ( ImGui::MenuItem( i.name.c_str(), i.key.c_str(), false, i.enable) )
				{	if (i.action)
						i.action();
				}
			} else
			{	const Fold& f = std::get<Fold>(v);
				f.Draw();
			}
		}
        ImGui::EndMenu();
    }
}
// TextBox ///////////////////////////////////////////////////////////
void TextBox::Draw() const
{
	ImGui::Text( "%s", text.c_str() );
}
// NumBox ////////////////////////////////////////////////////////////
template<typename T>
NumBoxT<T>::NumBoxT(T& num, StrR text) :
	num(num), text(text)
{}
template<typename T>
void NumBoxT<T>::Draw() const
{
	ImGuiDataType id;
	T step, stepFast;
	if constexpr (std::is_floating_point_v<T>)
	{	id = ValIdImGui;
		step = 0.1;
		stepFast = 10;
	} else
	{	id = std::is_signed_v<T> ? ValIIdImGui : ValNIdImGui;
		step = 1;
		stepFast = 10;
	}
	ImGui::PushID(this);
	ImGui::InputScalar(text.c_str(), id, &num, &step, &stepFast);
	ImGui::PopID();
}
template class NumBoxT<Val>;
template class NumBoxT<ValN>;
template class NumBoxT<ValI>;
// ValApproxBox //////////////////////////////////////////////////////
ValApproxBox::ValApproxBox(ValApprox& v, StrR text, bool positive) :
	v(v), text(text), positive(positive)
{}
void ValApproxBox::Draw() const
{
	const Val step = 0.1, stepFast = 10;
	const float t = ImGui::CalcTextSize("±").x;
	const float sp = ImGui::GetStyle().ItemSpacing.x;
	const float rest = ImGui::CalcItemWidth() - t - 2 * sp;
	const float w1 = std::trunc(rest / 2);
	const float w2 = rest - w1;
	ImGui::PushID(this);
	ImGui::SetNextItemWidth(w1);
	ImGui::InputScalar("##val", ValIdImGui, &v.val, &step, &stepFast);
	ImGui::SameLine();
	ImGui::TextUnformatted("±");
	ImGui::SameLine();
	ImGui::SetNextItemWidth(w2);
	ImGui::InputScalar("##spread", ValIdImGui, &v.spread, &step, &stepFast);
	ImGui::SameLine();
	ImGui::TextUnformatted(text.c_str());
	ImGui::PopID();
	if (v.spread < 0)
		v.spread = 0;
	if (positive && v.val < v.spread)
		v.val = v.spread;
}
// ValApproxRow //////////////////////////////////////////////////////
ValApproxRow::ValApproxRow(ValApprox* a, size_t n) :
	a(a), n(n)
{}
void ValApproxRow::Draw() const
{
	for (size_t i = 0; i < n; ++i)
	{	if (i)
			ImGui::SameLine(0, space);
		ImGui::AlignTextToFramePadding();
		ImGui::Text("%zu", i + 1);
		ImGui::SameLine(0, 0);
		if (w > 0)
			ImGui::SetNextItemWidth(w);
		ImGui::PushID((int)i);
		ImGui::DragScalarN("", ValIdImGui, &a[i].val, 2, step, &min, &max, "%.1f");
		ImGui::PopID();
		if (a[i].spread < 0)
			a[i].spread = 0;
		a[i].val = std::clamp(a[i].val, min + a[i].spread, max - a[i].spread);
	}
}
// Button ////////////////////////////////////////////////////////////
void Button::Draw() const
{
	if ( ImGui::Button( text.c_str() ) )
		action();
}
// Shapes ////////////////////////////////////////////////////////////
void Shapes::LoadSvg(FilePath path)
{
	using namespace Svg;
	auto ReadShape = [this](const ShapeData& d)
	{	switch ( d.vShape.index() )
		{
			case stLine:
			{
				//Add( new Line(d.a, d.b, d.style.w, d.style.colStroke) );
			}	break;
			case stPath:
			{
				ShPath* p = new ShPath;
				p->ShapePath::operator=( std::get<ShapePath>(d.vShape) );
				p->style = d.style;
				Add(p);
			}	break;
		}
	};
	SvgRead(path, ReadShape);
}
void Shapes::Draw() const
{
	gDrawL = ImGui::GetWindowDrawList();
	gViewBegPos = ImGui::GetCursorScreenPos();
	for (Shape* s : *this)
		s->Draw();
}
// PanelCollaps //////////////////////////////////////////////////////
void PanelCollaps::Draw() const
{
	if ( ImGui::CollapsingHeader( name.c_str() ) )
		shapes.Draw();
}
// Form //////////////////////////////////////////////////////////////
void Form::Draw() const
{
	ImGui::Begin(name.c_str(), NULL,
		ImGuiWindowFlags_AlwaysAutoResize |
		ImGuiWindowFlags_NoFocusOnAppearing |
		0);
	shapes.Draw();
	ImGui::End();
}

}
