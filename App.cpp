#include "App.h"
#include <iostream>
#include <fstream>
#include <stdexcept>
using namespace std;

// =============================================
//  Constructor / Destructor
// =============================================
App::App() : currentUser(nullptr) {
	loadSampleData();
	loadProgress();
}

App::~App() {
	for (auto& p : sela)    delete p.second;
	for (auto& p : tourists) delete p.second;
}

// =============================================
//  loadSampleData
// =============================================
void App::loadSampleData() {

	// ===== БОЖЕНЦИ =====
	Selo* bojenci = new Selo("Боженци", "Габрово",
		"Архитектурен резерват от епохата на Възраждането — калдъръмени улички и чешми", 80);

	bojenci->addQuest(new VisitMuseum(101, "Дом-музей Дончо Попов",
		"Посетете автентична възрожденска къща-музей в центъра на Боженци.",
		"Easy", "Възраждане", "Дом-музей Дончо Попов", "Етнография и бит"));

	bojenci->addQuest(new Walking(102, "Обиколка на резервата",
		"Разходете се по калдъръмените улички и намерете всичките 10 чешми.",
		"Easy", 3.0, "village", "Боженци — резерватът"));

	bojenci->addQuest(new Stay(103, "Нощ в боженска къща",
		"Отседнете в традиционна боженска къща за гости.",
		"Easy", "Семейство Стоянови", "traditional", 40));

	bojenci->addQuest(new Volunteer(104, "Почистване на чешмите",
		"Помогнете на местните при поддръжката на старинните чешми.",
		"Easy", "cleaning", "Кметство Боженци"));

	sela[bojenci->getName()] = bojenci;

	// ===== ЛЕЩЕН =====
	Selo* leshten = new Selo("Лещен", "Благоевград",
		"Родопско селце с глинени къщи на границата между Пирин и Родопите", 120);

	leshten->addQuest(new Fishing(201, "Риболов на Канина река",
		"Опитайте риболов на пъстърва по поречието на река Канина.",
		"Medium", "Канина река", "пъстърва"));

	leshten->addQuest(new CaveExploration(202, "Пещера Ризова дупка",
		"Изследвайте пропастната пещера Ризова дупка на 8 км от Лещен.",
		"Hard", 8.0, "mountain", "Ризова дупка", true));

	leshten->addQuest(new Stay(203, "Еко къща в Лещен",
		"Нощувка в автентична еко къща в началото на селото.",
		"Easy", "Еко къща Лещен", "traditional", 40));

	leshten->addQuest(new Marketplace(204, "Билки и мед от местни",
		"Купете местен планински мед или сушени билки от местен производител.",
		"Easy", "Местни производители", "produce", 10.0));

	sela[leshten->getName()] = leshten;

	// ===== КОВАЧЕВИЦА =====
	Selo* kovachevica = new Selo("Ковачевица", "Благоевград",
		"Архитектурен резерват с каменни възрожденски къщи дълбоко в Западните Родопи", 95);

	kovachevica->addQuest(new VisitHistoricalSite(301, "Архитектурният резерват",
		"Разходете се сред каменните възрожденски къщи на архитектурния резерват.",
		"Easy", 2.0, "village", "Възраждане", "Ковачевица — резерват"));

	kovachevica->addQuest(new LearnACraft(302, "Тъкачество при баба Василка",
		"Научете традиционното родопско тъкачество при местна майсторка.",
		"Medium", "Родопски традиции", "weaving", "Баба Василка Методиева", 3.0));

	kovachevica->addQuest(new Volunteer(303, "Поддръжка на калдъръмените улички",
		"Помогнете при поддръжката на историческите калдъръмени улички.",
		"Easy", "cleaning", "Кметство Ковачевица"));

	kovachevica->addQuest(new Marketplace(304, "Домашно сирене и кашкавал",
		"Прясно домашно сирене директно от местна малка ферма.",
		"Easy", "Ферма Ковачевица", "dairy", 12.0));

	sela[kovachevica->getName()] = kovachevica;

	// ===== РИБАРИЦА =====
	Selo* ribarica = new Selo("Рибарица", "Ловеч",
		"Планински курорт в Централния Балкан край река Бели Вит — най-богат на кислород въздух", 350);

	ribarica->addQuest(new Walking(401, "Резерватът Козя стена",
		"Преход до резерват Козя стена — част от Национален парк Централен Балкан.",
		"Hard", 12.0, "mountain", "Рибарица — Козя стена"));

	ribarica->addQuest(new ReligiousSites(402, "Гложенският манастир",
		"Посетете средновековния Гложенски манастир, издигнат върху скала.",
		"Easy", "Средновековие", "Гложенски манастир Св. Георги Победоносец", "monastery"));

	ribarica->addQuest(new Stay(403, "Вила край Бели Вит",
		"Нощувка в семейна вила с чист балкански въздух край река Бели Вит.",
		"Easy", "Семейство Иванови", "traditional", 40));

	ribarica->addQuest(new Fishing(404, "Риболов на Бели Вит",
		"Река Бели Вит е известна с чистите си води и богатата пъстърва.",
		"Easy", "Бели Вит", "пъстърва"));

	sela[ribarica->getName()] = ribarica;

	// ===== ДОЛЕН =====
	Selo* dolen = new Selo("Долен", "Благоевград",
		"Родопско село — жив музей под открито небе с автентичен бит и традиции", 110);

	dolen->addQuest(new VisitMuseum(501, "Селото като жив музей",
		"Обиколете Долен — всяка улица и къща е автентичен музеен експонат.",
		"Easy", "Възраждане", "Долен — открит музей", "Архитектура и бит"));

	dolen->addQuest(new LearnACraft(502, "Дърворезба при местен майстор",
		"Научете основите на родопската дърворезба при местен майстор.",
		"Medium", "Родопски занаяти", "woodcarving", "Иван Кирилов", 2.0));

	dolen->addQuest(new Marketplace(503, "Домашно сирене от ферма",
		"Купете прясно домашно сирене директно от местна ферма.",
		"Easy", "Ферма Долен", "dairy", 12.0));

	dolen->addQuest(new Volunteer(504, "Засаждане на зеленчукова градина",
		"Помогнете на баба Мария да засади пролетната си зеленчукова градина.",
		"Easy", "planting", "Мария Петрова"));

	sela[dolen->getName()] = dolen;

	// ===== РАБИША =====
	Selo* rabisha = new Selo("Рабиша", "Видин",
		"Малко село до пещерата Магурата и Белоградчишките скали — фосили и праистория", 180);

	rabisha->addQuest(new FossilSearching(601, "Триаски фосили край Рабиша",
		"Скалите около Рабиша са образувани преди 230 млн. години — търсете вкаменелости.",
		"Medium", 4.0, "rocky", "Триас", "морски организми",
		"Варовиковите скали над Рабиша"));

	rabisha->addQuest(new CaveExploration(602, "Пещерата Магурата",
		"Изследвайте Магурата — една от най-големите пещери в България с праисторически рисунки.",
		"Medium", 2.0, "rocky", "Магурата", true));

	rabisha->addQuest(new Stay(603, "Къща за гости в Рабиша",
		"Нощувка в семейна къща с гледка към скалите.",
		"Easy", "Семейство Маринови", "traditional", 40));

	rabisha->addQuest(new Marketplace(604, "Местно вино и ракия",
		"Купете домашно вино или ракия от местен производител.",
		"Easy", "Дядо Кольо Илиев", "produce", 10.0));

	sela[rabisha->getName()] = rabisha;

	// ===== ЛАКАТНИК =====
	Selo* lakatnik = new Selo("Лакатник", "София",
		"Сред Искърското дефиле — родното място на алпинизма в България", 220);

	lakatnik->addQuest(new RockClimbing(701, "Лакатнишките скали — начинаещи",
		"Катерене по маркираните маршрути — класическото място за алпинизъм в България.",
		"Medium", 1.5, "rocky", 20.0, "Лакатнишки скали"));

	lakatnik->addQuest(new RockClimbing(702, "Лакатнишките скали — напреднали",
		"По-трудните отвеси за опитни катерачи с носталгия към началото на алпинизма.",
		"Hard", 1.5, "rocky", 50.0, "Лакатнишки скали — горен масив"));

	lakatnik->addQuest(new CaveExploration(703, "Пещерата Темната дупка",
		"Малка пещера до самия път — кратко, но впечатляващо изследване.",
		"Easy", 0.5, "rocky", "Темната дупка", false));

	lakatnik->addQuest(new Volunteer(704, "Почистване на катеренните маршрути",
		"Помогнете при поддръжката на маршрутите и пътеките около скалите.",
		"Easy", "cleaning", "Клуб по алпинизъм Лакатник"));

	sela[lakatnik->getName()] = lakatnik;
}

// =============================================
//  File I/O
// =============================================
void App::saveProgress() const {
	try {
		ofstream out("progress.txt");
		if (!out.is_open())
			throw runtime_error("Неуспешно отваряне на файла за запис.");
		out << tourists.size() << "\n";
		for (const auto& p : tourists) {
			out << p.first << "\n";
			p.second->saveToStream(out);
		}
		out.flush();
		out.close();
		cout << "[Прогресът е запазен]" << endl;
	}
	catch (const exception& e) {
		cerr << "Грешка при запис: " << e.what() << endl;
	}
}

void App::loadProgress() {
	try {
		ifstream in("progress.txt");
		if (!in.is_open()) return;

		// Четем броя туристи (първи ред), режем \r
		string countLine;
		getline(in, countLine);
		if (!countLine.empty() && countLine.back() == '\r')
			countLine.pop_back();
		if (countLine.empty()) return;
		int count = stoi(countLine);

		for (int i = 0; i < count; ++i) {
			string username;
			getline(in, username);
			if (!username.empty() && username.back() == '\r')
				username.pop_back();
			if (username.empty()) continue;

			if (!tourists.count(username))
				tourists[username] = new Tourist("", username);
			tourists[username]->loadFromStream(in);
		}
	}
	catch (const exception& e) {
		cerr << "Грешка при четене: " << e.what() << endl;
	}
}

// =============================================
//  Helpers
// =============================================
void App::printSeparator(char c, int n) const {
	cout << string(n, c) << endl;
}

Selo* App::chooseVillage() {
	// Препоръчани спрямо интересите на потребителя
	vector<Selo*> suggested, others;
	for (auto& p : sela) {
		Selo* s = p.second;
		bool matches = false;
		if (currentUser) {
			for (const auto& cat : s->getCategories())
				if (currentUser->hasInterest(cat)) { matches = true; break; }
		}
		(matches ? suggested : others).push_back(s);
	}

	cout << "\n";
	int idx = 1;
	if (!suggested.empty()) {
		cout << "*** Препоръчани за теб ***" << endl;
		for (auto* s : suggested)
			cout << "  " << idx++ << ". " << s->getName()
			<< " (" << s->getRegion() << ")" << endl;
		cout << "Останали села:" << endl;
	}
	else {
		cout << "Всички села:" << endl;
		suggested = others;
		others.clear();
	}
	for (auto* s : others)
		cout << "  " << idx++ << ". " << s->getName()
		<< " (" << s->getRegion() << ")" << endl;

	vector<Selo*> all = suggested;
	for (auto* s : others) all.push_back(s);

	cout << "  0. Назад" << endl << "Избор: ";
	int c; cin >> c; cin.ignore();
	if (c < 1 || c >(int)all.size()) return nullptr;
	return all[c - 1];
}

Quests* App::chooseQuest(const vector<Quests*>& list) {
	if (list.empty()) { cout << "Няма налични куестове." << endl; return nullptr; }
	for (size_t i = 0; i < list.size(); ++i) {
		cout << "  " << (i + 1) << ". " << list[i]->getTitle();
		if (currentUser && currentUser->hasCompleted(list[i]->getId()))
			cout << " [ЗАВЪРШЕН]";
		cout << "  [" << list[i]->getCategory() << "]"
			<< "  " << list[i]->getPoints() << " т." << endl;
	}
	cout << "  0. Назад" << endl << "Избор: ";
	int c; cin >> c; cin.ignore();
	if (c < 1 || c >(int)list.size()) return nullptr;
	return list[c - 1];
}

// =============================================
//  Menus
// =============================================
void App::run() {
	cout << "\n";
	printSeparator('=');
	cout << "  Quest Guest	" << endl;
	cout << "  Отбор: Байт Ганьо  |  \"Discover Bulgaria one quest at a time!\"" << endl;
	printSeparator('=');
	menuMain();
}

void App::menuMain() {
	while (true) {
		cout << "\n--- Главно меню ---" << endl;
		if (currentUser)
			cout << "[ " << currentUser->getUsername()
			<< " | " << currentUser->getPoints() << " т."
			<< " | " << currentUser->getCompletedCount() << " куеста ]" << endl;
		cout << "1. Влез\n2. Регистрирай се\n3. Разгледай села\n"
			<< "4. Моят профил\n0. Изход\nИзбор: ";
		int c; cin >> c; cin.ignore();
		if      (c == 1) menuLogin();
		else if (c == 2) menuRegister();
		else if (c == 3) menuExplore();
		else if (c == 4) menuProfile();
		else if (c == 0) { saveProgress(); break; }
	}
}

void App::menuLogin() {
	cout << "Потребителско име: ";
	string u; getline(cin, u);
	try {
		auto it = tourists.find(u);
		if (it == tourists.end())
			throw runtime_error("Потребителят '" + u + "' не е намерен.");
		currentUser = it->second;
		cout << "Добре дошъл, " << currentUser->getName() << "!" << endl;
	}
	catch (const exception& e) {
		cerr << "Грешка: " << e.what() << endl;
	}
}

void App::menuRegister() {
	cout << "Потребителско име: ";
	string u; getline(cin, u);
	if (tourists.count(u)) { cout << "Потребителят вече съществува." << endl; return; }

	cout << "Пълно име: ";
	string name; getline(cin, name);
	Tourist* t = new Tourist(name, u);

	cout << "\nИзбери интереси (числа, разделени с интервал):\n"
		<< "  1. История/Култура   2. Природа         3. Риболов\n"
		<< "  4. Колоездене        5. Походи          6. Пещери\n"
		<< "  7. Занаяти           8. Музеи           9. Религиозни обекти\n"
		<< " 10. Катерене         11. Фосили         12. Общност\n"
		<< "Избор: ";
	string ln; getline(cin, ln);

	auto has = [&](const string& n) { return ln.find(n) != string::npos; };
	if (has("1"))  { t->addInterest("History and Culture"); t->addInterest("Historical Site"); }
	if (has("2"))  { t->addInterest("Nature"); t->addInterest("Natural Site"); }
	if (has("3"))  t->addInterest("Fishing");
	if (has("4"))  t->addInterest("Mountain Biking");
	if (has("5"))  t->addInterest("Walking");
	if (has("6"))  t->addInterest("Cave Exploration");
	if (has("7"))  t->addInterest("Craft");
	if (has("8"))  t->addInterest("Museum");
	if (has("9"))  t->addInterest("Religion");
	if (has("10")) t->addInterest("Rock Climbing");
	if (has("11")) t->addInterest("Fossils");
	if (has("12")) {
		t->addInterest("Community");
		t->addInterest("Volunteer");
		t->addInterest("Stay");
		t->addInterest("Market");
	}

	tourists[u] = t;
	currentUser = t;
	cout << "Регистриран! Добре дошъл, " << name << "!" << endl;
}

void App::menuExplore() {
	if (!currentUser) { cout << "Моля, влез в профила си." << endl; return; }
	Selo* s = chooseVillage();
	if (s) menuVillage(s);
}

void App::menuProfile() {
	if (!currentUser) { cout << "Не си вписан." << endl; return; }
	currentUser->displayInfo();
}

void App::menuVillage(Selo* s) {
	// Проверка: задължителен Community куест при визита
	bool communityDone = false;
	for (auto* cq : s->getCommunityQuests())
		if (currentUser->hasCompleted(cq->getId())) { communityDone = true; break; }

	if (!communityDone) {
		printSeparator('!');
		cout << "  ВАЖНО: При визита в " << s->getName()
			<< " трябва да изпълниш поне един Community куест!" << endl;
		printSeparator('!');
		cout << "\nИзбери Community куест:" << endl;
		Quests* cq = chooseQuest(s->getCommunityQuests());
		if (!cq) return;
		doQuest(s, cq);
		if (!currentUser->hasCompleted(cq->getId())) {
			cout << "Необходимо е да завършиш Community куест при визита." << endl;
			return;
		}
	}

	while (true) {
		printSeparator();
		s->displayInfo();
		printSeparator();
		cout << "1. Всички куестове\n2. По категория\n3. Community куестове\n0. Назад\nИзбор: ";
		int c; cin >> c; cin.ignore();

		if (c == 1) {
			Quests* q = chooseQuest(s->getAllQuests());
			if (q) doQuest(s, q);
		}
		else if (c == 2) {
			// Категориите се показват с числа за лесен избор
			vector<string> cats(s->getCategories().begin(), s->getCategories().end());
			cout << "\nКатегории:" << endl;
			for (size_t i = 0; i < cats.size(); ++i)
				cout << "  " << (i + 1) << ". " << cats[i] << endl;
			cout << "  0. Назад" << endl << "Избор: ";
			int catChoice; cin >> catChoice; cin.ignore();
			if (catChoice < 1 || catChoice >(int)cats.size()) continue;
			try {
				string selectedCat = cats[catChoice - 1];
				auto filtered = s->getQuestsByCategory(selectedCat);
				if (filtered.empty())
					throw runtime_error("Няма куестове в категория '" + selectedCat + "'.");
				Quests* q = chooseQuest(filtered);
				if (q) doQuest(s, q);
			}
			catch (const exception& e) {
				cerr << "Грешка: " << e.what() << endl;
			}
		}
		else if (c == 3) {
			Quests* q = chooseQuest(s->getCommunityQuests());
			if (q) doQuest(s, q);
		}
		else break;
	}
}

void App::doQuest(Selo*, Quests* q) {
	if (!q) return;
	printSeparator('*');
	q->displayInfo();
	printSeparator('*');

	if (currentUser->hasCompleted(q->getId())) {
		cout << "Вече си завършил този куест!" << endl;
		return;
	}

	// Stay куестът пита за брой нощи
	Stay* stay = dynamic_cast<Stay*>(q);
	if (stay) {
		cout << "Колко нощи ще отседнеш? (минимум 1): ";
		int n; cin >> n; cin.ignore();
		stay->setNights(n);
		cout << "Точки за " << n << " нощи: " << stay->getPoints() << " т." << endl;
	}

	cout << "Потвърди завършване? (d/n): ";
	char a; cin >> a; cin.ignore();
	if (a == 'd' || a == 'D') {
		currentUser->completeQuests(q->getId());
		currentUser->addPoints(q->getPoints());
		cout << "+++ +" << q->getPoints() << " т. | Общо: "
			<< currentUser->getPoints() << " т. +++" << endl;
		saveProgress();
	}
}
