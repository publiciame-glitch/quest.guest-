#include "Selo.h"
#include <stdexcept>
#include <iostream>
using namespace std;
using std::runtime_error;

Selo::Selo(const string& name, const string& region, const string& description, int population)
	: name(name), region(region), description(description), population(population) {}

Selo::~Selo() { for (auto p : quests) delete p.second; }

void Selo::addQuest(Quests* q) {
	if (!q) return;
	quests[q->getId()] = q;
	categories.insert(q->getCategory());
}

Quests* Selo::findQuestById(int id) const {
	auto it = quests.find(id);
	if (it == quests.end()) {
		throw runtime_error("Куестът #" + to_string(id) + " не съществува в " + name);
	}
	return it->second;
}

vector<Quests*> Selo::getQuestsByCategory(const string& cat) const {
	vector<Quests*> r;
	for (const auto& p : quests)
		if (p.second->getCategory() == cat) {
			r.push_back(p.second);
		}
	return r;
}

vector<Quests*> Selo::getAllQuests() const {
	vector<Quests*> r;
	for (const auto& p : quests) r.push_back(p.second);
	return r;
}

vector<Quests*> Selo::getCommunityQuests() const {
	vector<Quests*> r;
	for (const auto& p : quests) {
		const string c = p.second->getCategory();
		if (c == "Community" || c == "Volunteer" || c == "Stay" || c == "Market") {
			r.push_back(p.second);
		}
	}

	return r;
}

void Selo::displayInfo() const {
	cout << "===" << name << "===\n"
		<< "Област: " << region << endl
		<< "Население: " << population << endl
		<< "Описание: " << description << endl
		<< "Категории: ";
	for (const auto& c : categories) {
		cout << "[" << c << "] ";
	}
	cout << endl << "Куестове: " << quests.size() << endl;
}