#ifndef Shapes_H
#define Shapes_H

#include "Std/Base.h"
#include "GEng/Base/Meta/Meta.h"
#include "Std/MassivPtr.h"
#define M_Svg_OwnTypes
namespace Svg {using namespace GEng;}
#include "Std/Media/Svg.h"

namespace GEng
{

/// Базовая 2d фигура.
class Shape
{	public:
	virtual ~Shape() {}
	virtual void Draw() const = 0;	///< Рисование.
};

/// Выравниватель - расположение элемента на той же строке.
class SameLine : public Shape
{	public:
	virtual void Draw() const override;
};

/// Разделитель.
class Separator : public Shape
{	public:
	virtual void Draw() const override;
};

/// Линия.
class Line : public Shape
{	public:
	Vec2 a, b;		///< Позиция.
	Val w;			///< Ширина.
	Color c;		///< Цвет.
	Line() {}
	Line(Vec2 a, Vec2 b, Val w, Color c) : a(a), b(b), w(w), c(c) {}
	virtual void Draw() const override;
};

/** Путь (svg).
	\details Фигура - многоугольник, полилиния, сплайн. */
class ShPath : public Shape, public Svg::ShapePath
{	public:
	Svg::ShapeStyle style;
	virtual void Draw() const override;
};

/// Текстовое поле.
class TextBox : public Shape
{	public:
	Str text;
	TextBox(StrR text) : text(text) {}
	virtual void Draw() const override;
};

/// Поле для числа.
template<typename T = Val>
class NumBoxT : public Shape
{	public:
	T& num;		///< Значение.
	Str text;	///< Подпись.
	NumBoxT(T& num, StrR text);
	virtual void Draw() const override;
};

using NumBox  = NumBoxT<Val>;	///< Поле для Val.
using NumNBox = NumBoxT<ValN>;	///< Поле для ValN.
using NumIBox = NumBoxT<ValI>;	///< Поле для ValI.

/// Поле для ValApprox.
class ValApproxBox : public Shape
{	public:
	ValApprox& v;
	Str text;
	bool positive = 0;	///< Только положительное число.
	ValApproxBox(ValApprox& v, StrR text, bool positive = 0);
	virtual void Draw() const override;
};

/// Ряд полей ValApprox в одну строку.
class ValApproxRow : public Shape
{	public:
	ValApprox* a;		///< Массив значений.
	size_t n;			///< Количество.
	Val min = -vInf;	///< Минимум диапазона (с учётом разброса).
	Val max =  vInf;	///< Максимум диапазона (с учётом разброса).
	Val step = 0.1;		///< Шаг изменения значения.
	Val w = 0;			///< Ширина поля; 0 - по умолчанию.
	Val space = -1;		///< Пробел между полями; -1 - по умолчанию.
	ValApproxRow(ValApprox* a, size_t n);
	virtual void Draw() const override;
};

/// Кнопка.
class Button : public Shape
{	public:
	Str text;
	std::function<void()> action;	///< Действие при нажатии.
	Button(StrR text) : text(text) {}
	virtual void Draw() const override;
};

/// Меню.
class Menu : public Shape
{	public:
	struct Separator {};
	struct Item
	{	Str name;						///< Имя.
		//Str desc;						///< Описание.
		Str key;						///< Горячая клавиша.
		bool enable = true;
		std::function<void()> action;	///< Действие при нажатии.
	};
	struct Fold
	{	Str name;
		std::vector< std::variant<Separator, Item, Fold> > aItem;
		Fold(StrR name) : name(name) {}
		Fold& AddFold(StrR name)
		{	auto& v = aItem.emplace_back(std::in_place_type<Menu::Fold>, name);
			return std::get<Menu::Fold>(v);
		}
		void Draw() const;
	};
	Fold& Add(StrR name) {return aFold.emplace_back(name);}
	virtual void Draw() const override;
private:
	std::vector<Fold> aFold;
};

/// 2д фигуры.
class Shapes : public MassivPtr<Shape>
{	public:
	typedef MassivPtr<Shape> Base;
	void LoadSvg(FilePath path); ///< Загрузить из svg файла.
	void Draw() const;
};

/// Сворачиваемая панель.
class PanelCollaps : public Shape
{	public:
	Str name;
	Shapes shapes;
	PanelCollaps(StrR name) : name(name) {}
	void Draw() const override;
};

/// Форма/окно.
class Form : public Shape
{	public:
	Str name;							///< Имя.
	Shapes shapes;
	Form(StrR name) : name(name) {}
	void Draw() const override;
};

}

#endif
