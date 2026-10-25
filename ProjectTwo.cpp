// ABCU Advising Assistance Program - Project Two
// Stores courses in a binary search tree, sorted by course number.
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Course {
    string number;
    string title;
    vector<string> prerequisites;
};

string trim(const string& value) {
    const string whitespace = " \t\r\n";
    size_t start = value.find_first_not_of(whitespace);
    if (start == string::npos) return "";
    size_t end = value.find_last_not_of(whitespace);
    return value.substr(start, end - start + 1);
}

string normalize(string value) {
    value = trim(value);
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return value;
}

vector<string> splitCSV(const string& line) {
    vector<string> fields;
    string field;
    istringstream stream(line);
    while (getline(stream, field, ',')) fields.push_back(trim(field));
    return fields;
}

class CourseTree {
private:
    struct Node {
        Course course;
        Node* left;
        Node* right;
        explicit Node(const Course& c) : course(c), left(nullptr), right(nullptr) {}
    };
    Node* root = nullptr;

    static void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
    static bool insert(Node*& node, const Course& course) {
        if (!node) { node = new Node(course); return true; }
        if (course.number == node->course.number) return false;
        if (course.number < node->course.number) return insert(node->left, course);
        return insert(node->right, course);
    }
    static const Course* find(const Node* node, const string& number) {
        while (node) {
            if (number == node->course.number) return &node->course;
            node = number < node->course.number ? node->left : node->right;
        }
        return nullptr;
    }
    static void printSorted(const Node* node) {
        if (!node) return;
        printSorted(node->left);
        cout << node->course.number << ", " << node->course.title << '\n';
        printSorted(node->right);
    }
    static bool validatePrerequisites(const Node* node, const CourseTree& tree) {
        if (!node) return true;
        bool valid = true;
        for (const string& id : node->course.prerequisites) {
            if (!tree.find(id)) {
                cerr << "Error: " << node->course.number
                     << " references missing prerequisite " << id << ".\n";
                valid = false;
            }
        }
        bool leftValid = validatePrerequisites(node->left, tree);
        bool rightValid = validatePrerequisites(node->right, tree);
        return valid && leftValid && rightValid;
    }
public:
    CourseTree() = default;
    CourseTree(const CourseTree&) = delete;
    CourseTree& operator=(const CourseTree&) = delete;
    ~CourseTree() { clear(); }
    void clear() { destroy(root); root = nullptr; }
    bool insert(const Course& course) { return insert(root, course); }
    const Course* find(const string& number) const { return find(root, normalize(number)); }
    void printSorted() const { printSorted(root); }
    bool validatePrerequisites() const { return validatePrerequisites(root, *this); }
    void swap(CourseTree& other) { std::swap(root, other.root); }
};

bool loadCourses(const string& filename, CourseTree& courses) {
    ifstream file(filename);
    if (!file) {
        cerr << "Error: Cannot open file '" << filename << "'.\n";
        return false;
    }
    CourseTree temporary; // Keep the existing data if a new load fails.
    string line;
    int lineNumber = 0;
    bool valid = true;
    int count = 0;
    while (getline(file, line)) {
        ++lineNumber;
        if (trim(line).empty()) continue;
        vector<string> fields = splitCSV(line);
        if (fields.size() < 2 || fields[0].empty() || fields[1].empty()) {
            cerr << "Error: Invalid course data on line " << lineNumber << ".\n";
            valid = false;
            continue;
        }
        Course course;
        course.number = normalize(fields[0]);
        course.title = fields[1];
        for (size_t i = 2; i < fields.size(); ++i) {
            string prerequisite = normalize(fields[i]);
            if (!prerequisite.empty()) course.prerequisites.push_back(prerequisite);
        }
        if (!temporary.insert(course)) {
            cerr << "Error: Duplicate course " << course.number
                 << " on line " << lineNumber << ".\n";
            valid = false;
        } else {
            ++count;
        }
    }
    if (count == 0) {
        cerr << "Error: File contains no courses.\n";
        return false;
    }
    if (!temporary.validatePrerequisites()) valid = false;
    if (!valid) {
        cerr << "Course data was not loaded. Correct the file and try again.\n";
        return false;
    }
    courses.swap(temporary);
    cout << "Successfully loaded " << count << " courses.\n";
    return true;
}

void printCourseInformation(const CourseTree& courses, const string& number) {
    const Course* course = courses.find(number);
    if (!course) {
        cout << "Course not found: " << normalize(number) << "\n";
        return;
    }
    cout << course->number << ", " << course->title << '\n';
    cout << "Prerequisites: ";
    if (course->prerequisites.empty()) {
        cout << "None\n";
        return;
    }
    for (size_t i = 0; i < course->prerequisites.size(); ++i) {
        if (i) cout << "; ";
        const Course* prerequisite = courses.find(course->prerequisites[i]);
        cout << course->prerequisites[i];
        if (prerequisite) cout << ", " << prerequisite->title;
    }
    cout << '\n';
}

int main() {
    CourseTree courses;
    bool loaded = false;
    string choice;
    cout << "Welcome to the ABCU Advising Assistance Program.\n";
    while (true) {
        cout << "\n1. Load Course Data\n"
             << "2. Print Course List\n"
             << "3. Print Course Information\n"
             << "9. Exit\n"
             << "Enter your choice: ";
        if (!getline(cin, choice)) break;
        choice = trim(choice);
        if (choice == "1") {
            cout << "Enter the course data filename: ";
            string filename;
            if (!getline(cin, filename)) break;
            if (loadCourses(trim(filename), courses)) loaded = true;
        } else if (choice == "2") {
            if (!loaded) cout << "Please load the course data first (option 1).\n";
            else { cout << "\nCourse List:\n"; courses.printSorted(); }
        } else if (choice == "3") {
            if (!loaded) cout << "Please load the course data first (option 1).\n";
            else {
                cout << "Enter course number: ";
                string number;
                if (!getline(cin, number)) break;
                printCourseInformation(courses, number);
            }
        } else if (choice == "9") {
            cout << "Thank you for using the ABCU Advising Assistance Program.\n";
            break;
        } else {
            cout << "Invalid option. Please enter 1, 2, 3, or 9.\n";
        }
    }
    return 0;
}
