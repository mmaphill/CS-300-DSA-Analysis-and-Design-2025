// ============================================================================
//  Project Two: CS 300 DSA: Analysis and Design 2025
//  File: ProjectTwo.cpp (Advising Assistance Program)
//  Description: write an application so department advisors can use it to help
//  when they talk with students
//  Author: Phill Nunez
//  Created: 8/12/2025
// ============================================================================

#include <iostream> // include standard input/output stream library
#include <climits> // include limits library for UINT_MAX
#include <string> // include string library for string manipulation
#include <time.h> // include time library for time manipulation
#include <vector> // include vector library for dynamic array
#include <fstream> // include file stream library for file operations
#include <sstream> // include string stream library for string manipulation
#include <set> // include set library for unique collections
#include <functional> // include functional library for hash functions
#include <algorithm> // include algorithm library for algorithms like sort, find, etc.

using namespace std; // use the standard namespace to avoid prefixing std::

// ============================================================================
// Global definitions visible to all methods and classes
// ============================================================================

const unsigned int DEFAULT_SIZE = 179;

// define a structure to hold the course data
struct Course {
	string courseNumber;
	string courseName;
	vector<string> coursePrerequisites;
};

// ============================================================================
//  Hash Table Class definition
// ============================================================================

// Define a class containing data members and methods to 
// implement a hash table with chaining
class HashTable {
private:
	// Define structures to hold Course data
	struct Node {
		Course course; // course data
		unsigned int key; // hash key for the course
		Node* next; // pointer to the next node in the linked list

		// default constructor
		Node() {
			key = UINT_MAX; // use UINT_MAX to indicate an empty node
			next = nullptr; // initialize next pointer to nullptr
		}

		// initialize with a course
		Node(Course aCourse) : Node() {
			course = aCourse; // assign the course data
		}

		// intialize with a course and a key
		Node(Course aCourse, unsigned int aKey) : Node(aCourse) {
			key = aKey; // assign the key
		}
	};

	vector<Node> nodes; // vector of nodes to hold the hash table entries

	unsigned int tableSize = DEFAULT_SIZE; // size of the hash table

	unsigned int hash(const string& keyStr); // hash function to compute the hash key for a given string

public:
	HashTable(); // Default constructor initializes the hash table with default size
	HashTable(unsigned int size); // Constructor with size parameter to initialize the hash table with a specific size
	virtual ~HashTable(); // Destructor to clean up the hash table
	void loadCourseData(vector<Course>& courses, string filePath); // Load course data from a file into the hash table
	void Insert(Course course); // Insert a course into the hash table
	void PrintAll(); // Print all courses in the hash table
	Course Search(string courseNumber); // Search for a course by course number in the hash table
	bool isEmpty() const; // Check if the hash table is empty
};

// Deafault constructor
HashTable::HashTable() {
	nodes.resize(tableSize); // resize table nodes to default size
}

// Constructor with size parameter
HashTable::HashTable(unsigned int size) {
	// resize table nodes
	this->tableSize = size; // set the table size
	nodes.resize(tableSize); // resize the nodes vector to the specified size
}

// Destructor
HashTable::~HashTable() {
	for (unsigned int i = 0; i < nodes.size(); i++) {
		Node* node = nodes[i].next; // get the next node in the linked list
		// delete the nodes in the linked list
		while (node != nullptr) {
			Node* temp = node; // store the current node
			node = node->next; // move to the next node
			delete temp; // delete the current node
		}
	}
}

unsigned int HashTable::hash(const string& keyStr) {  
    std::hash<std::string> str_hash; // Use fully qualified name for hash  
	return str_hash(keyStr) % tableSize;  // Compute the hash key for the given string and return it modulo the table size
}

// Load course data from a file
void HashTable::loadCourseData(vector<Course>& courses, string filePath) {
	cout << "Loading course data from file: " << filePath << endl;
	// open file
	ifstream file(filePath);
	if (!file.is_open()) {
		cerr << "Error opening file: " << filePath << endl;
		return;
	}
	vector<vector<string>> rawLines; // temporary storage for raw lines
	set<string> validCourseNumbers; // set to hold valid course numbers

	string line; // read each line from the file
	while (getline(file, line)) {
		stringstream ss(line);
		string token;
		vector<string> attributes;

		while (getline(ss, token, ',')) {
			attributes.push_back(token); // split the line by commas and store each attribute
		}
		if (!attributes.empty()) {
			// store the first attribute in the set of valid course numbers
			validCourseNumbers.insert(attributes[0]);
		}
		
		if (attributes.size() > 1) {
			rawLines.push_back(attributes); // if the line has more than one attribute, store it in rawLines
		}
		else {
			cout << "Error: Invalid entry. Line skipped." << endl; // if the line has only one attribute, it is considered invalid
		}
	}
	// close the file
	file.close();

	// Build Course objects
	for (auto& attributes : rawLines) {
		string courseNumber = attributes[0]; // first attribute is the course number
		string courseName = attributes[1]; // second attribute is the course name
		vector<string> prerequisites; // vector to hold prerequisites

		// if there are more than two attributes, the rest are prerequisites
		if (attributes.size() > 2) {
			// iterate through the attributes starting from the third one
			for (unsigned int i = 2; i < attributes.size(); ++i) {
				string prereq = attributes[i]; // get the prerequisite
				if (validCourseNumbers.count(prereq)) {
					prerequisites.push_back(prereq); // if the prerequisite is a valid course number, add it to the prerequisites vector
				}
			}
		}
		Course c{ courseNumber, courseName, prerequisites }; // create a Course object with the course number, name, and prerequisites
		courses.push_back(c); // add the Course object to the courses vector
		Insert(c); // insert the Course object into the hash table
	}
}

// Insert a course into the hash table
void HashTable::Insert(Course course) {
	// key for given course
	unsigned int key = hash(course.courseNumber);
	// retrieve node using key
	Node* current = &nodes[key];
	// if no entry found for the key
	if (current == nullptr) {
		// assign this node to the key position
		Node* newNode = new Node(course, key);
		nodes.insert(nodes.begin() + key, (*newNode));
	}
	// else if node is not used
	else {
		if (current->key == UINT_MAX) {
			// assign the old node key to UINT_MAX, set to key, set old node
			// next to null pointer
			current->key = key;
			current->course = course;
		}
		// else find the next open node
		else {
			// add newNode to end
			while (current->next != nullptr) {
				current = current->next;
			}

			// create a new node for the new course and append it to the end of the list
			current->next = new Node(course, key);
		}
	}
}

// Print all courses
void HashTable::PrintAll() {
	vector<Course> courses; // vector to hold courses
	for (unsigned int i = 0; i < nodes.size(); ++i) {
		Node* node = &nodes[i];
		// if the node is not empty
		if (node->key != UINT_MAX) {
			// add the course to the vector
			courses.push_back(node->course);
			// traverse the HashTable linked list
			Node* nextNode = node->next;
			// while next node is not equal to nullptr
			while (nextNode != nullptr) {
				// add the course to the vector
				courses.push_back(nextNode->course);
				// move to the next node
				nextNode = nextNode->next;
			}
		}
	}

	// sort the courses alphanumerically by course number 
	sort(courses.begin(), courses.end(), [](const Course& a, const Course& b) {
		return a.courseNumber < b.courseNumber;
		});

	// print the courses
	for (const auto& course : courses) {
		cout << course.courseNumber << ": " << course.courseName << " | Prerequisites: ";
		for (unsigned int j = 0; j < course.coursePrerequisites.size(); ++j) {
			cout << course.coursePrerequisites[j];
			if (j < course.coursePrerequisites.size() - 1) cout << ", ";
		}
		cout << endl;
	}
}

// Search for a course by course number
Course HashTable::Search(string courseNumber)
{
	Course course;
	// create a key from the course number
	unsigned key = hash(courseNumber);
	Node* node = &(nodes.at(key));
	// if entry found for the key
	if (node != nullptr && node->key != UINT_MAX && node->course.courseNumber.compare(courseNumber) == 0) {
		// return node course
		return node->course;
	}

	// if no entry found for the  key
	if (node == nullptr || node->key == UINT_MAX) {
		//return course
		return course;
	}
	// while node note equal to nullptr
	while (node != nullptr) {
		// if the current node matches, return it
		if (node->key != UINT_MAX && node->course.courseNumber.compare(courseNumber) == 0) {
			return node->course;
		}
		// node is equal to next node
		node = node->next;
	}
	// if no match found, return an empty course
	return course;
}

// boolean to check to see if the table is empty
bool HashTable::isEmpty() const {
	for (unsigned int i = 0; i < nodes.size(); ++i) {
		if (nodes[i].key != UINT_MAX) {
			return false; // found a non-empty node
		}
	}
	// if nothing was initialized, return true
	return true;
}

// ============================================================================
// Static methods used for testing
// ============================================================================

void displayCourse(Course course) {
	cout << course.courseNumber << ": "
		<< course.courseName << " | Prerequisites: ";
	for (unsigned int j = 0; j < course.coursePrerequisites.size(); ++j) {
		cout << course.coursePrerequisites[j];
		if (j < course.coursePrerequisites.size() - 1) cout << ", ";
	}
	cout << endl;
}

int main() {
	vector<Course> courses; // vector to hold course data
	HashTable* courseTable; // pointer to the hash table that will hold the courses
	Course course; // course to hold the search result
	courseTable = new HashTable(); // create a new hash table
	string filePath; // "CS 300 ABCU_Advising_Program_Input.csv"
	int choice = 99; // variable to hold user choice
	string searchNumber; // variable to hold course number to search for
	clock_t ticks; // variable to hold the start time for performance measurement

	while (choice != 9) {
		cout << endl << "Advising Assistance Program Menu" << endl;
		cout << "1. Load Course Data" << endl;
		cout << "2. Print All Courses" << endl;
		cout << "3. Find Course by Course Number" << endl;
		cout << "9. Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;
		
		// Validate user input
		switch (choice) {
		case 1: // Load course data from a file
			cout << endl << "Enter the file name to load course data: ";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			getline(cin, filePath);
			ticks = clock(); // start the timer
			courseTable->loadCourseData(courses, filePath);
			ticks = clock() - ticks; // stop the timer
			cout << "Time: " << ticks << " clock ticks." << endl; // display clock ticks
			cout << "Time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds." << endl; // display seconds
			break;
		case 2: // Print all courses
			cout << endl;
			if (!courseTable->isEmpty()) {
				cout << "Courses loaded: " << courses.size() << endl;
				courseTable->PrintAll(); // print all courses
			}
			else {
				cout << "No courses loaded. Please load course data file" << endl;
			}
			break;
		case 3: // Find a course by course number
			cout << endl;
			if (!courseTable->isEmpty()) {
				cout << "Enter a Course Number to search for: ";
				cin.ignore(numeric_limits<streamsize>::max(), '\n'); // ignore any remaining characters in the input buffer
				getline(cin, searchNumber); // read the course number from user input
				ticks = clock(); // start the timer
				course = courseTable->Search(searchNumber); // search for the course in the hash table
				// if the course is found, display it
				if (!course.courseNumber.empty()) {
					displayCourse(course); // display the course details
				}
				else {
					cout << "Courese Number " << searchNumber << " not found." << endl; // if the course is not found, display a message
				}
				ticks = clock() - ticks; // stop the timer
				cout << "Time: " << ticks << " clock ticks." << endl; // display clock ticks
				cout << "Time: " << ticks * 1.0 / CLOCKS_PER_SEC << " seconds." << endl; // display seconds
			}
			else {
				cout << "No courses loaded. Please load course data file" << endl; // if no courses are loaded, display a message
			}
			break;
		default: // Invalid choice
			if (choice != 9) {
				cout << "Please enter one of the menu options." << endl;
			}
			break;
		}
	}

	delete courseTable;
	return 0;
}