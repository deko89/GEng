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

/// Параметры веток.
struct BranchPar
{
	ValApprox start{15, 5};			///< Начало подветок, % длины.
	ValApprox step;					///< Шаг между подветками, % длины.
	void CreateUI(Shapes& shapes);
};

/// Параметры ствола.
struct TrunkPar
{
	ValApprox bendAmp;				///< Амплитуда изгиба, % длины.
	ValApprox bendRate;				///< Частота изгиба, вершин на 1 м.
	BranchPar branch;				///< Параметры веток.
	void CreateUI(Shapes& shapes);
};

class TreeGen
{	public:
	static constexpr Val spreadBase = 0.3;
	static constexpr Val minDiameterBranch = 0.005;					///< Минимальный диаметр веток, м.
	static constexpr Val minDiameterBranchStart = 0.010;			///< Минимальный диаметр для начала подветок, м.
	static constexpr size_t lvlCount = 6;							///< Количество уровней веток.
	ValApprox treeH{10, Ratio{0.15}};								///< Высота дерева, м.
	std::array<TrunkPar, lvlCount> aTrunkPar						///< Параметры веток по уровням.
	{{
		{.bendAmp{1.0, 0.3}, .bendRate{1.0, 0.3}, .branch{.step{7, 3}}},
		{.bendAmp{1.3, 0.4}, .bendRate{1.3, 0.4}, .branch{.step{12, 5}}},
		{.bendAmp{1.7, 0.5}, .bendRate{1.7, 0.5}, .branch{.step{20, 10}}},
		{.bendAmp{2.1, 0.6}, .bendRate{2.1, 0.6}, .branch{.step{25, 10}}},
		{.bendAmp{2.7, 0.7}, .bendRate{2.7, 0.7}, .branch{.step{30, 15}}},
		{.bendAmp{3.3, 0.8}, .bendRate{3.3, 0.8}},
	}};
	ValApprox branchAngle{21, 21};									///< Наклон ветки (вниз/вверх), °.
	ValApprox branchDeviationAngle{35, 19};							///< Отклонение подветки от родителя, °.
	ValApprox branchKD{ModelTrunk::kDDefault, Ratio{0.1}};			///< Коэффициент диаметра ветки на 1 м длины.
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
	///	@param[in] kD - коэффициент диаметра на 1 м длины.
	///	@param[in] lvl - уровень ветвления (0 ствол, lvlCount - 1 последний).
	void MakeBranch(Pos pos, const Orientation& orient, Val len, Val kD, size_t lvl = 0);
};

TreeGen& GetTreeGen();

}

#endif
