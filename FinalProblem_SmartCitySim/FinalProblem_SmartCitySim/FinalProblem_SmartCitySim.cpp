//Final Problem: Smart City Transportation Simulator
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <string>
using namespace std;

//### GLOBAL VARIABLES ###//
const int startZone_min = 1, startZone_max = 5,
			endZone_min = 1, endZone_max = 5,
			travelHr_min = 0, travelHr_max = 23,
			travelMode_min = 1, travelMode_max = 3;
int startZone, endZone, travelHour, travelMode;
double smartPassBalance = 0.00;

//### GLOBAL POINTER VARIABLES ###//
double* sp_balancePointer = &smartPassBalance;

//### FUNCTION DECLARATIONS ###//
void rechargeSmartPass(double* balancePointer);
void planJourney(double* balancePointer);
double computeJourneyFare(int start_zone, int end_zone, int travel_mode, int travel_hour);
void simulateTraffic();
void displayCityMap();

int main()
{
	//### LOCAL VARIABLES ###//
	bool simulationActive = true;	//Keeps the Simulation Program running until prompted to end by User (inputting 5)
	int userChoice;

	srand(time(0)); //Seeds the RNG once

	do
	{
		cout << "=====================================\n";
		cout << "|Smart CITY TRANSPORTATION SIMULATOR|\n";
		cout << "=====================================\n";
		cout << "|[1] Recharge Smart-Pass            |\n";
		cout << "|[2] Plan a Journey                 |\n";
		cout << "|[3] Simulate Traffic               |\n";
		cout << "|[4] View City Map                  |\n";
		cout << "|[5] Exit                           |\n";
		cout << "=====================================\n";
		cout << "Choose: ";
		cin >> userChoice; 

		switch (userChoice)
		{
			case 1: //[1] Recharge Smart-Pass
				rechargeSmartPass(sp_balancePointer);
				break;

			case 2: //[2] Plan a Journey
				planJourney(sp_balancePointer);
				break;

			case 3: //[3] Simulate Traffic
				simulateTraffic();
				break;

			case 4: //[4] View City Map
				displayCityMap();
				break;

			case 5: //[5] Exit
				cout << "Exiting. Thank you!\n";
				simulationActive = false;
				break;

			default: //Invalid Input Failsafe
				cout << "Invalid Input. Please input 1-5.\n";
				cout << endl;
				break;
		}
		
	} while (simulationActive);
}

//### FUNCTION DEFINITIONS ###//
void rechargeSmartPass(double *balancePointer)
{
	int rechargeAmount;
	cout << fixed << setprecision(2);
	cout << "Current Balance: $" << smartPassBalance << endl;
	cout << "How much would you like to deposit? (>=$5): $";
	cin >> rechargeAmount;

	if (rechargeAmount < 5)
	{
		cout << "Sorry! The minimum amount is $5. Please input $5 or greater: $";
		cin >> rechargeAmount;
	}
	else
	{
		if (rechargeAmount >= 50)
		{
			double bonus = rechargeAmount + (rechargeAmount * 0.1); //+10% Bonus IF the inputted amount is Greater Than & Equal To $50
			*balancePointer += bonus;
		}
		else
		{
			*balancePointer += rechargeAmount;
		}
	}

	cout << fixed << setprecision(2);
	cout << "-----\n";
	cout << "Recharge Successful!\n";
	cout << "- New Balance: $" << smartPassBalance << endl;
	cout << "=====================================\n";
	cout << endl;
}

void planJourney(double* balancePointer)
{
	int payWithPass;
	
	do //Starting Zone Input
	{
		cout << "Please input Starting Zone (1-5): ";
		cin >> startZone;

		if (startZone < startZone_min || startZone > startZone_max)
		{
			cout << "Invalid Input. Please try again.\n";
		}
	} while (startZone < startZone_min || startZone > startZone_max);

	do //Ending Zone Input
	{
		cout << "Please input Ending Zone (1-5): ";
		cin >> endZone;

		if (endZone < endZone_min || endZone > endZone_max)
		{
			cout << "Invalid Input. Please try again.\n";
		}
	} while (endZone < endZone_min || endZone > endZone_max);

	do //Travel Hour Input
	{
		cout << "Please input Travel Hour (0-23): ";
		cin >> travelHour;

		if (travelHour < travelHr_min || travelHour > travelHr_max)
		{
			cout << "Invalid Input. Please try again.\n";
		}
	} while (travelHour < travelHr_min || travelHour > travelHr_max);

	do //Travel Mode Input
	{
		cout << "Please input Travel Mode (1=Bus, 2=Taxi, 3=Metro): ";
		cin >> travelMode;

		if (travelMode < travelMode_min || travelMode > travelMode_max)
		{
			cout << "Invalid Input. Please try again.\n";
		}
	} while (travelMode < travelMode_min || travelMode > travelMode_max);

	double journeyFare = computeJourneyFare(startZone, endZone, travelMode, travelHour);
	int zoneDistance = abs(endZone - startZone);

	cout << "-----\n"; 
	cout << "Would you like to pay with Pass? (1=Yes, 0=No): ";
	cin >> payWithPass;

	do
	{
		switch (payWithPass)
		{
			case 1: //Chooses Yes
			{
				if (*balancePointer >= journeyFare)
				{
					cout << "Fare: -$" << journeyFare << endl;
					*balancePointer -= journeyFare;
					break;
				}
				else
				{
					cout << "Insufficient Balance\n";
					break;
				}
			}
			case 0: //Chooses No
			{
				cout << "Please pay $" << journeyFare << " in cash.\n";
				break;
			}
			default: //Invalid Input
			{
				cout << "Invalid Input. PLease pick 1=Yes or 0=No.\n";
				break;
			}
		}
	} while (payWithPass != 1 && payWithPass != 0);

	if (zoneDistance > 2 && travelHour >= 22)
	{
		cout << "Long-distance night travel. Please be cautious.\n";
	}
}

double computeJourneyFare(int start_zone, int end_zone, int travel_mode, int travel_hour)
{
	double fare;
	
	//Travel Distance Calc.
	int zoneDistance = abs(end_zone - start_zone); 

	//Travel Method: Bus (1)
	if (travel_mode == 1) 
	{
		fare = 2.0 + zoneDistance * 1.0;
	}
	//Travel Method: Taxi (2)
	else if (travel_mode == 2)
	{
		fare = 3.0 + zoneDistance * 2.0;
	}
	//Travel Method: Metro (3)
	else //(travel_mode == 3)
	{
		fare = 2.5 + zoneDistance * 1.5;
	}

	//Peak Hour Logic (7-10 or 17-20)
	if ((travel_hour >= 7 && travel_hour <= 10) || (travel_hour >= 17 && travel_hour <=20))
	{
		fare = fare * 1.25;
	}
	else
	{
		fare = fare * 1;
	}

	return fare;
}

void simulateTraffic()
{
	int trafficDensity = rand() % 100;	//Range of 0-100
	int accidentRisk = rand() % 10;		//Range of 0-10
	int weatherCode = (rand() % 5) + 1; //Range of 1-5
	string weatherOutput;

	switch (weatherCode)
	{
		//Clear Weather (=1)
		case 1:
		{
			weatherOutput = "Clear";
			break;
		}
		//Cloudy Weather (=2)
		case 2:
		{
			weatherOutput = "Cloudy";
			break;
		}
		//Light Rain Weather (=3)
		case 3:
		{
			weatherOutput = "Light Rain";
			break;
		}
		//Heavy Rain Weather (=4)
		case 4:
		{
			weatherOutput = "Heavy Rain";
			break;
		}
		//Stormy Weater (=5)
		case 5:
		{
			weatherOutput = "Stormy";
			break;
		}
	}

	if (trafficDensity > 70 && (weatherCode >= 3 && weatherCode <= 5))
	{
		cout << "Heavy Delays due to " << weatherOutput << " weather and dense traffic.\n";

		if (accidentRisk >= 8)
		{
			cout << "High Risk of Accidents. Proceed with Caution.\n";
		}
	}
	else if (trafficDensity < 30 && weatherCode == 1)
	{
		cout << "Traffic is light and the weather is " << weatherOutput << ". Ideal time to travel.\n";

		if (accidentRisk >= 8)
		{
			cout << "High Risk of Accidents. Proceed with Caution.\n";
		}
	}
	else
	{
		cout << "Moderate Traffic. Drive safely!\n";
	}
}

void displayCityMap()
{	
	cout << "      CITY MAP      \n";
	cout << "+-----------------+\n";
	for (int row = 0; row < 10; row++)
	{
		for (int col = 0; col < 10; col++)
		{
			int mapDisplay = rand() % 99; //Range 0-99

			if (mapDisplay >= 0 && mapDisplay <= 9) //0-9: Bus Stop
			{
				cout << "B ";
			}
			else if (mapDisplay >= 10 && mapDisplay <= 19) //10-19: Metro
			{
				cout << "M ";
			}
			else if (mapDisplay >= 20 && mapDisplay <= 29) //20-29: Traffic Light
			{
				cout << "T ";
			}
			else //30-99: Road
			{
				cout << ". ";
			}
		}
		cout << endl;
	}

	cout << "+-----------------+\n";
	cout << "LEGEND:\n";
	cout << "B=Bus Stop | M=Metro | T=Traffic Light | .=Road\n";
}