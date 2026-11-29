#include<iostream>
#include<string>
#include <fstream>
using namespace std;

const int MAX_MEALS = 100;
struct FoodItem
{
 string name;
 double calories;
 double protein;
 double carbContent;
};

struct Meal
{
    string date;
    string mealName;
    FoodItem items[10];
    int itemCount;
};
 
class DietTracker
{
   private:
   Meal meal[MAX_MEALS];
   int mealCount;
   double dailyCalorieTarget;
  
   public:
   DietTracker()
    : mealCount(0), dailyCalorieTarget(2000.0)
{
    cout << "DietTracker initialized!" << endl;
}
  void addMeal();
  void displayMeals();
  double totalCalories(Meal m);
  double dailyCalories(string date);
  void checkCalorieTarget(string date);
  double weeklyCalories(string startDate, string endDate);
  void weeklySummary(string startDate, string endDate);
  void saveMeals();
  void loadMeals();
};

void DietTracker::addMeal()
{
    if (mealCount >= MAX_MEALS)
    {
        cout << "Meal storage is full!" << endl;
        return;
    }

    cout << "\nEnter Date (YYYY-MM-DD): ";
    getline(cin, meal[mealCount].date);

    cout << "Enter Meal Name: ";
    getline(cin, meal[mealCount].mealName);

    cout << "Enter Number of Food Items (1-10): ";
    cin >> meal[mealCount].itemCount;

    cin.ignore();

    for (int i = 0; i < meal[mealCount].itemCount; i++)
    {
        cout << "\nFood Item " << i + 1 << endl;

        cout << "Enter Food Name: ";
        getline(cin, meal[mealCount].items[i].name);

        cout << "Enter Calories: ";
        cin >> meal[mealCount].items[i].calories;

        cout << "Enter Protein: ";
        cin >> meal[mealCount].items[i].protein;

        cout << "Enter Carbohydrates: ";
        cin >> meal[mealCount].items[i].carbContent;

        cin.ignore();
    }

    mealCount++;

    cout << "\nMeal added successfully!" << endl;
}

void DietTracker::displayMeals()
{
    if (mealCount == 0)
    {
        cout << "\nNo meals available!" << endl;
        return;
    }

    for (int i = 0; i < mealCount; i++)
    {
        cout << "\n========== MEAL " << i + 1 << " ==========" << endl;

        cout << "Date: " << meal[i].date << endl;
        cout << "Meal: " << meal[i].mealName << endl;

        for (int j = 0; j < meal[i].itemCount; j++)
        {
            cout << "\nFood: " << meal[i].items[j].name << endl;

            cout << "Calories: " << meal[i].items[j].calories << endl;

            cout << "Protein: " << meal[i].items[j].protein << " g" << endl;

            cout << "Carbohydrates: " << meal[i].items[j].carbContent << " g" << endl;
        }
    }
}

double DietTracker::totalCalories(Meal m)
{
    double total = 0;

    for (int i = 0; i < m.itemCount; i++)
    {
        total = total + m.items[i].calories;
    }

    return total;
}


double DietTracker::dailyCalories(string date)
{
    double total = 0;

    for (int i = 0; i < mealCount; i++)
    {
        if (meal[i].date == date)
        {
            total = total + totalCalories(meal[i]);
        }
    }

    return total;
}


void DietTracker::checkCalorieTarget(string date)
{
    double consumed = dailyCalories(date);

    cout << "\nDaily Calorie Report for " << date << endl;
    cout << "Calorie Target: " << dailyCalorieTarget << endl;
    cout << "Calories Consumed: " << consumed << endl;

    if (consumed < dailyCalorieTarget)
    {
        cout << "You are below your calorie target." << endl;
    }
    else if (consumed == dailyCalorieTarget)
    {
        cout << "You have reached your calorie target." << endl;
    }
    else
    {
        cout << "You have exceeded your calorie target." << endl;
    }
}


double DietTracker::weeklyCalories(string startDate, string endDate)
{
    double total = 0;

    for (int i = 0; i < mealCount; i++)
    {
        if (meal[i].date >= startDate && meal[i].date <= endDate)
        {
            total = total + totalCalories(meal[i]);
        }
    }

    return total;
}


void DietTracker::weeklySummary(string startDate, string endDate)
{
    double total = weeklyCalories(startDate, endDate);

    double average = total / 7;

    cout << "\n===== WEEKLY CALORIE SUMMARY =====" << endl;

    cout << "Start Date: " << startDate << endl;
    cout << "End Date: " << endDate << endl;

    cout << "Total Calories: " << total << endl;
    cout << "Average Daily Calories: " << average << endl;
}



void DietTracker::saveMeals()
{
    ofstream file("meals.txt");

    for (int i = 0; i < mealCount; i++)
    {
        file << meal[i].date << endl;
        file << meal[i].mealName << endl;
        file << meal[i].itemCount << endl;

        for (int j = 0; j < meal[i].itemCount; j++)
        {
            file << meal[i].items[j].name << endl;
            file << meal[i].items[j].calories << endl;
            file << meal[i].items[j].protein << endl;
            file << meal[i].items[j].carbContent << endl;
        }
    }

    file.close();

    cout << "Meals saved to file successfully!" << endl;
}


void DietTracker::loadMeals()
{
    ifstream file("meals.txt");

    if (!file)
    {
        cout << "No saved file found." << endl;
        return;
    }

    while (mealCount < MAX_MEALS &&
           getline(file, meal[mealCount].date))
    {
        getline(file, meal[mealCount].mealName);
        file >> meal[mealCount].itemCount;
        file.ignore();

        for (int j = 0; j < meal[mealCount].itemCount; j++)
        {
            getline(file, meal[mealCount].items[j].name);

            file >> meal[mealCount].items[j].calories;
            file >> meal[mealCount].items[j].protein;
            file >> meal[mealCount].items[j].carbContent;

            file.ignore();
        }

        mealCount++;
    }

    file.close();

    cout << "Meals loaded successfully!" << endl;
}


int main()
{
    DietTracker tracker;

    tracker.loadMeals();

    int choice;

    do
    {
        cout << "\n===== DIET TRACKER =====" << endl;
        cout << "1. Add Meal" << endl;
        cout << "2. Display Meals" << endl;
        cout << "3. Check Daily Calories" << endl;
        cout << "4. Calculate Weekly Calories" << endl;
        cout << "5. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
            case 1:
                tracker.addMeal();
                tracker.saveMeals();
                break;

            case 2:
                tracker.displayMeals();
                break;

            case 3:
            {
                string date;
                cout << "Enter date (YYYY-MM-DD): ";
                getline(cin, date);

                tracker.checkCalorieTarget(date);
                break;
            }

            case 4:
            {
                string startDate, endDate;

                cout << "Enter start date (YYYY-MM-DD): ";
                getline(cin, startDate);

                cout << "Enter end date (YYYY-MM-DD): ";
                getline(cin, endDate);

                cout << "Total calories: "
                     << tracker.weeklyCalories(startDate, endDate)
                     << endl;

                break;
            }

            case 5:
                cout << "Exiting Diet Tracker..." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 5);

    return 0;
}