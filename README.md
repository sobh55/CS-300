# CS 300 Data Structures and Algorithms

## Course Advising Application

A C++ command-line application developed to help academic advisors efficiently manage, search, and retrieve course information and prerequisites.

## Technologies Used

- C++
- Visual Studio
- Git and GitHub
- Binary Search Trees (BST)
- Object-Oriented Programming

## Key Features

- Imports course information from CSV files.
- Stores course records using a binary search tree.
- Displays courses in alphanumeric order using in-order traversal.
- Searches for individual courses and their prerequisites.
- Validates input and detects duplicate course records.
- Detects missing prerequisite references.
- Preserves existing course data when a new file fails validation.
- Implements dynamic memory management and recursive tree operations.

## Technical Skills Demonstrated

- Data structures and algorithms
- Recursive algorithms
- File processing and input validation
- Error handling and debugging
- Runtime complexity analysis
- Software reliability and maintainability

## How to Build and Run

Compile ProjectTwo.cpp using a C++11 or newer compiler:

```bash
g++ -std=c++11 ProjectTwo.cpp -o advising
./advising
```

The application provides an interactive menu for loading course data, displaying sorted courses, and retrieving course information.

## Future Improvements

- Implement a self-balancing binary search tree.
- Expand automated test coverage.
- Improve CSV parsing capabilities.

## Author

Helal Sobh
Bachelor of Science in Computer Science
Southern New Hampshire University
Expected Graduation: April 2027

---

## Portfolio Reflection

### What was the problem you were solving in the projects for this course?

The main problem I worked on in this course was developing a course advising program for ABCU. The program needed to read course information from a file, store the information in a data structure, and allow users to view courses in alphanumeric order. It also needed to display individual course details, including prerequisites. The goal was to create an efficient and organized program that would help academic advisors access course information.

### How did you approach the problem? Consider why data structures are important to understand.

I approached the problem by reviewing the requirements and comparing different data structures, including vectors, hash tables, and binary search trees. Each structure has advantages and disadvantages depending on how information needs to be stored, searched, and sorted. I analyzed their run-time and memory requirements to understand which approach would be most appropriate. This helped me understand why selecting the right data structure is important for software performance and efficiency.

### How did you overcome any roadblocks you encountered while going through the activities or project?

One challenge I experienced was working with file input and ensuring that the course information was read and stored correctly. I also encountered difficulties while implementing and testing sorting algorithms in earlier assignments. I overcame these challenges by reviewing the code, researching the issues, and testing smaller sections of the program. Using Visual Studio and debugging tools helped me identify errors and make corrections. This experience taught me the importance of testing and troubleshooting throughout development.

### How has your work on this project expanded your approach to designing software and developing programs?

This project helped me develop a better understanding of how important planning is before writing code. Instead of immediately starting to program, I learned to analyze the requirements, compare possible solutions, and consider their performance. I also gained experience breaking larger programming problems into smaller functions that could be developed and tested individually. These skills will help me approach future software engineering projects with a more organized development process.

### How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

Throughout this course, I learned that writing functional code is only one part of software development. Code should also be easy to understand, maintain, and update. I improved my approach by using meaningful variable names, organizing my code into functions, and adding comments to explain important sections. I also learned to consider how changes to a program might affect its performance and functionality. Moving forward, I plan to continue applying these practices so my programs are easier to troubleshoot, modify, and expand.
