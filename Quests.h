#ifndef QUESTS_H
#define QUESTS_H

#include <string>
#include <set>
#include <vector>
#include <iostream>
#include <iomanip>

using namespace std;

// Abstract base class za Quest - baza za cqlata yerarhiq

class Quests {

protected:
	int id;
	string title;
	string description;	// opisanie
	int points;			// tochki
	string difficulty;	// trudnost
	void printBase() const;


public:
	Quests(int id, const string& title, const string& description,
		int points, const string& difficulty);

	virtual ~Quests() {}

	int getId()				const	{ return id; }
	string getTitle()		const	{ return title; }
	string getDescription() const	{ return description; }
	virtual int getPoints()	const	{ return points; }
	string getDifficulty()	const	{ return difficulty; }

	// kategoriq za filtrirane v mapa na village
	virtual string getCategory() const = 0;
	
	// ednoredovo opisanie
	// vseki klas go pripokriva s konkretniq si target
	virtual string getFullDescription() const { return title; }

	// hobita s koito kuestyt suvpada - search function
	virtual set<string> getHobbies() const = 0;

	virtual void displayInfo() const = 0;

};

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ //
// Community quests - zaduljitelno pone edin pri poseshtenie
class Community : public virtual Quests {

protected:
	string beneficiary;
public:
	Community(int id, const string& title, const string& description,
		const string& difficulty, const string& beneficiary);

	string getBeneficiary() const { return beneficiary; }
	string getCategory() const override { return "Community"; }
	set<string> getHobbies() const override { return { "Community" }; }
	void displayInfo() const override;

};

// Podpomagane na jivushtite
class Volunteer :public Community {
	
	string taskType; // chistene, seene, pomagane, ferma, jivotni
public:
	Volunteer(int id, const string& title, const string& description,
		const string& difficulty, const string& taskType, const string& beneficiary);

	int getPoints() const override { return 60; }
	string getCategory() const override { return "Volunteer"; }
	string getFullDescription() const override {
		return "Помощ за: " + beneficiary + " (" + taskType + ")";
	}
	set<string> getHobbies() const override { return{ "Community", "Volunteer" }; }
	void displayInfo() const override;

};

// Prestoi / gostuvane / noshtuvki pri registrirani kushti
class Stay : public Community {

	string homeType; // ferma, tradicionna kushta, kushta za gosti
	int basePoints; // bazovi tochki za razlichniq prestoi - kushta, ferma
	int nights; // minimum 1 vecher

public:
	Stay(int id, const string& title, const string& description, const string& difficulty,
		const string& hostName, const string& homeType, int basePoints);

	/*
	Milestone sistema
	1 noshtuvka - bazovi tochki x 1.00
	2+ - base x 1.25
	4+ - base x 1.50
	7+ - base x 2.00
	noshtite se preizchislqvat pri dostigane na milestone
	*/

	int getPoints() const override {
		double mult = 1.0;
		if (nights >= 7) {
			mult = 2.00;
		}
		else if (nights >= 4) {
			mult = 1.50;
		}
		else if (nights >= 2) {
			mult = 1.25;
		}

		return static_cast<int>(basePoints * nights * mult);
	}


	string getFullDescription() const override {
		return "Престой в " + homeType + " при: " + beneficiary;
	}
	string getHomeType() const { return homeType; }
	set<string> getHobbies() const override { return { "Community", "Stay" }; }

	void setNights(int n) { nights = (n >= 1) ? n : 1; }
	int getNights() const { return nights; }
	int getBasePoints() const { return basePoints; }

	string getCategory() const override { return "Stay"; }

	void displayInfo() const override;

};

// marketplace da kupish ot proizvoditel
class Marketplace :public Community {
	
	string productType; // plodove/zelenchuci, mlqko/qica, meso, zimnina
	double minAmountEu;

public:
	Marketplace(int id, const string& title, const string& description, const string& difficulty,
		const string& producerName, const string& productType, double minAmountEu);

	// tochki za produktite
	int getPoints() const override {
		if (productType == "meat") {
			return 25;
		}
		else if (productType == "preserves") {
			return 20;
		}
		else if (productType == "dairy") {
			return 15;
		}
		else {
			return 10; // default value
		}
	 }

	string getCategory() const override { return "Market"; }
	string getFullDescription() const override {
		return "Купи " + productType + " от: " + beneficiary;
	}

	string getProductType() const { return productType; }
	double getMinAmountEu() const { return minAmountEu; }
	set<string> getHobbies() const override { return{ "Community", "Market" }; }
	void displayInfo() const override;

};




// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ //
// prirodni questove

class Nature : public virtual Quests {

protected:
	double distanceKm;
	string terrain; // planina, gora, reka, qzovir

public:
	Nature(int id, const string& title, const string& description,
		const string& difficulty, double distanceKm, const string& terrain);

	string getCategory() const override { return "Nature"; }
	double getDistanceKm() const { return distanceKm; }
	string getTerrain() const { return terrain; }
	set<string> getHobbies() const override { return { "Nature" }; }
	void displayInfo() const override;

};

class Fishing : public Nature {
	
	string waterBody;
	string fishSpecies;

public:
	Fishing(int id, const string& title, const string& description, const string& difficulty,
		const string& waterBody, const string& fishSpecies);

	int getPoints() const override { return 10; }
	string getCategory() const override { return "Fishing"; }
	string getFullDescription() const override {
		return "Риболов на: " + waterBody;
	}

	set<string> getHobbies() const override { return{ "Fishing", "Nature" }; }
	void displayInfo() const override;

};

class MountainBiking :public Nature {

	int elevationM;
	string routeName;
public:
	MountainBiking(int id, const string& title, const string& description, const string& difficulty,
		double distanceKm, int elevationM, const string& routeName);

	int getPoints() const override {
		if (distanceKm >= 15.0) {
			return 15;
		}
		else if (distanceKm >= 10.0) {
			return 10;
		}
		else {
			return 5;
		}
	}

	string getCategory() const override { return "Mountain Biking"; }
	string getFullDescription() const override {
		return "Колоездене по: " + routeName;
	}

	int getElevationM() const { return elevationM; }
	set<string> getHobbies() const override { return{ "Mountain Biking", "Nature" }; }
	void displayInfo() const override;

};

class Walking : public Nature {

	string trailName;
public:

	Walking(int id, const string& title, const string& description, const string& difficulty,
		double distanceKm, const string& terrain, const string& trailName);

	int getPoints() const override {
		if (distanceKm >= 10.0) {
			return 15;
		}
		else if (distanceKm >= 5.0) {
			return 10;
		}
		else {
			return 5;
		}
	}

	string getCategory() const override { return "Walking"; }
	string getFullDescription() const override {
		return "Изкачване / преход: " + trailName;
	}

	set<string> getHobbies() const override { return{"Walking", "Hiking", "Nature"}; }
	void displayInfo() const override;

};

class CaveExploration :public Nature {
	
	string caveName;
	bool guidedOnly;
public:
	CaveExploration(int id, const string& title, const string& description, const string& difficulty,
		double distanceKm, const string& terrain, const string& caveName, bool guidedOnly);

	int getPoints() const override { return 25; }
	string getCategory() const override { return "Cave Exploration"; }
	string getFullDescription() const override {
		return "Изследване на пещера: " + caveName;
	}

	set<string> getHobbies() const override { return{"Cave Exploration", "Nature", "Hiking"}; }
	
	void displayInfo() const override;

};

class VisitNaturalSite :public Nature {

	string siteName;
	
public:
	VisitNaturalSite(int id, const string& title, const string& description, const string& difficulty,
		double distanceKm, const string& terrain, const string& siteName);

	int getPoints() const override { return 35; }
	string getCategory() const override { return "Natural Site"; }
	string getFullDescription() const override {
		return "Посещение на: " + siteName;
	}

	set<string> getHobbies() const override { return{ "Nature", "Hiking", "Photography" }; }

	void displayInfo() const override;

};


class RockClimbing :public Nature {
	
	double wallHeightM;
	string cragName;

public:
	RockClimbing(int id, const string& title, const string& description, const string& difficulty,
		double distanceKm, const string& terrain, double wallHeightM, const string& cragName);

	int getPoints() const override {
		if (wallHeightM >= 50.0) {
			return 15;
		}
		else if (wallHeightM >= 25.0) {
			return 10;
		}
		else {
			return 5;
		}
	}

	set<string>getHobbies() const override { return{"Rock Climbing","Nature"}; }
	string getCategory() const override { return "Rock Climbing"; }
	string getFullDescription() const override {
		return "Катерене на: " + cragName;
	}

	void displayInfo() const override;
};


class FossilSearching :public Nature {

	string geologicalPeriod;
	string fossilType;
	string locationName;

public:
	FossilSearching(int id, const string& title, const string& description, const string& difficulty,
		double distanceKm, const string& terrain, const string& geologicalPeriod,
		const string& fossilType, const string& locationName);

	int getPoints() const override { return 25; }
	string getCategory() const override { return "Fossils"; }
	string getFullDescription() const override {
		return "Търсене на фосили: " + locationName;
	}

	string getGeologicalPeriod() const { return geologicalPeriod; }
	string getFossilType() const { return fossilType; }
	set<string> getHobbies() const override {
		return { "Fossils", "Geology", "Nature", "Hiking" };
	}

	void displayInfo() const override;
};


// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ 

// istoricheski questove

class HistoryAndCulture: public virtual Quests {

protected:
	string period; // istoricheski period, koito obhvashta
	
public:
	HistoryAndCulture(int id, const string& title, const string& description,
		const string& difficulty, const string& period);

	string getCategory() const override { return "History and Culture"; }
	string getPeriod() const { return period; }
	set<string> getHobbies() const override {
		return{ "History", "Culture" };
	}

	void displayInfo() const override;

};

class LearnACraft :public HistoryAndCulture {

	string craftName;
	string teacherName;
	double durationHours;

public:
	LearnACraft(int id, const string& title, const string& description, const string& difficulty,
		const string& period, const string& craftName, const string& teacherName, double durationHours);

	int getPoints() const override { return 30; }
	string getCategory() const override { return "Craft"; }

	string getFullDescription() const override {
		return "Учене на занаят: " + craftName + " с " + teacherName;
	}
	set<string> getHobbies() const override {
		return { "Craft", "Culture", "History" };
	}

	void displayInfo() const override;


};

class VisitMuseum :public HistoryAndCulture {

	string museumName;
	string theme;
public:
	VisitMuseum(int id, const string& title, const string& description, const string& difficulty,
		const string& period, const string& museumName, const string& theme);

	int getPoints() const override { return 20; }
	string getCategory() const override { return "Museum"; }
	string getFullDescription() const override {
		return "Посещение на: " + museumName;
	}

	set<string> getHobbies() const override { return { "Museum", "History", "Culture" }; }

	void displayInfo() const override;

};

class CulturalEvent :public HistoryAndCulture {
	string eventName;
	string eventType;
public:
	CulturalEvent(int id, const string& title, const string& description, const string& difficulty,
		const string& period, const string& eventName, const string& eventType);

	int getPoints() const override { return 50; }
	string getCategory() const override { return "Cultural Event"; }
	string getFullDescription() const override {
		return "Събитие: " + eventName;
	}

	set<string> getHobbies() const override {
		return { "Culture", "History", "Festival" };
	}

	void displayInfo() const override;
};

class ReligiousSites : public HistoryAndCulture {

	string siteName;
	string siteType;
public:
	ReligiousSites(int id, const string& title, const string& description, const string& difficulty,
		const string& period, const string& siteName, const string& siteType);

	int getPoints() const override { return 10; }
	string getCategory() const override { return "Religion"; }
	string getFullDescription() const override {
		return "Посещение на " + siteType + ": " + siteName;
	}

	string getSiteName() const { return siteName; }
	string getSiteType() const { return siteType; }
	set<string> getHobbies() const override {
		return {"Religion", "History", "Culture"};
	}

	void displayInfo() const override;

};


// dvoino nasledqvane
class VisitHistoricalSite :public Nature, public HistoryAndCulture {
	string siteName;
public:
	VisitHistoricalSite(int id, const string& title, const string& description, const string& difficulty,
		double distanceKm, const string& terrain, const string& period, const string& siteName);
	 
	int getPoints() const override { return 50; }
	string getCategory() const override { return "Historical Site"; }
	string getFullDescription() const override {
		return "Посещение на: " + siteName;
	}
	set<string> getHobbies() const override {
		return { "History", "Culture", "Hiking", "Nature", "Photography" };
	}

	void displayInfo() const override;
};


#endif // QUEST_H