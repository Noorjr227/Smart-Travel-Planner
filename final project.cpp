#include <iostream>
#include<string>
#include<iomanip>
using namespace std;

int Travellers();
int Days();
void ViewDestination(string[], int[], int[], int[], int);
int menuDisplay();
int Accommodation(int, int, int, int[]);
int Food(int, int, int, int[]);
int Transport(int, int, int[]);
int Activities(int, int, int[][5], int, int[], string[], string&);
int Destination(string[], int[], int[], int[], int);
int budget(int);
void LookUpActivities(string[], string[], int[][5], int, int);
int linearSearch(string[], int, string);
void TripSummary(int, int, int, int, int, int, int, int, int, string[], string&);
const int MAX_TRAVELLERS = 10;
const int MAX_DAYS = 30;

//main function body
int main()
{
	cout << "Welcome to the Smart Travel Planner!" << endl;
	int travellers, choice = 0, days, accommodation, food, transport, userbudget, destination, activities, total = 0;
	int totalCost = 0;
	string selectedActivities = " ";
	const int DESTINATION = 4;
	const int ACTIVITIES = 5;
	string destinationNames[DESTINATION] = { "Murree", "Hunza", "Swat", "Naran" };
	int accommodationRate[DESTINATION] = { 9000, 12000, 8000, 10000 };
	int foodRate[DESTINATION] = { 3000,3000,2000,2500 };
	int transportRate[DESTINATION] = { 4000, 15000, 6000,8000 };
	string activityNames[ACTIVITIES] = { "SightSeeing", "Hiking", "Boating", "Museum", "Adventure" };
	int activityCost[DESTINATION][ACTIVITIES] = { {500,1000,800,300,1500},{700,1200,1500,400,2000},{400, 900, 1000,350,1800},{600,1500,1200,300,2200} };
	int selected[5] = { 0 };
	do
	{
		choice = menuDisplay();
		switch (choice)
		{
		case 1:

			destination = Destination(destinationNames, accommodationRate, transportRate, foodRate, DESTINATION);// for destination
			travellers = Travellers();//for number of travellers
			days = Days();			// for the duration
			accommodation = Accommodation(days, travellers, destination, accommodationRate); // for the rooms , nights and accommodation cost
			food = Food(days, travellers, destination, foodRate);				// for food cost
			transport = Transport(travellers, destination, transportRate);	// for transport cost
			activities = Activities(travellers, destination, activityCost, ACTIVITIES, selected, activityNames, selectedActivities);				//for activities cost
			totalCost = accommodation + food + transport + activities;		// total cost for the whole trip
			userbudget = budget(totalCost);  // budget
			TripSummary(travellers, destination, days, userbudget, accommodation, food, transport, activities, totalCost, destinationNames, selectedActivities);

			break;
		case 2:
			ViewDestination(destinationNames, accommodationRate, transportRate, foodRate, DESTINATION);  // it will display the menu and return to main
			break;
		case 3:
			LookUpActivities(destinationNames, activityNames, activityCost, DESTINATION, ACTIVITIES);
			break;
		case 4:
			cout << "Thank you for using the Smart Travel Planner!" << endl;
			exit(0);
			break;
		default:
			cout << "Invalid choice. Please try again." << endl;
			break;

		}
	} while (choice != 4);
	return 0;
}

int menuDisplay()
{
	int choice;
	cout << "Please select an option:" << endl;
	cout << "1. Plan a trip" << endl;
	cout << "2. View available destinations" << endl;
	cout << "3. Look up Activitiy Cost" << endl;
	cout << "4. Exit" << endl;
	cin >> choice;
	while (choice > 4 || choice < 1)
	{
		cout << "invalid choice. please enter again" << endl;
		cin >> choice;
	}
	return choice;
}

int Destination(string destinationNames[], int accommodationRate[], int transportRate[], int foodRate[], int DESTINATION)    // choosing a destinantion and then validation
{
	int destination;
	ViewDestination(destinationNames, accommodationRate, transportRate, foodRate, DESTINATION);
	cout << " Choose a destination:" << endl;

	cin >> destination;
	while (destination < 1 || destination > 4)
	{
		cout << "Error! Choose your destination again(1-4): ";
		cin >> destination;
	}

	return destination;
}

void ViewDestination(string destinationNames[], int accommodationRate[], int transportRate[], int foodRate[], int DESTINATION)			// displaying the places for planning a tripp
{
	for (int i = 0; i < DESTINATION; i++)
	{
		cout << i + 1 << ". " << destinationNames[i] << endl;
		cout << "Accommodation: " << accommodationRate[i] << endl;
		cout << "Transport: " << transportRate[i] << endl;
		cout << "Food: " << foodRate[i] << endl;
	}
}

int Travellers()			 //it willl validate the travelers number
{
	int travellers;
	cout << "Enter the number of travellers (1-10): ";
	cin >> travellers;
	while (travellers < 1 || travellers > MAX_TRAVELLERS)
	{
		cout << "Error!Enter number of travellers  again(1-10): ";
		cin >> travellers;
	}
	return travellers;
}

int Days()			// it will validate the duration
{
	int days;
	cout << "Enter the number of days you want to spend (1-30): ";
	cin >> days;
	while (days < 1 || days > MAX_DAYS) {
		cout << "Error! Enter trip duration in days again(1-30): ";
		cin >> days;
	}
	return days;
}

int Accommodation(int days, int travellers, int destination, int accommodationRate[])		// accommodation rates according to the destinantion rate
{
	int  accommodationcost = 0, rooms = 0, nights = 0;

	rooms = (travellers + 1) / 2;
	nights = days - 1;

	accommodationcost = rooms * nights * accommodationRate[destination - 1];
	return accommodationcost;
}

int Food(int days, int travellers, int destination, int foodRate[])    // rate of food acc to the destination rate
{
	int  foodcost;
	foodcost = travellers * days * foodRate[destination - 1];
	return foodcost;
}

int Transport(int travellers, int destination, int transportRate[])    // transport rate acc to the destination
{
	int  transportcost;
	transportcost = travellers * transportRate[destination - 1];
	return transportcost;
}

int Activities(int travellers, int destination, int activityCost[][5], int ACTIVITIES, int selected[], string activityNames[], string& selectedActivities)				//it will add activities
{

	int activities = 0, activitiesCost = 0;
	selectedActivities = " ";
	for (int i = 0; i < ACTIVITIES; i++)
	{
		cout << i + 1 << " " << activityNames[i];

		cout << "Rs. " << activityCost[destination - 1][i] << endl;
	}
	do
	{
		cout << "Choose an activity (1-" << ACTIVITIES << "). Enter 0 to finish: ";
		cin >> activities;
		if (activities == 0)
		{
			break;
		}
		if (activities < 1 || activities > ACTIVITIES)
		{
			cout << "Invalid choice!" << endl;
			continue;
		}
		int selection = activities - 1;

		if (selected[selection] == 0)
		{
			selected[selection] = 1;

			activitiesCost += activityCost[destination - 1][selection];

			selectedActivities += activityNames[selection];
			selectedActivities += " ";
		}
		else
		{
			cout << "You already selected this activity!" << endl;
		}
	} while (activities != 0);
	if (selectedActivities == " ")
	{
		selectedActivities = "None";
	}

	return activitiesCost * travellers;

}

int budget(int totalCost)       //it will ask about the budget
{
	int userBudget;
	cout << "Enter your budget: ";
	cin >> userBudget;

	while (userBudget <= 0)
	{
		cout << "Error! Enter budget again: ";
		cin >> userBudget;
	}

	return userBudget;
}
void TripSummary(int travellers, int destination, int days, int userbudget, int accommodation, int food, int transport, int activities, int totalCost, string destinationNames[], string& selectedActivities)
{
	cout << "Destination : " << destinationNames[destination - 1] << endl;
	cout << "Number of travellers are : " << travellers << endl;
	cout << "Duration: " << days << " days " << endl;
	cout << " Selected activities are : " << selectedActivities << endl;
	cout << "Accommodations :Rs " << accommodation << endl;
	cout << "Food expenses :Rs " << food << endl;
	cout << "Transport expenses :Rs " << transport << endl;
	cout << "Activities expenses :Rs " << activities << endl;
	cout << "total budget is " << totalCost << endl;
	cout << "Budget entered: Rs " << userbudget << endl;

	if (totalCost <= userbudget) // tells if it is overbudget or not
	{
		cout << "WITHIN BUDGET - remaining PKR " << (userbudget - totalCost) << endl;
	}
	else
	{
		cout << "OVER BUDGET - exceeded by PKR " << (totalCost - userbudget) << endl;
	}


}
void LookUpActivities(string destinationNames[], string activityNames[], int activityCost[][5],
	int destinations, int ACTIVITIES)
{
	string activity, destination;
	cout << "Enter destination name : ";
	cin >> destination;
	int row = linearSearch(destinationNames, destinations, destination);

	if (row == -1)
	{
		cout << "Destination not found!" << endl;
		return;
	}

	cout << "Enter activity name: ";
	cin >> activity;

	int column = linearSearch(activityNames, ACTIVITIES, activity);

	if (column == -1)
	{
		cout << "Activity not found!" << endl;
		return;
	}

	cout << "Rate: Rs. "
		<< activityCost[row][column]
		<< " per person" << endl;
}
int linearSearch(string activityName[], int ACTIVITIES, string activity)
{
	for (int i = 0; i < ACTIVITIES; i++)
	{
		if (activityName[i] == activity)
		{
			return i;
		}
	}
	return -1;

}