#ifndef META_H
#define META_H

/** \file
	\brief Абстрактные типы и данные.
	Обобщение типов, переменных и т.д. для разных платформ.
*/

#define _USE_MATH_DEFINES

#include <ostream>
#include <chrono>
#include <cassert>

#ifdef __WINDOWS__
	#include "Galogen/gl.h"
#endif

#if defined(IMGUI_IMPL_OPENGL_ES2)
	#include <SDL_opengles2.h>
#else
	#define GL_GLEXT_PROTOTYPES
	#include <SDL_opengl.h>
	#include "SDL_opengl_glext.h"
#endif

#include "glm/glm.hpp"
#include "pugixml/src/pugixml.hpp"
#include "Std/Base.h"

namespace GEng
{

using namespace std::chrono;

// Системные константы.
#ifdef __linux__
	const char* const cPathFont = "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf";
#elif __WINDOWS__
	const char* const cPathFont = "C:\\Windows\\Fonts\\Arial.ttf";
#elif __EMSCRIPTEN__
	const char* const cPathFont = "fonts/DroidSans.ttf";
#endif

enum LogLvl : uint8_t {Log0, LogMin, LogStd, LogDebug, LogMax};
const LogLvl logLvl = LogStd;

// Простейшие типы.
typedef GLfloat         Val;            ///< Число.
typedef GLint           ValI;           ///< Целое число.
typedef GLuint          ValN;           ///< Натуральное число 0, 1, 2...
typedef GLsizei         Size;           ///< Тип размеров в памяти (массивов). //GLsizeiptr
typedef GLushort        Ind;            ///< Тип индексов вершин (номеров).
typedef const GLchar*   StrCG;          ///< Строка (для видеокарты).
typedef time_point<system_clock> Time;  ///< Время.

// Специализированные типы.
typedef GLuint		SlotMemG;			///< Слот глобальной памяти (uniform bufer).
const GLenum ValId = GL_FLOAT;			///< Код типа чисел (для команд рисования).
// Есть ещё: ValIdImGui, ValNIdImGui, ValIIdImGui.
const GLenum IndId = GL_UNSIGNED_SHORT;	///< Код типа индексов вершин (для команд рисования).

// Общие типы.
/// Относительное число (доля).
struct Ratio
{
	Val r = 0;	///< Доля.
	Ratio() = default;
	explicit Ratio(Val r) : r(r) {}
	operator Val() const {return r;}
};

/// Примерное число (с разбросом).
struct ValApprox
{
	Val val = 0;		///< Значение.
	Val spread = 0;		///< Абсолютный разброс (полуширина).
	ValApprox() = default;
	/// Конструктор с абсолютным разбросом.
	ValApprox(Val v, Val spread) : val(v), spread(spread) {assert(spread >= 0);}
	/// Конструктор с относительным разбросом: spread = |val * r|.
	ValApprox(Val v, Ratio r) : val(v), spread(std::fabs(v * r.r)) {}
	/// Случайное число в диапазоне val ± spread.
	template<typename Gen>
	Val RandomVal(Gen& gen) const;
};

/// Цвет.
struct Color
{
	union
	{
		struct {uint8_t r, g, b, a;};
		uint8_t m[4];
		uint32_t col;
	};
	Color() {}
	Color(uint32_t c) : col(c) {}
	operator uint32_t() const {return col;}
};

// Простые 2d типы.
typedef glm::vec<2, ValI> Vec2I;	///< Вектор 2d целочисленный.
typedef glm::vec<2, ValN> Vec2N;
typedef glm::vec2 Vec2;		///< Вектор с 2 числами.

	/// Луч.
struct Ray2
{	Vec2 pos, dir; ///< Позиция начала. Направление.
};

	/// Прямоугольник.
template<typename T>
struct RectT
{	union
	{	struct {T x, y, w, h;}; ///< Позиция, ширина, высота.
		struct {glm::vec<2, T> pos, size;};
	};
};

using RectI = RectT<ValI>;
using Rect = RectT<Val>;

	/// Координата текстуры.
struct PosTex
{	Val u, v;
};

	/// Прямоугольник заданный 2-мя позициями.
struct Rect2
{	Vec2 a, b; ///< Позиция начального и конечного угла.
	bool IsIntersect(Ray2 ray) const; ///< Пересекает ли луч.
};

// Простые 3d типы.
typedef glm::vec3 Pos;		///< Позиция.
typedef glm::vec3 Angle;	///< Угол (по локальным осям объекта yaw, pitch, roll).
typedef glm::vec3 Scale;	///< Масштаб.
typedef glm::vec3 Vec3;		///< Вектор с 3 числами.
typedef glm::vec4 Vec4;		///< Вектор с 4 числами.
typedef glm::mat3 Mat3;		///< Матрица 3х3.
typedef glm::mat4 Mat4;		///< Матрица 4х4.
typedef glm::vec3::length_type OsType;	///< Тип индекса оси (X, Y, Z).

/// Ориентация.
struct Orientation
{	Vec3 dir;	///< Направление (x, касательная).
	Vec3 left;	///< Влево (y, бинормаль).
	Vec3 up;	///< Вверх (z, нормаль).
	void Rotate(Val angle, Vec3 axis);	///< Поворот вокруг произвольной оси.
	void Yaw(Val angle);	///< Поворот влево/вправо (вращение вокруг оси up).
	void Pitch(Val angle);	///< Наклон вниз/вверх (вращение вокруг оси left).
	/// @brief Установка тангажа (dir под углом angle над плоскостью xy).
	/// @param[in] angle - угол в радианах.
	void SetPitch(Val angle);
};

std::ostream& operator<<(std::ostream& os, const Vec2& v);
std::ostream& operator<<(std::ostream& os, const Vec3& v);
std::ostream& operator<<(std::ostream& os, const Vec4& v);
std::ostream& operator<<(std::ostream& os, const Mat4& m);

// Файлы.
using FileNode = pugi::xml_node;
void Save(const Vec3& v, FileNode n);
template<typename T>	T Load(const FileNode n) {return T();}
template<>				Vec3 Load(const FileNode n);

// Константы.
static_assert(std::numeric_limits<Val>::has_quiet_NaN);
static_assert(std::numeric_limits<Val>::has_infinity);
constexpr Val vNaN = std::numeric_limits<Val>::quiet_NaN();
constexpr Val vInf = std::numeric_limits<Val>::infinity();
constexpr Val pi = (Val) M_PI, pi2 = (Val) M_PI_2, pi4 = (Val) M_PI_4;
	/// Порог погрешности. После него вычисления не устойчивы, поэтому = 0.
constexpr float epsBase = 1e-6f;

// Оси.
enum Os : OsType {osX, osY, osZ};

/// Считается 0 в пределах погрешности.
inline bool IsApproxZero(Val x)
{	return std::fabs(x) < epsBase;
}
inline bool IsApproxZero(Vec2 v)
{	return IsApproxZero(v.x) && IsApproxZero(v.y);
}
inline bool IsApproxZero(Vec3 v)
{	return IsApproxZero(v.x) && IsApproxZero(v.y) && IsApproxZero(v.z);
}
inline bool IsApproxZero(Vec4 v)
{	return	IsApproxZero(v.x) && IsApproxZero(v.y) &&
			IsApproxZero(v.z) && IsApproxZero(v.w);
}

enum class PolygonMode {Point, Line, Fill};
void SetPolygonMode(PolygonMode mode);

// Функции glm.
//#include "glm/geometric.hpp"
//	glm::length(Vec v) ///< Длина вектора.
//	glm::distance(Vec v0, Vec v1) ///< length(v1 - v0).
//	normalize(vec)	///< Нормализация вектора (то же направление, длина 1).
//	float f = glm::dot(v1, v2);		///< Скалярное произведение.
//	vec3  v = glm::cross(v1, v2);	///< Векторное произведение
//#include "glm/gtx/rotate_vector.hpp"
//	glm::rotate(Vec v, angle) ///< Вращение вектора.
//#include "glm/trigonometric.hpp"
//	glm::radians(Val) ///< Преобразование градусов в радианы.
//	glm::degrees(Val) ///< Преобразование радиан в градусы.

static_assert( sizeof(Val) == 4, "" );
static_assert( sizeof(PosTex) == 8, "" );

}

#endif
