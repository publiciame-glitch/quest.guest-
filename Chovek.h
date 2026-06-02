#ifndef CHOVEK_H
#define CHOVEK_H

#include<string>
#include<set>
#include<iostream>
using namespace std;

// abstrakten klas chovek
class Chovek {
protected:
	string name;
	string username;
public:
	Chovek(const string& name, const string& username);
	virtual ~Chovek();

	string getName() const { return name; }
	string getUsername() const { return username; }

	virtual string getRole() const = 0;
	virtual void displayInfo() const = 0;

};

class Tourist :public Chovek {
private:
	int points;
	set<string> interests;
	set<int> completedQuestsIds;
public:
	Tourist(const string& name, const string& username);

	string getRole() const override { return "Tourist"; }
	void displayInfo() const override;

	void addInterest(const string& interest);
	bool hasInterest(const string& interest) const;
	const set<string>& getInterests() const { return interests; }

	void addPoints(int p) { points += p; }
	int getPoints() const { return points; }
	
	void completeQuests(int questId);
	bool hasCompleted(int questId) const;
	int getCompletedCount() const { return (int)completedQuestsIds.size(); }

	//serialization for file
	void saveToStream(ostream& os) const;
	void loadFromStream(istream& is);

};

class LocalResident :public Chovek {
private:
	string villageName;
	string occupation;
public:
	LocalResident(const string& name, const string& username, const string& villageName,
		const string& occupation);

	string getRole() const override { return "Local Resident"; }
	string getVillageName() const { return villageName; }
	string getOccupation() const { return occupation; }
	void displayInfo() const override;

};


#endif // CHOVEK_H