#include "Meta.h"
#include <random>
#include <glm/gtc/quaternion.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/rotate_vector.hpp"
#include <glm/gtx/quaternion.hpp>
#include "glm/gtx/string_cast.hpp"

namespace GEng
{

template<typename Gen>
Val ValApprox::RandomVal(Gen& gen) const
{
	std::uniform_real_distribution<Val> d(-spread, spread);
	return val + d(gen);
}
template Val ValApprox::RandomVal(std::mt19937&) const;

bool Rect2::IsIntersect(Ray2 ray) const
{
	// Проверка что луч может пересечь - идёт в сторону прямоугольника.
	// Луч это половинка прямой. Если прямая пересечёт, такой луч тоже.
	if (ray.pos.x < a.x && ray.dir.x <= 0 ||	// Луч слева и идёт влево?
		ray.pos.x > b.x && ray.dir.x >= 0 ||	// Луч справа и идёт вправо?
		ray.pos.y < a.y && ray.dir.y <= 0 ||	// Луч снизу и идёт вниз?
		ray.pos.y > b.y && ray.dir.y >= 0)		// Луч сверху и идёт вверх?
		return false; // Тогда не может.
	// Особый случай - вертикальный луч. Он не подходит для уравнения.
	// После проверки - если луч вертикальный, то начало луча внутри по оси X.
	if (ray.dir.x == 0) return true;
	// Горизонтальный луч. Проверка для оптимизации и избежания ошибок.
	if (ray.dir.y == 0) return true;
	// Проверка пересечения с прямой.
		// Получение коэффициента луча (угла).
	const Val r = ray.dir.y / ray.dir.x;
		// Проверка точки пересечения с левой стороной прямоугольника.
	Val yRayL = ray.pos.y + r * (a.x - ray.pos.x); // Позиция луча Y слева.
	if (a.y <= yRayL && yRayL <= b.y) return true; // Если Y в прямоугольнике.
		// Проверка точки пересечения с правой стороной прямоугольника.
	Val yRayR = ray.pos.y + r * (b.x - ray.pos.x); // Позиция луча Y справа.
	if (a.y <= yRayR && yRayR <= b.y) return true; // Если Y в прямоугольнике.
		// Проверка пересечения с нижней стороной прямоугольника.
	if (yRayL < a.y && yRayR > a.y ||
		yRayL > a.y && yRayR < a.y) return true;
		// Проверка пересечения с верхней стороной прямоугольника.
	if (yRayL < b.y && yRayR > b.y ||
		yRayL > b.y && yRayR < b.y) return true;
	return false;
}
// Orientation ///////////////////////////////////////////////////////
void Orientation::Rotate(Val angle, Vec3 axis)
{
	glm::quat q = glm::angleAxis(angle, axis);
	dir = glm::rotate(q, dir);
	left = glm::rotate(q, left);
	up = glm::rotate(q, up);
}
void Orientation::Yaw(Val angle)
{
	glm::quat q = glm::angleAxis(angle, up);
	dir = glm::rotate(q, dir);
	left = glm::rotate(q, left);
}
void Orientation::Pitch(Val angle)
{
	glm::quat q = glm::angleAxis(angle, left);
	dir = glm::rotate(q, dir);
	up = glm::rotate(q, up);
}
void Orientation::SetPitch(Val angle)
{
	// Проекция dir на плоскость xy.
	Vec3 horiz(dir.x, dir.y, 0);
	if (horiz.x == 0 && horiz.y == 0)
		horiz = Vec3(1, 0, 0);
	else
		horiz = glm::normalize(horiz);

	// Ось вращения. Перпендикулярна dir (horiz - 90°).
	Vec3 axis(horiz.y, -horiz.x, 0);

	Vec3 dirNew = glm::rotate(horiz, angle, axis);
	glm::quat q = glm::rotation(dir, dirNew);
	dir = dirNew;
	left = glm::rotate(q, left);
	up = glm::rotate(q, up);
}

std::ostream& operator<<(std::ostream& os, const Vec2& v)
{
	return os << glm::to_string(v);
}

std::ostream& operator<<(std::ostream& os, const Vec3& v)
{
	return os << glm::to_string(v); //v.x << " " << v.y << " " << v.z;
}

std::ostream& operator<<(std::ostream& os, const Vec4& v)
{
	return os << glm::to_string(v); //v.x << " " << v.y << " " << v.z << " " << v.w;
}

std::ostream& operator<<(std::ostream& os, const Mat4& m)
{
	return os << glm::to_string(m);
}

void Save(const Vec3& v, FileNode n)
{	n.append_attribute("x").set_value(v.x);
	n.append_attribute("y").set_value(v.y);
	n.append_attribute("z").set_value(v.z);
}

template <>
Vec3 Load(const FileNode n)
{	static_assert(typeid(Val) == typeid(float));
	Vec3 v;
	v.x = n.attribute("x").as_float();
	v.y = n.attribute("y").as_float();
	v.z = n.attribute("z").as_float();
	return v;
}

void SetPolygonMode(PolygonMode mode)
{
#if !defined(IMGUI_IMPL_OPENGL_ES2) && !defined(IMGUI_IMPL_OPENGL_ES3)
	GLenum m;
	switch (mode)
	{	case PolygonMode::Point:	m = GL_POINT;	break;
		case PolygonMode::Line:		m = GL_LINE;	break;
		case PolygonMode::Fill:		m = GL_FILL;	break;
	}
	glPolygonMode(GL_FRONT_AND_BACK, m);
#endif
}

}
