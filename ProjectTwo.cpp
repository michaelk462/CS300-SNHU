//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Michael King
// Version     : 1.0
// Description : Advising Assistance program developed for ABCU advisors 
//============================================================================

// Including standard Libraries
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Initialize global objects and variables
struct Course {
	string courseNumber; //course number
	string courseName; //course name
	vector<string> coursePrereqs; //course prereqs vector
}; //end struct
vector<Course> courses; //course vector

// Load Data Structure method
void LoadDataStructure() {

	// Define file variable and get file name
	string fileName = "ABCU_Advising_Program_Input.txt";

	// Open file
	ifstream infile;
	infile.open(fileName);

	// Insert data into courses
	if (infile.is_open()) {
		string line; //line from file

		// Read file line by line using while loop
		while (getline(infile, line)) {
			vector <string> tokens;
			string token;
			stringstream ss(line);

			// Get token at ','
			while (getline(ss, token, ',')) {
				tokens.push_back(token);
			}//end while

			// Create new course and add data from file
			Course newCourse = Course();
			newCourse.courseNumber = tokens[0];
			newCourse.courseName = tokens[1];

			// If course prerequisites exist, add to course
			if (tokens.size() > 2) {
				for (int i = 2; i < tokens.size(); i++) {
					newCourse.coursePrereqs.push_back(tokens[i]);
				}//end for
			}//end if

			// Add new course to course vector
			courses.push_back(newCourse);
		}//end while
		//output message if data structure is loaded
		cout << "Data Structure loaded successfully!" << endl;
	}//end if
	else {// if there is no file, output error message
		cout << "Error: File not found. Please check file path." << endl;
	}//end if

	infile.close();
}//end function

// Print Course List method
void PrintCourseList() {

	// Validate data loaded from file
	if (courses.size() > 0) {

		// Sort courses alphanumerically
		for (int i = 0; i < courses.size() - 1; i++) {
			for (int j = 0; j < courses.size() - i - 1; j++) {
				if (courses[j].courseNumber > courses[j + 1].courseNumber) {
					swap(courses[j + 1], courses[j]);
				}//end if
			}//end for
		}//end for

		// Loop to print courses number and name
		cout << "Here is a sample schedule:" << endl;
		cout << endl;
		for (int i = 0; i < courses.size(); i++) {

			//Print course number
			cout << courses[i].courseNumber << ", ";

			//Print course name
			cout << courses[i].courseName << endl;
		}//end for
	}
	else { //outputs error message if data is not loaded
		cout << "Error: Please load course data first." << endl;
	}//end if
}//end function

// Print Course method
void PrintCourse(Course course) {

	// Validate data loaded from file
	if (courses.size() > 0) {
		string courseInput;
		bool courseFound = false;
		
		//asks user for course
		cout << "What course do you want to know about? ";
		cin >> courseInput;

		// Converts lowercase input to uppercase
		transform(courseInput.begin(), courseInput.end(), courseInput.begin(), ::toupper);

		// Loop through courses to find courseInput match
		for (const Course course : courses) {
			if (course.courseNumber == courseInput) {
				// Changing courseFound to true if input matches the list 
				courseFound = true;
				int prereqSize = course.coursePrereqs.size();

				// Prints the course number, name and prerequisites
				cout << course.courseNumber << ", ";
				cout << course.courseName << endl;
				cout << "Prerequisites: ";

				// Check for course prerequisites
				// If found, print prerequisites
				// If none, print "None"
				if (course.coursePrereqs.empty()) {
					cout << "None" << endl;
				}
				else {
					// Loop through course prerequisites
					for (int j = 0; j < prereqSize - 1; j++) {
						cout << course.coursePrereqs[j] << ", ";
					}//end for

					// Eliminate comma from last entry
					cout << course.coursePrereqs[prereqSize - 1];
					cout << endl;
				}//end if
			}//end if
		}//end for

		// Course input validation
		// outputs error message if course is not valid
		if (courseFound == false) {
			cout << "Invalid Course. Please try again." << endl;
		}
	}//end if
	else { // outputs error message if data structure is not loaded
		cout << "Error: Please load data structure first." << endl;

	}//end if
}//end function

// main method
int main(int argc, char* argv[]) {

	int choice = 0;
	bool goodInput;
	Course course;

	// Program title
	cout << "Welcome to the course planner." << endl;

	// User input validation
	// outputs error message if input is not valid
	while (choice != 9) {
		cout << endl;
		cout << "  1. Load Data Structure." << endl;
		cout << "  2. Print Course List." << endl;
		cout << "  3. Print Course." << endl;
		cout << "  9. Exit" << endl;
		cout << endl;
		cout << "What would you like to do? "; //asks user for input

		try {
			cin >> choice;

			if ((choice > 0 && choice < 4) || (choice == 9)) {// limit the user menu inputs to good values
				goodInput = true;
			}

			else {//throw error for catch
				goodInput = false;
				throw 1;
			}

			switch (choice) {

			case 1: //Calls method to load a data structure
				LoadDataStructure();
				break;

			case 2: //Calls method to print a list of courses
				PrintCourseList();
				break;

			case 3: //Calls method to print course information
				PrintCourse(course);
				break;

			case 9: //Exits the application
				exit;
				break;

			default:
				throw 2;

			}
		}

		catch (int err) { // outputs error message if input is not valid
			cout << choice << " is not a valid option." << endl;
		}

		//need to clear the cin operator of extra input
		// e.g., 9 9, or any errors generated by bad input, e.g., 'a'
		cin.clear();
		cin.ignore();

	}//end while

	// outputs message if user exits the program
	cout << "Thank you for using the course planner!" << endl;
	return 0;

}//end main