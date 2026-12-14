#include "Plant.h"
#include <iostream>
#include "GEng/Base/Meta/Meta.h"

namespace GEng
{

// ModelTrunk ////////////////////////////////////////////////////////
ValN ModelTrunk::nSgmLen = 30;
ValN ModelTrunk::nSgmD = nSgmLen * pi;
const size_t iModifTaper = 0; // Позиция Modifs::Taper.
const size_t iModifSpline = 1; // Позиция Modifs::Spline.
const Val dMin = 0.005; // Диаметр кончика, м.
const Val dBaseMin = dMin * 1.01; // Минимальный диаметр основания (на 1% больше кончика), м.
ModelTrunk::ModelTrunk(const vector<Pos>& aKey, Val kD) :
	kD(kD)
{
	modif.Make<Modifs::Taper>(1); // Соответствует iModifTaper. Коэффициент задаётся в Update.
	modif.Make<Modifs::Spline>(aKey); // Соответствует iModifSpline.
	Update();
}
void ModelTrunk::Update()
{
	// Расчёт данных.
	len = GetSpline().GetLen();
	d = kD * len;
	if (d < dBaseMin) d = dBaseMin;
	sgmL = len * nSgmLen;
	sgmC = d * nSgmD;
	if (sgmC < 3) sgmC = 3;

	// Заострение до диаметра кончика.
	GetTaper().taper = dMin / d;

	if (logLvl >= LogDebug)
		std::cout	<< "ModelTrunk::Update:"
					<< " len = " << len
					<< ", d = " << d
					<< ", sgmL = " << sgmL
					<< ", sgmC = " << sgmC
					<< std::endl;

	// Построение.
	ModelCylinder::Update();
}
SplineCalc& ModelTrunk::GetSpline()
{
	Modifs::Spline* s = dynamic_cast<Modifs::Spline*>( modif[iModifSpline] );
	assert(s);
	return s->spline;
}
Modifs::Taper& ModelTrunk::GetTaper()
{
	Modifs::Taper* t = dynamic_cast<Modifs::Taper*>( modif[iModifTaper] );
	assert(t);
	return *t;
}
Val ModelTrunk::GetD(Val pos) const
{
	return ModelCylinder::GetD(pos, iModifTaper);
}
// ModelTree /////////////////////////////////////////////////////////

}
