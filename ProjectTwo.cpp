// Name: ProjectTwo.cpp
// Developer: Preston Hayes

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Holds the information for one course
struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;   // course numbers only
};

// One node in the binary search tree
struct Node {
    Course course;
    Node* left;
    Node* right;

    Node(const Course& aCourse) : course(aCourse), left(nullptr), right(nullptr) {}
};

//============================================================================
// Binary search tree, ordered by course number
//============================================================================
class CourseTree {
private:
    Node* root;

    void addNode(Node* node, const Course& course);
    void inOrder(Node* node) const;
    Node* removeNode(Node* node, const string& courseNumber);
    Node* minNode(Node* node) const;
    void destroy(Node* node);
    void collectNodes(Node* node, vector<const Course*>& courses) const;

public:
    CourseTree() : root(nullptr) {}
    ~CourseTree() { destroy(root); }
    CourseTree(const CourseTree&) = delete;              // the tree owns its nodes, so no copying
    CourseTree& operator=(const CourseTree&) = delete;

    void clear() { destroy(root); root = nullptr; }

    void insert(const Course& course);
    void remove(const string& courseNumber);
    const Course* search(const string& courseNumber) const;
    void printAll() const;
    bool isEmpty() const { return root == nullptr; }
    vector<const Course*> allCourses() const;
};

// Walks down the tree and attaches the new course in the right spot
void CourseTree::addNode(Node* node, const Course& course) {
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        } else {
            addNode(node->left, course);
        }
    } else {
        if (node->right == nullptr) {
            node->right = new Node(course);
        } else {
            addNode(node->right, course);
        }
    }
}

void CourseTree::insert(const Course& course) {
    if (root == nullptr) {
        root = new Node(course);
    } else {
        addNode(root, course);
    }
}

// Left, then node, then right gives alphanumeric order
void CourseTree::inOrder(Node* node) const {
    if (node == nullptr) {
        return;
    }
    inOrder(node->left);
    cout << node->course.courseNumber << ", " << node->course.title << endl;
    inOrder(node->right);
}

void CourseTree::printAll() const {
    inOrder(root);
}

// Finds the smallest node in a subtree (used when removing a node with two children)
Node* CourseTree::minNode(Node* node) const {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// Removes a course and returns the new root of that subtree
Node* CourseTree::removeNode(Node* node, const string& courseNumber) {
    if (node == nullptr) {
        return nullptr;
    }

    if (courseNumber < node->course.courseNumber) {
        node->left = removeNode(node->left, courseNumber);
    } else if (courseNumber > node->course.courseNumber) {
        node->right = removeNode(node->right, courseNumber);
    } else {
        // No children
        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            return nullptr;
        }
        // One child
        if (node->left == nullptr) {
            Node* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == nullptr) {
            Node* temp = node->left;
            delete node;
            return temp;
        }
        // Two children: copy the smallest course on the right, then remove that one
        Node* temp = minNode(node->right);
        node->course = temp->course;
        node->right = removeNode(node->right, temp->course.courseNumber);
    }
    return node;
}

void CourseTree::remove(const string& courseNumber) {
    root = removeNode(root, courseNumber);
}

// Returns a pointer to the course, or nullptr if it is not in the tree
const Course* CourseTree::search(const string& courseNumber) const {
    Node* current = root;
    while (current != nullptr) {
        if (courseNumber == current->course.courseNumber) {
            return &current->course;
        }
        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return nullptr;
}

void CourseTree::collectNodes(Node* node, vector<const Course*>& courses) const {
    if (node == nullptr) {
        return;
    }
    collectNodes(node->left, courses);
    courses.push_back(&node->course);
    collectNodes(node->right, courses);
}

vector<const Course*> CourseTree::allCourses() const {
    vector<const Course*> courses;
    collectNodes(root, courses);
    return courses;
}

// Frees every node so the program does not leak memory
void CourseTree::destroy(Node* node) {
    if (node == nullptr) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;
}

// Helper functions

// Removes spaces, tabs, and line endings from both ends of a string
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Makes a copy of the text in upper case so lookups ignore case
string toUpper(string text) {
    for (size_t i = 0; i < text.size(); i++) {
        text[i] = static_cast<char>(toupper(static_cast<unsigned char>(text[i])));
    }
    return text;
}

// Splits one line of the file on commas. Empty fields (like trailing commas) are kept
// here and skipped later when the prerequisites are read.
vector<string> splitLine(const string& line) {
    vector<string> fields;
    string field;
    stringstream stream(line);
    while (getline(stream, field, ',')) {
        fields.push_back(trim(field));
    }
    return fields;
}

// Turns one line of the file into a Course. Returns false if the line is not usable.
bool parseLine(const string& line, Course& course) {
    vector<string> fields = splitLine(line);

    // Every line needs at least a course number and a title
    if (fields.size() < 2 || fields[0].empty() || fields[1].empty()) {
        return false;
    }

    course.courseNumber = toUpper(fields[0]);
    course.title = fields[1];
    course.prerequisites.clear();

    for (size_t i = 2; i < fields.size(); i++) {
        if (!fields[i].empty()) {
            course.prerequisites.push_back(toUpper(fields[i]));
        }
    }
    return true;
}

// Checks that every prerequisite is a course in the tree. Courses with a prerequisite
// that does not exist are reported and removed. Returns true only if everything was valid.
bool validatePrerequisites(CourseTree& tree) {
    vector<string> badNumbers;
    vector<const Course*> courses = tree.allCourses();

    for (size_t i = 0; i < courses.size(); i++) {
        for (size_t j = 0; j < courses[i]->prerequisites.size(); j++) {
            if (tree.search(courses[i]->prerequisites[j]) == nullptr) {
                cout << "Error: " << courses[i]->courseNumber << " lists prerequisite "
                     << courses[i]->prerequisites[j] << ", which is not in the file." << endl;
                badNumbers.push_back(courses[i]->courseNumber);
                break;   // one bad prerequisite is enough to flag the course
            }
        }
    }

    // Remove after the loop so the pointers above stay valid while checking
    for (size_t i = 0; i < badNumbers.size(); i++) {
        tree.remove(badNumbers[i]);
    }
    return badNumbers.empty();
}

// Reads the file into the tree. Returns false if the file could not be opened.
// Sets hadErrors to true if any line or prerequisite was bad.
bool loadCourses(const string& fileName, CourseTree& tree, bool& hadErrors) {
    ifstream file(fileName.c_str());
    if (!file.is_open()) {
        return false;
    }

    hadErrors = false;
    string line;
    int lineNumber = 0;

    // First pass: read each line and add the course to the tree
    while (getline(file, line)) {
        lineNumber++;
        if (trim(line).empty()) {
            continue;   // skip blank lines
        }

        Course course;
        if (!parseLine(line, course)) {
            cout << "Error: line " << lineNumber << " is missing a course number or title." << endl;
            hadErrors = true;
            continue;
        }
        if (tree.search(course.courseNumber) != nullptr) {
            cout << "Error: " << course.courseNumber << " appears more than once. Keeping the first one." << endl;
            hadErrors = true;
            continue;
        }
        tree.insert(course);
    }
    file.close();

    // Second pass: every prerequisite has to be a course we loaded
    if (!validatePrerequisites(tree)) {
        hadErrors = true;
    }
    return true;
}

// Prints one course and its prerequisites
void printCourse(const CourseTree& tree, const string& courseNumber) {
    const Course* course = tree.search(courseNumber);
    if (course == nullptr) {
        cout << courseNumber << " was not found." << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->title << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites: ";
    for (size_t i = 0; i < course->prerequisites.size(); i++) {
        if (i > 0) {
            cout << ", ";
        }
        cout << course->prerequisites[i];
    }
    cout << endl;

    // Also show the title of each prerequisite
    for (size_t i = 0; i < course->prerequisites.size(); i++) {
        const Course* prereq = tree.search(course->prerequisites[i]);
        if (prereq != nullptr) {
            cout << "   " << prereq->courseNumber << ", " << prereq->title << endl;
        }
    }
}

void printMenu() {
    cout << endl;
    cout << "   1. Load Data Structure." << endl;
    cout << "   2. Print Course List." << endl;
    cout << "   3. Print Course." << endl;
    cout << "   9. Exit" << endl;
    cout << endl;
}

// Main

int main() {
    CourseTree tree;
    bool dataLoaded = false;   // true once the tree holds at least one course
    string choice;

    cout << "Welcome to the course planner." << endl;

    while (true) {
        printMenu();
        cout << "What would you like to do? ";
        if (!getline(cin, choice)) {
            break;   // input ended, so stop instead of looping forever
        }
        choice = trim(choice);

        if (choice == "1") {
            cout << "Enter the file name: ";
            string fileName;
            getline(cin, fileName);
            fileName = trim(fileName);

            // Start fresh so loading twice does not create duplicates
            tree.clear();
            bool hadErrors = false;
            if (!loadCourses(fileName, tree, hadErrors)) {
                cout << "Could not open " << fileName << "." << endl;
                dataLoaded = false;
            } else {
                dataLoaded = !tree.isEmpty();
                if (hadErrors) {
                    cout << "The file had errors. Courses with errors were left out." << endl;
                }
                if (dataLoaded) {
                    cout << "Data loaded." << endl;
                }
            }
        } else if (choice == "2") {
            if (!dataLoaded) {
                cout << "Please load the data first (option 1)." << endl;
            } else {
                cout << "Here is a sample schedule:" << endl << endl;
                tree.printAll();
            }
        } else if (choice == "3") {
            if (!dataLoaded) {
                cout << "Please load the data first (option 1)." << endl;
            } else {
                cout << "What course do you want to know about? ";
                string courseNumber;
                getline(cin, courseNumber);
                courseNumber = toUpper(trim(courseNumber));
                if (courseNumber.empty()) {
                    cout << "You need to enter a course number." << endl;
                } else {
                    printCourse(tree, courseNumber);
                }
            }
        } else if (choice == "9") {
            cout << "Thank you for using the course planner!" << endl;
            break;
        } else {
            cout << choice << " is not a valid option." << endl;
        }
    }

    return 0;
}
