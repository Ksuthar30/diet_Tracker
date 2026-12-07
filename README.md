Diet Tracker (C++)

A simple console-based Diet Tracker application developed using C++. It allows users to record meals, track nutritional information, and monitor daily calorie consumption.

Features

- Add meals with date and meal name.
- Record food items with calories, protein, and carbohydrates.
- Display all recorded meals.
- Calculate total daily calorie consumption.
- Compare calories against a daily target of 2,000 kcal.
- Calculate total calories between two dates.
- Save and load meal records using file handling.

Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Structures and Classes
- Arrays and Functions
- File Handling
- Conditional Statements and Loops

How to Run

1. Clone the Repository

git clone <repository-url>

2. Compile the Program

g++ DietTracker.cpp -o DietTracker

3. Run the Program

Windows:

DietTracker.exe

Linux / macOS:

./DietTracker

Application Menu

===== DIET TRACKER =====
1. Add Meal
2. Display Meals
3. Check Daily Calories
4. Calculate Weekly Calories
5. Exit

Data Storage

The application uses a text file ("meals.txt") to save meal records. Previously stored data is automatically loaded when the program starts.

Project Limitations

- Maximum 100 meal records.
- Maximum 10 food items per meal.
- Fixed daily calorie target of 2,000 kcal.
- Nutritional information must be entered manually.

Learning Outcomes

This project helped in understanding:

- C++ structures and classes.
- Encapsulation and constructors.
- Arrays and nested loops.
- Functions and code reusability.
- File handling using "ifstream" and "ofstream".

---

Project Name: Diet Tracker
Programming Language: C++
Application Type: Console-Based
