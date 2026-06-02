#include "Chovek.h"
#include <sstream>

Chovek::Chovek(const string& name, const string& username):
	name(name), username(username) {}
Chovek::~Chovek() {}

Tourist::Tourist(const string& name, const string& username)
	: Chovek(name, username), points(0) {}

void Tourist::addInterest(const string& interest) {
	interests.insert(interest); // set za da nqma dublikati
}

bool Tourist::hasInterest(const string& interest) const {
	return interests.find(interest) != interests.end();
}

void Tourist::completeQuests(int questId) {
	completedQuestsIds.insert(questId);
}

bool Tourist::hasCompleted(int questId) const {
	return completedQuestsIds.find(questId) != completedQuestsIds.end();
}

void Tourist::displayInfo() const {
	cout << "=== Профил ===" << endl
		<< "Потребител: " << username << endl
		<< "Име: " << name << endl
		<< "Точки: " << points << endl
		<< "Куестове: " << completedQuestsIds.size() << " завършени" << endl
		<< "Интереси: ";
	for (const auto& i : interests) {
		cout << i << " ";
	}
	cout << endl;
}

void Tourist::saveToStream(ostream& os) const {
	os << name << "\n";
	os << points << "\n";

	os << interests.size() << "\n";
	for (const auto& i : interests) os << i << "\n";

	os << completedQuestsIds.size() << "\n";
	for (int qid : completedQuestsIds) os << qid << "\n";
}

// Помощна функция: чете ред и маха \r в края (Windows CRLF)
static string readLine(istream& is) {
	string line;
	getline(is, line);
	if (!line.empty() && line.back() == '\r')
		line.pop_back();
	return line;
}

void Tourist::loadFromStream(istream& is) {
	// Четем всичко ред по ред (без смесване на >> и getline),
	// и режем \r — устойчиво на Windows CRLF
	name = readLine(is);
	points = stoi(readLine(is));

	int n = stoi(readLine(is));
	interests.clear();
	for (int i = 0; i < n; ++i)
		interests.insert(readLine(is));

	n = stoi(readLine(is));
	completedQuestsIds.clear();
	for (int i = 0; i < n; ++i)
		completedQuestsIds.insert(stoi(readLine(is)));
}

// Local Residents
LocalResident::LocalResident(const string& name, const string& username,
	const string& villageName, const string& occupation)
	: Chovek(name, username), villageName(villageName), occupation(occupation) {}

void LocalResident::displayInfo() const {
	cout << "Местен жител: " << name
		<< " | " << villageName
		<< " | " << occupation << endl;
}