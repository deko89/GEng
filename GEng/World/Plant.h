#ifndef Plant_H
#define Plant_H

#include "Models.h"

namespace GEng
{

/// Модель ствола (или ветки).
class ModelTrunk : public ModelCylinder
{	public:
	static ValN	nSgmLen,	///< Число сегментов на 1 м длины.
				nSgmD;		///< Число сегментов на 1 м диаметра.
	static constexpr Val kDDefault = 0.04;	///< Коэффициент диаметра по умолчанию.
	Val kD = kDDefault;		///< Коэффициент диаметра на 1 м длины.
	/** Конструктор.
		@param[in] aKey - ключевые точки (через которые проходит).
		@param[in] kD - коэффициент диаметра на 1 м длины. */
	ModelTrunk(const vector<Pos>& aKey, Val kD = kDDefault);
	void Update(); ///< Обновить модель (применить новые данные).
	SplineCalc& GetSpline();
	Modifs::Taper& GetTaper(); ///< Получить модификатор заострения.
	Val GetD(Val pos) const; ///< Получить диаметр в позиции (по длине).
};

class ModelTree : public Model
{	public:
	Val h = 10;		///< Высота.
	Val w = 0.2;	///< Ширина.
	ValN seed = 0;	///< Зерно/ключ генерации.
	bool IsGroup() const override {return 1;}
	Models& GetModels() override {return models;}
protected:
	Models models;
	static Texture texBark;
};

}

#endif
