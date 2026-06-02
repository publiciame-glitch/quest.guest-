#include "Quests.h"


// ---Quests
Quests::Quests(int id, const string& title, const string& description,
	int points, const string& difficulty)
	: id(id), title(title), description(description), points(points),
	difficulty(difficulty) {}

void Quests::printBase() const {
	cout<< "Трудност: " << difficulty << endl
		<< "Точки: " << getPoints() << endl
		<< " " << description << endl;
}

//---Общностни куестове
Community::Community(int id, const string& title, const string& description,
	const string& difficulty, const string& beneficiary) : Quests(id, title,
		description, 0, difficulty), beneficiary(beneficiary) {}

void Community::displayInfo() const {
	cout << "[ОБЩНОСТНИ ЗАДАЧИ] " << title << endl
		<< " За : " << beneficiary << endl;
	printBase();
}

// Доброволчески активности - подпомагане на жителите
Volunteer::Volunteer(int id, const string& title, const string& description,
	const string& difficulty, const string& taskType, const string& beneficiary)
	: Quests(id, title, description, 0, difficulty), Community(id, title,
		description, difficulty, beneficiary),
	taskType(taskType) {}

void Volunteer::displayInfo() const {
	cout << "[ДОБРОВОЛЧЕСКИ АКТИВНОСТИ] " << title << endl
		<< "Задача: " << taskType << endl
		<< "За: " << beneficiary << endl;
	printBase();
}

//-Престой в къща или ферма
Stay::Stay(int id, const string& title, const string& description, const string& difficulty,
	const string& hostName, const string& homeType, int basePoints):Quests(id, title,
		description, 0, difficulty), Community(id, title, description, difficulty, hostName),
	homeType(homeType), basePoints(basePoints), nights(1) {}

void Stay::displayInfo() const {
	cout << "[ПРЕСТОЙ] " << title << endl
		<< "Домакин: " << beneficiary << endl
		<< "Тип:  " << homeType << endl
		<< "Нощувки: " << nights << endl;
	printBase();
}

//-Пазар и финансово подпомагане на локалните производители
Marketplace::Marketplace(int id, const string& title, const string& description,
	const string& difficulty, const string& producerName, const string& productType,
	double minAmountEu) : Quests(id, title, description, 0, difficulty),
	Community(id, title, description, difficulty, producerName),
	productType(productType), minAmountEu(minAmountEu) {}

void Marketplace::displayInfo() const {
	cout << "[МЕСТЕН ПАЗАР] " << title << endl
		<<"Производител: " << beneficiary << endl
		<<"Продукт: " << productType << endl
		<<"Мин. сума: " << fixed << setprecision(2)
		<< minAmountEu << " euro." << endl;
	printBase();
}

//--- Природни Куестове
Nature::Nature(int id, const string& title, const string& description,
	const string& difficulty, double distanceKm, const string& terrain)
	: Quests(id, title, description, 0, difficulty),
	distanceKm(distanceKm), terrain(terrain) {}

void Nature::displayInfo() const {
	cout<<"[ПРИРОДНИ ЗАДАЧИ]" << title << endl
		<<"Маршрут: " << fixed << setprecision(1) << distanceKm << " km, "
		<< terrain << endl;
	printBase();
}

Fishing::Fishing(int id, const string& title, const string& description,
	const string& difficulty, const string& waterBody, const string& fishSpecies)
	: Quests(id, title, description, 0, difficulty),
	Nature(id, title, description, difficulty, 0.0, "Water"),
	waterBody(waterBody), fishSpecies(fishSpecies) {}

void Fishing::displayInfo() const {
	cout<<"[РИБОЛОВ] " << title << endl
		<<"Водоем: " << waterBody << endl
		<<"Риба: " << fishSpecies << endl;
	printBase();
}

MountainBiking::MountainBiking(int id, const string& title, const string& description,
	const string& difficulty, double distanceKm, int elevationM, const string& routeName)
	: Quests(id, title, description, 0, difficulty),
	Nature(id, title, description, difficulty, distanceKm, "Road/Trail"),
	elevationM(elevationM), routeName(routeName) {}

void MountainBiking::displayInfo() const {
	cout<<"[ПЛАНИНСКО КОЛОЕЗДЕНЕ] " << title << endl
		<<"Маршрут/Пътека: " << routeName << endl
		<<"Дистанция: " << fixed << setprecision(1)
		<< distanceKm << " km, " << elevationM << " m изкачване" << endl;
	printBase();
}

Walking::Walking(int id, const string& title, const string& description,
	const string& difficulty, double distanceKm, const string& terrain,
	const string& trailName) : Quests(id, title, description, 0, difficulty),
	Nature(id, title, description, difficulty, distanceKm, terrain),
	trailName(trailName) {}

void Walking::displayInfo() const {
	cout<<"[ПЕШЕХОДЕН ПРЕХОД] " << title << endl
		<<"Маршрут/Пътека: " << trailName << endl
		<<"Дистанция: " << fixed << setprecision(1) << distanceKm << " km, "
		<< terrain << endl;
	printBase();
}

CaveExploration::CaveExploration(int id, const string& title, const string& description,
	const string& difficulty, double distanceKm, const string& terrain,
	const string& caveName, bool guidedOnly) : Quests(id, title, description, 0, difficulty),
	Nature(id, title, description, difficulty, distanceKm, terrain),
	caveName(caveName), guidedOnly(guidedOnly) {}

void CaveExploration::displayInfo() const {
	cout<<"[ПЕЩЕРА] " << title << endl
		<<"Пещера: " << caveName << endl
		<<"С водач: " << (guidedOnly ? "Да" : "Не") << endl
		<<"Дистанция: " << fixed << setprecision(1) << distanceKm << " km" << endl;
	printBase();
}

VisitNaturalSite::VisitNaturalSite(int id, const string& title, const string& description,
	const string& difficulty, double distanceKm, const string& terrain, const string& siteName)
	: Quests(id, title, description, 0, difficulty),
	Nature(id, title, description, difficulty, distanceKm, terrain),
	siteName(siteName) {}

void VisitNaturalSite::displayInfo() const {
	cout<<"[ПРИРОДНА ЗАБЕЛЕЖИТЕЛНОСТ] " << title << endl
		<<"Обект: " << siteName << endl
		<<"Дистанция: " << fixed << setprecision(1) << distanceKm << " km" << terrain << endl;
	printBase();
}

RockClimbing::RockClimbing(int id, const string& title, const string& description,
	const string& difficulty, double distanceKm, const string& terrain, double wallHeightM,
	const string& cragName) :Quests(id, title, description, 0, difficulty), Nature(id, title,
		description, difficulty, distanceKm, terrain), wallHeightM(wallHeightM), cragName(cragName) {}

void RockClimbing::displayInfo() const {
	cout << "[СКАЛНО КАТЕРЕНЕ] " << title << endl
		<<"Скала: " << cragName << endl
		<<"Височина: " << wallHeightM << endl
		<<"Дистанция: " << fixed << setprecision(1) << distanceKm << " km" << endl;
	printBase();
}

FossilSearching::FossilSearching(int id, const string& title, const string& description,
	const string& difficulty, double distanceKm, const string& terrain,
	const string& geologicalPeriod, const string& fossilType, const string& locationName)
	: Quests(id, title, description, 0, difficulty), Nature(id, title, description, difficulty,
		distanceKm, terrain), geologicalPeriod(geologicalPeriod), fossilType(fossilType),
	locationName(locationName) {}

void FossilSearching::displayInfo() const {
	cout<<"[ТЪРСЕНЕ НА ФОСИЛИ]" << title << endl
		<<"Геоложки период: " << geologicalPeriod << endl
		<<"Тип: " << fossilType << endl
		<<"Дистанция: " << fixed << setprecision(1) << distanceKm << " km, " << terrain << endl;
	printBase();
}

//---История и култура
HistoryAndCulture::HistoryAndCulture(int id, const string& title, const string& description,
	const string& difficulty, const string& period) : Quests(id, title, description, 0, difficulty)
	, period(period) {}

void HistoryAndCulture::displayInfo() const {
	cout << "[ИСТОРИЯ И КУЛТУРА] " << title << endl
		<< "Период: " << period << endl;
	printBase();
}

LearnACraft::LearnACraft(int id, const string& title, const string& description, const string& difficulty,
	const string& period, const string& craftName, const string& teacherName, double durationHours)
	:Quests(id, title, description, 0, difficulty), HistoryAndCulture(id, title, description, difficulty,
		period), craftName(craftName), teacherName(teacherName), durationHours(durationHours) {}

void LearnACraft::displayInfo() const {
	cout << "[УЧЕНЕ НА ЗАНАЯТ] " << title << endl
		<<"Занаят: " << craftName << endl
		<<"Традиция: " << period << endl
		<<"Майстор: " << teacherName << endl
		<<"Времетраене: " << durationHours << " ч." << endl;
	printBase();
}

VisitMuseum::VisitMuseum(int id, const string& title, const string& description, const string& difficulty,
	const string& period, const string& museumName, const string& theme):Quests(id, title, description, 0,
		difficulty), HistoryAndCulture(id, title, description, difficulty, period), museumName(museumName),
	theme(theme){}

void VisitMuseum::displayInfo() const {
	cout<<"[ПОСЕЩЕНИЕ НА МУЗЕЙ] " << title << endl
		<<"Музей: " << museumName << endl
		<<"Тематика: " << theme << endl
		<<"Период: " << period << endl;
	printBase();
}

CulturalEvent::CulturalEvent(int id, const string& title, const string& description, const string& difficulty,
	const string& period, const string& eventName, const string& eventType):Quests(id, title, description, 0,
		difficulty), HistoryAndCulture(id, title, description, difficulty, period), eventName(eventName),
	eventType(eventType){}

void CulturalEvent::displayInfo() const {
	cout<<"[ПОСЕЩЕНИЕ НА КУЛТУРНО СЪБИТИЕ] " << title << endl
		<<"Събитие: " << eventName << endl
		<<"Тип: " << eventType << endl
		<<"Период: " << period << endl;
	printBase();
}

//- Посещение на исторически обект - природно + историческо - двойно наследяване
VisitHistoricalSite::VisitHistoricalSite(int id, const string& title, const string& description, 
	const string& difficulty, double distanceKm, const string& terrain, const string& period,
	const string& siteName) : Quests(id, title, description, 0, difficulty),
	Nature(id, title, description, difficulty, distanceKm, terrain),
	HistoryAndCulture(id, title, description, difficulty, period), siteName(siteName){}

void VisitHistoricalSite::displayInfo() const {
	cout<<"[ПОСЕЩЕНИЕ НА ИСТОРИЧЕСКИ ОБЕКТ] " << title << endl
		<<"Обект: " << siteName << endl
		<<"Период: " << period << endl
		<<"Дистанция: " << fixed << setprecision(1) << distanceKm << " km, " << terrain << endl;
	printBase();
}

ReligiousSites::ReligiousSites(int id, const string& title, const string& description, const string& difficulty,
	const string& period, const string& siteName, const string& siteType):Quests(id, title, description, 0, difficulty),
	HistoryAndCulture(id, title, description, difficulty, period), siteName(siteName), siteType(siteType) {}

void ReligiousSites::displayInfo() const {
	cout<<"[ПОСЕЩЕНИЕ НА РЕЛИГИОЗЕН ОБЕКТ] " << title << endl
		<<"Обект: " << siteName << endl
		<<"Тип: " << siteType << endl
		<<"Период: " << period << endl;
	printBase();
}