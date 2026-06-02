#ifndef APP_H
#define APP_H

#include "Selo.h"
#include "Chovek.h"
#include <map>
#include <vector>
#include <string>


// glaven kontroler
// map<ime na selo, Selo*>
// map<username, Tourist*>

class App {

private:
	map<string, Selo*> sela;
	map<string, Tourist*> tourists;

	Tourist* currentUser; // nullptr ako nikoi ne e lognat

	// vytreshni pomoshtni metodi
	void loadSampleData();
	void saveProgress() const;
	void loadProgress();

	void menuMain();
	void menuLogin();
	void menuRegister();
	void menuExplore();
	void menuProfile();
	void menuVillage(Selo* s);
	void doQuest(Selo* s, Quests* q);

	Selo* chooseVillage();
	Quests* chooseQuest(const vector<Quests*>& quests);
	void printSeparator(char c = '-', int n = 50) const;

public:
	App();
	virtual ~App();

	// zabranen kopirasht constr
	App(const App&) = delete;
	App& operator=(const App&) = delete;

	void run();


};


#endif // APP_H
