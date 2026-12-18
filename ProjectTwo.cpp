/*
 * Project Two
 *
 * Course: CS-300
 * Student: Z'antha Fischer
 *
 * Description:
 * Advising program using a Binary Search Tree to store,
 * search, and display course information.
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;

// Course structure
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Binary Search Tree node
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(Course aCourse) {
        course = aCourse;
        left = nullptr;
        right = nullptr;
    }
};

// Root node of BST
Node* root = nullptr;

// Function prototypes
void displayMenu();
void loadCourses(string filename);
void insertCourse(Node*& node, Course course);
void printCourseList();
void inOrderTraversal(Node* node);
void printCourseInfo(string courseNumber);
void clearTree(Node* node);
Course searchCourse(Node* node, string courseNumber);
string trim(string value);

int main() {

    int choice = 0;
    string filename;
    string courseNumber;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {

        displayMenu();

        cout << "\nWhat would you like to do? ";
        // Check whether the user entered a valid number
        if (!(cin >> choice)) {

            // Clear the input error
            cin.clear();

            // Remove invalid input from the input buffer
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Please enter a number."
                << endl;

            continue;
        }

        switch (choice) {


        case 1:

            // Remove the leftover newline from the previous menu input
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            // Ask the user for the course data filename
            cout << "Enter file name: ";

            // Read the entire filename, including spaces
            getline(cin, filename);

            // Load the course information into the Binary Search Tree
            loadCourses(filename);

            break;


        case 2:

            printCourseList();
            break;

        case 3:

            cout << "What course do you want to know about? ";
            cin >> courseNumber;

            printCourseInfo(courseNumber);
            break;


        case 9:

            // Release memory allocated for the Binary Search Tree
            clearTree(root);
            root = nullptr;

            // Display the program exit message
            cout << "Thank you for using the course planner!" << endl;
            break;


        default:

            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}

// Displays menu options
void displayMenu() {

    cout << "\n1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit." << endl;
}


// Inserts a course into the Binary Search Tree
void insertCourse(Node*& node, Course course) {

    // Check whether the current position in the tree is empty
    if (node == nullptr) {

        // Create a new node to store the course
        node = new Node(course);
        return;
    }

    // Compare course numbers to determine the correct position
    if (course.courseNumber < node->course.courseNumber) {

        // Insert smaller course numbers into the left subtree
        insertCourse(node->left, course);
    }
    else if (course.courseNumber > node->course.courseNumber) {

        // Insert larger course numbers into the right subtree
        insertCourse(node->right, course);
    }
}


// Searches the BST for a course
Course searchCourse(Node* node, string courseNumber) {

    while (node != nullptr) {

        if (courseNumber == node->course.courseNumber) {
            return node->course;
        }

        if (courseNumber < node->course.courseNumber) {
            node = node->left;
        }
        else {
            node = node->right;
        }
    }

    Course emptyCourse;
    return emptyCourse;
}

// Prints all courses in alphanumeric order
void inOrderTraversal(Node* node) {

    if (node == nullptr) {
        return;
    }

    inOrderTraversal(node->left);

    cout << node->course.courseNumber
        << ", "
        << node->course.courseTitle
        << endl;

    inOrderTraversal(node->right);
}

// Print all courses in alphanumeric order
void printCourseList() {

    if (root == nullptr) {
        cout << "No course data loaded." << endl;
        return;
    }

    cout << "\nHere is a sample schedule:\n" << endl;

    inOrderTraversal(root);
}

// Removes unnecessary spaces from the beginning and end of a string
string trim(string value) {

    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = value.find_last_not_of(" \t\r\n");

    return value.substr(first, last - first + 1);
}

// Loads course information from the input file into the Binary Search Tree
void loadCourses(string filename) {

    // Open the course data file using the filename entered by the user
    ifstream inputFile(filename);

    // Check if the file was opened successfully
    if (!inputFile.is_open()) {
        cout << "Error: Unable to open file." << endl;
        return; // Stop loading if the file cannot be opened
    }

    // Remove previously loaded courses before loading new data
    clearTree(root);
    root = nullptr;

    string line; // Stores each line read from the input file
    int courseCount = 0; // Keeps track of successfully loaded courses

    // Continue reading the file one line at a time
    while (getline(inputFile, line)) {

        // Skip any empty lines in the file
        if (line.empty()) {
            continue;
        }

        // Use a stringstream to separate the comma-delimited values
        stringstream ss(line);

        Course course; // Create a new course object
        string prerequisite; // Temporarily stores each prerequisite

        // Read the course number from the first field
        getline(ss, course.courseNumber, ',');

        // Read the course title from the second field
        getline(ss, course.courseTitle, ',');

        // Remove unnecessary spaces from course information
        course.courseNumber = trim(course.courseNumber);
        course.courseTitle = trim(course.courseTitle);


        // Read any remaining prerequisite course numbers
        while (getline(ss, prerequisite, ',')) {

            // Remove unnecessary spaces from prerequisite numbers
            prerequisite = trim(prerequisite);

            // Store only prerequisites that contain a course number
            if (!prerequisite.empty()) {
                course.prerequisites.push_back(prerequisite);
            }
        }

        // Check that the course number and title are not missing
        if (course.courseNumber.empty() ||
            course.courseTitle.empty()) {

            // Display a warning and skip an invalid course record
            cout << "Warning: Invalid course record skipped."
                << endl;
            continue;
        }

        // Insert the completed course object into the Binary Search Tree
        insertCourse(root, course);

        // Increase the count after successfully inserting a course
        courseCount++;
    }

    // Close the input file after all course records have been read
    inputFile.close();

    // Display the total number of courses loaded into the tree
    cout << courseCount << " courses loaded successfully."
        << endl;
}




// Prints information about a specific course from the Binary Search Tree
void printCourseInfo(string courseNumber) {

    // Convert the entered course number to uppercase for consistent searching
    for (char& letter : courseNumber) {
        letter = static_cast<char>(
            toupper(static_cast<unsigned char>(letter)));
    }

    // Search the Binary Search Tree for the requested course
    Course course = searchCourse(root, courseNumber);

    // Check whether the requested course exists
    if (course.courseNumber.empty()) {
        cout << "\nCourse not found." << endl;
        return;
    }

    // Display the course number and course title
    cout << "\n"
        << course.courseNumber
        << ", "
        << course.courseTitle
        << endl;

    // Check whether the course has any prerequisites
    if (course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    }
    else {

        // Display each prerequisite with its course number and title
        cout << "Prerequisites:" << endl;

        for (const string& prerequisiteNumber : course.prerequisites) {

            // Search for the prerequisite course in the Binary Search Tree
            Course prerequisiteCourse =
                searchCourse(root, prerequisiteNumber);

            // Display the prerequisite number and title if found
            if (!prerequisiteCourse.courseNumber.empty()) {
                cout << prerequisiteCourse.courseNumber
                    << ", "
                    << prerequisiteCourse.courseTitle
                    << endl;
            }
            else {
                // Display a message if prerequisite information is missing
                cout << prerequisiteNumber
                    << ", Course information unavailable"
                    << endl;
            }
        }
    }
}



// Deletes all nodes in the Binary Search Tree to free memory
void clearTree(Node* node) {

    // Check if the current node is empty
    if (node == nullptr) {
        return;
    }

    // Delete all nodes in the left subtree
    clearTree(node->left);

    // Delete all nodes in the right subtree
    clearTree(node->right);

    // Delete the current node after its children
    delete node;
}
