/*Sienna Veidis
COP 3330 sect 5
Assignment 6
Headder file for StudentList class that creates a dynamically created list of pointers to different kinds of students, reads input from a file, and exports to a file*/
#include "student.h"
class StudentList
{
public:
   StudentList();		// starts out empty
   ~StudentList();		// cleanup (destructor)

   bool ImportFile(const char* filename);
   bool CreateReportFile(const char* filename);
   void ShowList() const;	// print basic list data

private:

int currentSize;
Student ** studentList = nullptr;                           //member data

char letter(double n) const;
void resize(int sz);                                        //helper functions for print outs and memory management
bool tally(char letter, char grade) const;

};