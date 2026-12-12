STUDENT MANAGEMENT SYSTEM Data Structures (CF216) Project

TEAM MEMBERS 1. Rahma Mohamed Awad - 24030045 
2. Lujain Elsayed Abdelmonem Bayoumi - 25030168

PROJECT DESCRIPTION A simple console-based Student Management System
written in C++. The program allows the user to add, display, search,
update, and delete student records. It can also sort students by average
or ID and display the student with the highest average.

DATA STRUCTURES AND ALGORITHMS 1. Singly Linked List Stores student
records dynamically. Each node contains one student and a pointer to the
next node.

2.  Array Each student record contains a fixed-size array of five
    grades. An array is suitable because every student has exactly five
    grades.

3.  Searching Linear search is used to find a student by ID.

4.  Sorting Bubble sort is used to sort students by average or by ID.

FEATURES - Add a student using an alphanumeric ID. - Prevent duplicate
student IDs. - Enter five grades and calculate the average
automatically. - Display all student records. - Search for a student by
ID. - Update a student’s information. - Delete a student by ID. - Sort
students by average. - Sort students by ID. - Display the student with
the highest average. - Validate grades and handle empty-list and
missing-ID cases.

REQUIREMENTS - A C++ compiler (for example, g++). - Windows, macOS, or
Linux.

HOW TO COMPILE AND RUN Using g++ from the project folder:

    g++ -std=c++11 main.cpp -o StudentManagement

On Windows PowerShell, run:

    .\StudentManagement.exe

On macOS or Linux, run:

    ./StudentManagement

If your compiler uses a different C++ standard or executable name,
adjust the command accordingly.

PROJECT FILES - main.cpp: Main source code for the application. -
README.txt: Project information and instructions.

GITHUB REPOSITORY Repository link: TO BE ADDED AFTER THE PROJECT IS
UPLOADED TO GITHUB.

NOTES - Student IDs are stored as strings, so IDs such as 22P0089 are
supported. - Sorting by ID uses lexicographical (dictionary-style)
order. - The program is a console application; it does not require a
graphical user interface.
