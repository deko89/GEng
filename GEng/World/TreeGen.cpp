#include "TreeGen.h"
#include <iostream>
#include <format>
#include <algorithm>
#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/rotate_vector.hpp"
#include "GEng/View/Wnd/Dialog/DlgFile.h"
#include "GEng/GEng.h"

namespace GEng
{

// BranchPar /////////////////////////////////////////////////////////
void BranchPar::CreateUI(Shapes& shapes)
{
	shapes.Make<ValApproxBox>(start,	_("Начало веток, % длины"), true);
}
// TrunkPar //////////////////////////////////////////////////////////
void TrunkPar::CreateUI(Shapes& shapes)
{
	shapes.Make<ValApproxBox>(bendAmp,	_("Амплитуда изгиба, % длины"), true);
	shapes.Make<ValApproxBox>(bendRate,	_("Частота изгиба, вершин на 1 м"), true);
}
// TreeGen ///////////////////////////////////////////////////////////
TreeGen treeGen;
TreeGen& GetTreeGen() {return treeGen;}

void TreeGen::Init(Shapes& shapes)
{
	Form& form = shapes.Make<Form>(_("Параметры"));

	for (size_t lvl = 0; lvl < lvlCount; ++lvl)
	{
		std::string label = (lvl == 0) ?
			_("Ствол") :
			std::format(_("Ветки {}-го уровня"), lvl);
		PanelCollaps& panTrunk = form.shapes.Make<PanelCollaps>(label);
		TrunkPar& param = aTrunkPar[lvl];
		param.CreateUI(panTrunk.shapes);
		if (lvl < lvlCount - 1)
			param.branch.CreateUI(panTrunk.shapes);
	}

	form.shapes.Make<ValApproxBox>(
		treeH,
		_("Высота дерева, м"),
		true);

	form.shapes.Make<TextBox>(
		_("Шаг между ветками и разброс (по уровням), %"));

	ValApproxRow& row = form.shapes.Make<ValApproxRow>(
		branchStep.data(),
		branchStep.size());
	row.w = 90;
	row.space = 10;
	row.min = 1;
	row.max = 100;

	form.shapes.Make<ValApproxBox>(
		branchAngle,
		_("Наклон ветки (вниз/вверх), °"),
		false);

	form.shapes.Make<ValApproxBox>(
		branchDeviationAngle,
		_("Отклонение ветки от родителя, °"),
		true);

	form.shapes.Make<ValApproxBox>(
		branchKD,
		_("Диаметр ветки на 1 м длины, м"),
		true);

	form.shapes.Make<NumNBox>(
		seed,
		_("Зерно/ключ генерации (seed)"));

	Button& btn = form.shapes.Make<Button>(_("Создать"));
	btn.action = [this]() {Generate();};
}

void TreeGen::Load()
{
	DlgFile d{.path = path, .filter = "xml"};
	if ( d.Open() )
		Load(d.path);
}

void TreeGen::Load(const std::filesystem::path& path)
{	using namespace pugi;
    xml_document doc;
    xml_parse_result result = doc.load_file( path.c_str() );
    if (!result)
    {	std::cerr << "No load file " << path << std::endl;
        return;
    }
	this->path = path;
}

void TreeGen::Save()
{	using namespace pugi;
	if ( path.empty() )
	{	SaveAs();
		return;
	}
    xml_document doc;
}

void TreeGen::SaveAs()
{	DlgFile d{.path = path, .filter = "xml"};
	if ( d.Save() )
	{	path = d.path;
		Save();
	}
}

void TreeGen::Generate()
{
	gen.seed(seed);

	if (!texBark)
		texBark.Load("Res/Bark.jpg"); //tmp

	Models& models = GetEng().proj.world.models;
	models.Del(tree);
	tree = &models.Make<ModelTree>();
	tree->seed = seed;
	Orientation orient{{0,0,1}, {0,1,0}, {-1,0,0}};
	MakeBranch(Pos(0,0,0), orient, treeH.RandomVal(gen), branchKD.RandomVal(gen));
}

Menu* TreeGen::CreateMenu()
{
	Menu* menu = new Menu;
	Menu::Fold& mFile = menu->Add( _("Файл") );
	mFile.aItem.push_back( Menu::Item
	{	.name = _("Открыть"),
		.key = "Ctrl+O",
		.action = []() {GetTreeGen().Load();},
	} );
	mFile.aItem.push_back( Menu::Item
	{	.name = _("Сохранить"),
		.key = "Ctrl+S",
		.action = []() {GetTreeGen().Save();},
	} );
	mFile.aItem.push_back( Menu::Item
	{	.name = _("Сохранить как"),
		.action = []() {GetTreeGen().SaveAs();},
	} );
	mFile.aItem.push_back( Menu::Separator() );
	mFile.aItem.push_back( Menu::Item
	{	.name = _("Выход"),
		.action = []()
		{	GetEng().Exit();
		}
	} );
	Menu::Fold& mEdit = menu->Add( _("Правка") );
	mEdit.aItem.push_back( Menu::Item
	{	.name = _("Создать"),
		.action = []() {GetTreeGen().Generate();}
	} );
	return menu;
}

void TreeGen::MakeBranch(Pos pos, const Orientation& orient, Val len, Val kD, size_t lvl)
{
	constexpr size_t minKeyPointCount = 3;
	static_assert(minKeyPointCount > 1);
	constexpr Val keyPointSpreadFactor = 0.3;

	assert(lvl < lvlCount);

	const TrunkPar& param = aTrunkPar[lvl];
	Val bendAmplitude = param.bendAmp.RandomVal(gen);
	Val bendRate = param.bendRate.RandomVal(gen);

	if (logLvl >= LogDebug)
		std::cout	<< " pos: " << pos
					<< " len: " << len
					<< " bendAmplitude: " << bendAmplitude
					<< " bendRate: " << bendRate
					<< " kD: " << kD
					<< " lvl: " << lvl
					<< std::endl;
	// 1. Рассчитываем число ключевых точек на 1 метр.
	const Val keyCount1m = bendRate;

	// 2. Находим общее число точек и среднее расстояние между ними.
	size_t keyCount = len * keyCount1m;
	keyCount = std::max(keyCount, minKeyPointCount);
	Val distKey = len / keyCount;

	if (logLvl >= LogDebug)
		std::cout	<< " keyCount: " << keyCount
					<< " distKey: " << distKey
					<< std::endl;

	// 3. Создаём ключевые точки.
	vector<Pos> aKey;
	aKey.resize(keyCount);
	aKey[0] = pos;

	ValApprox distK{distKey, Ratio{keyPointSpreadFactor}};

	const Val amplitude = len * bendAmplitude / 100;
	std::uniform_real_distribution<Val> ampD(-amplitude, amplitude);

	for (size_t k = 1; k < keyCount; ++k)
	{
		pos += distK.RandomVal(gen) * orient.dir;
		const Val taper = 1 - (Val)(k - 1) / (keyCount - 2);
		aKey[k] = pos + orient.left * (ampD(gen) * taper) + orient.up * (ampD(gen) * taper);
		if (logLvl >= LogDebug)
			std::cout	<< " k: " << k
						<< " taper: " << taper
						<< " aKey[k]: " << aKey[k]
						<< std::endl;
	}

	// 4. Создание ветки.
	ModelTrunk& modTrunk = tree->GetModels().Make<ModelTrunk>(aKey, kD);
	modTrunk.SetTexture(texBark);

	// 5. Создание подветок.
	if (lvl >= lvlCount - 1)
		return;
	SplineCalc& splineTrunk = modTrunk.GetSpline();
	const Val trunkLen = modTrunk.len;

	bool even;
	Val x = trunkLen * param.branch.start.RandomVal(gen) / 100;
	while (x < trunkLen && modTrunk.GetD(x) > minDiameterBranchStart)
	{
		// Позиция и ориентация вдоль родительской ветви.
		Pos pos{x, 0, 0};
		splineTrunk.CalcPos(pos);
		Orientation orient = splineTrunk.GetOrient();

		// Направление подветки.
		const Val dev = glm::radians(branchDeviationAngle.RandomVal(gen)); // Угол отклонения.
		orient.Rotate(even? dev: -dev, Vec3(0,0,1));
		orient.SetPitch( glm::radians(branchAngle.RandomVal(gen)) );

		const Val lenChild = ValApprox((trunkLen - x) * 0.75, Ratio{0.15}).RandomVal(gen);

		MakeBranch(pos, orient, lenChild, kD, lvl + 1);

		x += trunkLen * branchStep[lvl].RandomVal(gen) / 100;
		even = !even;
	}
}

}
