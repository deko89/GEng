#ifndef TreeGen_H
#define TreeGen_H

#include <array>
#include <random>
#include "GEng/Base/Meta/Meta.h"
#include "GEng/World/Shapes.h"
#include "GEng/World/Plant.h"

using namespace GEng;

namespace GEng
{

class TreeGen
{	public:
	static constexpr Val spreadBase = 0.3;
	static constexpr Val minDiameterBranch = 0.005;					///< Минимальный диаметр веток, м.
	static constexpr Val minDiameterBranchStart = 0.010;			///< Минимальный диаметр для начала подветок, м.
	static constexpr size_t lvlCount = 5;							///< Количество уровней веток.
	ValApprox treeH{10, Ratio{0.15}};								///< Высота дерева, м.
	ValApprox branchStart{0.15, 0.05};								///< Начало подветок, доля длины.
	/// Шаг между подветками по уровням, доля длины.
	std::array<ValApprox, lvlCount> branchStep
	{{
		{0.1, 0.05}, {0.1, 0.05}, {0.1, 0.05}, {0.1, 0.05}, {0.1, 0.05}
	}};
	ValApprox branchAngle{pi4 * 0.5, pi4 * 0.5};					///< Наклон ветки (вниз/вверх), рад.
	ValApprox branchDeviationAngle{pi4 * 0.9, pi4 * 0.5};			///< Отклонение подветки от родителя, рад.
	ValApprox branchKD{ModelTrunk::kDDefault, Ratio{0.1}};			///< Коэффициент диаметра ветки на 1 м длины.
	Val bendAmplitude = 0.01;										///< Максимальная дистанция отклонения изгибов, доля длины.
	ValApprox branchAmplitudeMultiplier{1.35, Ratio{spreadBase}};	///< Множитель амплитуды изгиба на следующем уровне.
	Val bendRate = 1;												///< Изогнутость, число точек изгиба на 1 м длины.
	ValApprox branchBendRateMultiplier{1.35, Ratio{spreadBase}};	///< Множитель частоты изгиба на следующем уровне.
	ValN seed = 0;	///< Зерно/ключ генерации.
	static Menu* CreateMenu();
	void Init(Shapes& shapes);
	void Load();
    void Load(const std::filesystem::path& path);
    void Save();
    void SaveAs();
	void Generate(); ///< Создать дерево / куст по параметрам.
protected:
    std::filesystem::path path; ///< Путь до растения.
    ModelTree* tree = nullptr;
	Texture texBark; //tmp
    std::mt19937 gen;
	///	Создать ветку.
	///	@param[in] pos - позиция начала.
	///	@param[in] orient - ориентация.
	///	@param[in] len - длина.
	///	@param[in] bendAmplitude - максимальная дистанция отклонения изгибов, доля от длины.
	///	@param[in] bendRate - изогнутость, число ключевых точек изгиба на 1 метр.
	///	@param[in] kD - коэффициент диаметра на 1 м длины.
	///	@param[in] lvl - уровень ветвления (0 - ствол, lvlCount - последний).
	void MakeBranch(Pos pos, const Orientation& orient, Val len,
		Val bendAmplitude, Val bendRate, Val kD, size_t lvl = 0);
};

TreeGen& GetTreeGen();

}

#endif
