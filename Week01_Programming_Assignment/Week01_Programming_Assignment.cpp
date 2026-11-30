
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <windows.h>

using namespace std;

enum ActivityLevel
{
	Low,
	Moderate,
	High
};

// Store information about an individual soccer session.
struct ActivitySession
{
    int sessionNumber = 0;
	string activityName = "";
	double hours = 0.0;
    ActivityLevel level = Low;
};

// Manage the sports tracking program.
class SportsTracker
{
private:
    //Store individual soccer sessions
	ActivitySession soccerSessions[5];

	// Store player information
    string playerName;
	int volleyballHours;
    int daysPlayed;
	
    // Store Calulated information
    double totalHours;
    double soccerHours;

	// Track the number of soccer sessions
    int sessionCount;

public:
    // Constructor
    SportsTracker();

    // Program Display Functions
    void displayBanner();
	void changeConsoleColor();
    void displayMenu();

	// User Input Functions
    void getPlayerName();
    void getSoccerSessions();
    void getVolleyballHours();
	void getDaysPlayed();

	// Calculation Functions
	double calculateSoccerHours();
	double calculateTotalHours();
    ActivityLevel determineActivityLevel() const;

    int getVolleyballHoursValue() const;
    int getDaysPlayedValue() const;

	// Report Functions
	void displaySoccerSessions() const;
	void displaySummary() const;
	void saveReportToFile() const;

	// Main program function
    void runProgram();
};

// Return the number of volleyball hours.
int SportsTracker::getVolleyballHoursValue() const
{
    return volleyballHours;
}

// Return the number of days played.
int SportsTracker::getDaysPlayedValue() const
{
    return daysPlayed;
}

// Initialize the SportsTracker object
SportsTracker::SportsTracker()
{
    playerName = "";
    volleyballHours = 0;
    daysPlayed = 0;

    totalHours = 0.0;
    soccerHours = 0.0;

    sessionCount = 0;

    // Initialize for each soccer session
    for (int i = 0; i < 5; i++)
    {
        soccerSessions[i].sessionNumber = i + 1;
        soccerSessions[i].activityName = "Soccer";
        soccerSessions[i].hours = 0.0;
        soccerSessions[i].level = Low;
    }
}

// Change the console text color.
void SportsTracker::changeConsoleColor()
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 11);
}

// Display the welcome message.
void SportsTracker::displayBanner()
{
    cout << "Welcome to My Sports Program!\n\n";
}

// Ask the user for their name and check the answer.
void SportsTracker::getPlayerName()
{
    cout << "What is your full name? ";
    getline(cin, playerName);

    while (playerName == "")
    {
        cout << "Please enter your name: ";
        getline(cin, playerName);
    }
}

// Get and validate volleyball hours.
void SportsTracker::getVolleyballHours()
{
    cout << "How many hours do you play volleyball each week? ";
    cin >> volleyballHours;

    while (cin.fail() || volleyballHours < 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid volleyball hours. Please enter a non-negative whole number: ";
        cin >> volleyballHours;
    }
}

// Get and validate the number of days played.
void SportsTracker::getDaysPlayed()
{
    cout << "How many days do you play sports each week? ";
    cin >> daysPlayed;

    while (cin.fail() || daysPlayed < 0 || daysPlayed > 7)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid days. Please enter a number from 0 to 7: ";
        cin >> daysPlayed;
    }
}

// Calculate total soccer hours using the class array.
double SportsTracker::calculateSoccerHours()
{
    soccerHours = 0.0;

    for (int i = 0; i < sessionCount; i++)
    {
        soccerHours += soccerSessions[i].hours;
    }

    return soccerHours;
}

// Display individual soccer session hours.
void SportsTracker::displaySoccerSessions() const
{
    cout << "\nSoccer Practice Sessions\n";

    for (int i = 0; i < sessionCount; i++)
    {
        cout << "Session " << (i + 1)
            << ": " << fixed << setprecision(1)
            << soccerSessions[i].hours << " hours"
            << " | Level: ";

        switch (soccerSessions[i].level)
        {
        case Low:
            cout << "Low";
            break;

        case Moderate:
            cout << "Moderate";
            break;

        case High:
            cout << "High";
            break;
        }

        cout << "\n";
    }
}

// Calculate the total weekly sports hours.
double SportsTracker::calculateTotalHours()
{
    totalHours = soccerHours + volleyballHours;

    return totalHours;
}

// Determine User's weekly sports activity level
ActivityLevel SportsTracker::determineActivityLevel() const
{
    if (totalHours < 5)
    {
        return Low;
    }
    else if (totalHours <= 10)
    {
        return Moderate;
    }
    else
    {
        return High;
    }
}

// Display the sports menu.
void SportsTracker::displayMenu()
{
    cout << "\nSports Menu\n";
    cout << "1. View Sports Summary\n";
    cout << "2. Compare Soccer and Volleyball Hours\n";
    cout << "3. Check Weekly Activity Level\n";
    cout << "4. Exit\n";
}

// Show the formatted sports summary.
void SportsTracker::displaySummary() const
{
    cout << "\nMy Sports Summary\n";
    cout << "Player: " << playerName << "\n\n";

    cout << left << setw(25) << "Activity"
        << right << setw(12) << "Hours/Days" << "\n";
    cout << "-------------------------------------\n";

    cout << left << setw(25) << "Soccer Hours"
        << right << setw(12) << fixed << setprecision(1) << soccerHours << "\n";
    cout << left << setw(25) << "Volleyball Hours"
        << right << setw(12) << volleyballHours << "\n";
    cout << left << setw(25) << "Days Played"
        << right << setw(12) << daysPlayed << "\n";
    cout << left << setw(25) << "Total Hours"
        << right << setw(12) << totalHours << "\n";

    // Display individual soccer session hours.
    displaySoccerSessions();

    cout << "\nKeep having fun and staying active!\n";

    // Show the total sports hours for three weeks.
    cout << "\nThree-Week Sports Hours Projection\n";

    for (int week = 1; week <= 3; week++)
    {
        cout << "Total hours after week " << week
            << ": " << totalHours * week << "\n";
    }
}

// Save the sports summary to a text file.
void SportsTracker::saveReportToFile() const
{
    ofstream reportFile("report.txt");

    if (!reportFile)
    {
        cout << "Could not save report.txt.\n";
        return;
    }

    reportFile << "My Sports Summary\n";
    reportFile << "Player: " << playerName << "\n\n";

    reportFile << left << setw(25) << "Activity"
        << right << setw(12) << "Hours/Days" << "\n";
    reportFile << "-------------------------------------\n";

    reportFile << left << setw(25) << "Soccer Hours"
        << right << setw(12) << fixed << setprecision(1) << soccerHours << "\n";
    reportFile << left << setw(25) << "Volleyball Hours"
        << right << setw(12) << volleyballHours << "\n";
    reportFile << left << setw(25) << "Days Played"
        << right << setw(12) << daysPlayed << "\n";
    reportFile << left << setw(25) << "Total Hours"
        << right << setw(12) << totalHours << "\n";

    // Save individual soccer sessions.
    reportFile << "\nSoccer Sessions\n";

    for (int i = 0; i < sessionCount; i++)
    {
        reportFile << "Session " << (i + 1)
            << ": " << fixed << setprecision(1)
            << soccerSessions[i].hours << " hours\n";
    }

    reportFile << "\nKeep having fun and staying active!\n";

    reportFile.close();
    cout << "Your sports summary was saved to report.txt.\n";
}

// Get and validate information for each soccer session.
void SportsTracker::getSoccerSessions()
{
    for (int i = 0; i < 5; i++)
    {
        // Identify the activity.
        soccerSessions[i].activityName = "Soccer";

        // Get and validate session hours.
        cout << "Enter the number of hours for soccer session "
            << (i + 1) << ": ";
        cin >> soccerSessions[i].hours;

        while (cin.fail() || soccerSessions[i].hours < 0)
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input. Please enter a non-negative number for soccer session "
                << (i + 1) << ": ";
            cin >> soccerSessions[i].hours;
        }

        // Assign the activity level based on session hours.
        if (soccerSessions[i].hours < 1)
        {
            soccerSessions[i].level = Low;
        }
        else if (soccerSessions[i].hours <= 2)
        {
            soccerSessions[i].level = Moderate;
        }
        else
        {
            soccerSessions[i].level = High;
        }
    }

    sessionCount = 5;
}

// Run the main SportsTracker program.
void SportsTracker::runProgram()
{
    int menuChoice;

    // Change the text color and display the welcome message.
    changeConsoleColor();
    displayBanner();

    // Collect and validate the user's information.
    getPlayerName();
    getSoccerSessions();
    getVolleyballHours();
    getDaysPlayed();

    // Calculate the total hours spent playing sports.
    calculateSoccerHours();
    calculateTotalHours();

    // Repeat the menu until the user chooses Exit.
    do
    {
        displayMenu();
        cout << "Enter your choice (1-4): ";
        cin >> menuChoice;

        // Keep asking until the user enters a valid choice.
        while (cin.fail() || menuChoice < 1 || menuChoice > 4)
        {
            cout << "Invalid choice. Please enter 1, 2, 3, or 4.\n";

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
            }

            cout << "Enter your choice (1-4): ";
            cin >> menuChoice;
        }

        // Check which option the user selected.
        switch (menuChoice)
        {
        case 1:
            cout << "\nYou selected View Sports Summary.\n";
            displaySummary();
            break;

        case 2:
            cout << "\nYou selected Compare Sports Hours.\n";

            if (calculateSoccerHours() >= getVolleyballHoursValue())
            {
                cout << "You play soccer as much as or more than volleyball.\n";
            }
            else
            {
                cout << "You play more volleyball than soccer.\n";
            }
            break;

        case 3:
        {
            cout << "\nYou selected Check Weekly Activity Level.\n";

            ActivityLevel weeklyActivity = determineActivityLevel();

            switch (weeklyActivity)
            {
            case Low:
                cout << "Your weekly activity level is LOW.\n";
                break;

            case Moderate:
                cout << "Your weekly activity level is MODERATE.\n";
                break;

            case High:
                cout << "Your weekly activity level is HIGH.\n";
                break;
            }

            if (getDaysPlayedValue() >= 3 && calculateTotalHours() >= 5)
            {
                cout << "You met your weekly sports activity goal.\n";
            }
            else
            {
                cout << "You did not meet your weekly sports activity goal.\n";
            }

            break;
        }

        case 4:
            cout << "\nThank you for using My Sports Program!\n";
            break;
        }

    } while (menuChoice != 4);

    // Save the sports summary to a text file.
    saveReportToFile();
}

int main()
{
    // Create the SportsTracker object.
    SportsTracker tracker;

    // Run the sports tracking program.
    tracker.runProgram();

    return 0;
}