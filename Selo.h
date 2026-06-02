#ifndef SELO_H
#define SELO_H

#include "Quests.h"
#include <string>
#include <map>
#include <set>
#include <vector>


using namespace std;
using std::string;

///////////////////////////////////////
// Selo - управлява куестовете
// map<id, quest*> - бърз достъп по ID
// set<string> - уникални категории
//
///////////////////////////////////////

class Selo {

	string name;
	string region;
	string description;
	int population;
	map<int, Quests*> quests;
	set<string> categories;
public:
	Selo(const string& name, const string& region, const string& description,
		int population);

	virtual ~Selo();
	Selo(const Selo&) = delete;
	Selo& operator=(const Selo&) = delete;

	string getName() const { return name; }
	string getRegion() const { return region; }
	string getDescription() const { return description; }
	int getPopulation() const { return population; }

	void addQuest(Quests* q);
	Quests* findQuestById(int id) const;
	vector<Quests*> getQuestsByCategory(const string& cat) const;
	vector<Quests*> getAllQuests() const;
	vector<Quests*> getCommunityQuests() const;

	const set<string>& getCategories() const { return categories; }
	void displayInfo() const;

};


#endif 
