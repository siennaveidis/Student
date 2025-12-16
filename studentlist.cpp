/*Sienna Veidis
COP 3330 sect 5
Assignment 6
Implementation file for StudentList class that creates a dynamically created list of pointers to different kinds of students, reads input from a file, and exports to a file*/
#include "studentlist.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;
StudentList::StudentList()
{
    studentList = new Student * [0];                    //constructor sets up empty list and set currentSize to 0
    currentSize = 0;
}
StudentList::~StudentList()
{
    for (int i =0; i < currentSize; i++)                //destructor iterates through array and deletes each individual pointer
    delete studentList[i];
    delete [] studentList;
}

bool StudentList::ImportFile(const char* filename)
{
    ifstream in;
    in.open(filename);
    if (!in)	
    {
        cout << "Error file does not exist"<<endl;                //error checking
        return false;	        
    }
    int oldSize = currentSize;
    int num;
    in>>num;
    in.ignore();
    //student data
    char localFirstName[20];
    char localLastName[20];
    char localCourse[17];                                                                       //create all local variables to use as paramaters
    char science[8];
    //bio data
    int localLabGrade, localBioTest1, localBioTest2, localBioTest3, localBioFinal;
    //theater data
    int localParticipation, localTheatreMidterm, localTheatreFinal;
    //comp sci
    int localCompTest1, localCompTest2, localCompFinal;
    double localProgram, localProgram1,localProgram2,localProgram3,localProgram4,localProgram5,localProgram6;
    resize(num);

    for (int i = oldSize; i < currentSize; i++)
    {
        in.getline(localLastName, 20, ',');
        in.get();                                           //read in parent member data
        in.getline(localFirstName, 20);
        in.getline(localCourse, 17, ' ');
        
        //based on the course read in it enters one of the following if statements
        if (strcmp(localCourse, "Biology") == 0)
        {
            in>>localLabGrade>>localBioTest1>>localBioTest2>>localBioTest3>>localBioFinal;
            in.ignore();
            studentList[i]= new Biology(localLastName, localFirstName, localLabGrade, localBioTest1, localBioTest2, localBioTest3, localBioFinal); //call bio constructor
        }
        else if ((strcmp(localCourse, "Theater") == 0))
        {
            in>>localParticipation>>localTheatreMidterm>>localTheatreFinal;
            in.ignore();
            studentList[i] = new Theater(localLastName, localFirstName, localParticipation, localTheatreMidterm, localTheatreFinal);     //call theater constructor

        }
        else if ((strcmp(localCourse, "Computer") == 0))
        {
            in>>science;
            in.ignore();
            in>>localProgram1>>localProgram2>>localProgram3>>localProgram4>>localProgram5>>localProgram6>>localCompTest1>>localCompTest2>>localCompFinal;
            in.ignore();
            localProgram = (localProgram1+localProgram2+localProgram3+localProgram4+localProgram5+localProgram6) / 6;
            studentList[i] = new ComputerScience(localLastName, localFirstName,localProgram, localCompTest1, localCompTest2, localCompFinal);   //call compSci constructor
        }


        
    }
        return true;
}
bool StudentList::CreateReportFile(const char* filename)
{
    int a = 0,b= 0,c= 0,d= 0,f= 0;      //variables for tallying number of letter grades earned
    ofstream out;

    out.open(filename);

    if(!out)
    {
        cout<<"Failure to open file"<<endl;                     //error checking
        return false;
    }

    else
    {
        out<<"Student Grade Summary"<<endl;
        out<<"---------------------"<<endl<<endl;
        out<<"\nBIOLOGY CLASS\n"<<endl;
        out<<left<<setw(44)<<"Student"<<left<<setw(7)<<"Final"<<left<<setw(7)<<"Final"<<setw(7)<<"Letter"<<endl;                    //bio header
        out<<left<<setw(44)<<"Name"<<left<<setw(7)<<"Exam"<<left<<setw(7)<<"Avg"<<setw(7)<<"Grade"<<endl;
        out<<"-----------------------------------------------------------------------------------------"<<endl;
        for (int i = 0; i < currentSize; i++)
        {
            //print to file if its a bio student
            if (strcmp(studentList[i]->getCourse(),"Biology") == 0)
            {
                char tempname[43];
                strcpy(tempname, studentList[i]->getFirst());
                strcat(tempname, " ");
                strcat(tempname, studentList[i]->getLast());
                out<<left<<setw(44)<<tempname<<left<<setw(7)<<studentList[i]->getFinal()<<left<<setw(7)<<fixed<<setprecision(2)<<studentList[i]->finalAvg()<<setw(7)<<letter(studentList[i]->finalAvg())<<endl;
            }
            if (tally('A', letter(studentList[i]->finalAvg())) == true)
            ++a;
            else if (tally('B', letter(studentList[i]->finalAvg()))== true)
            ++b;
            else if (tally('C', letter(studentList[i]->finalAvg()))== true)         //goes through entire list and tallies number of each grade
            ++c;
            else if (tally('D', letter(studentList[i]->finalAvg()))== true)
            ++d;
            else if (tally('F', letter(studentList[i]->finalAvg()))== true)
            ++f;
        }
        out<<"\nTHEATER CLASS\n"<<endl;
        out<<left<<setw(44)<<"Student"<<left<<setw(7)<<"Final"<<left<<setw(7)<<"Final"<<setw(7)<<"Letter"<<endl;            //theater header
        out<<left<<setw(44)<<"Name"<<left<<setw(7)<<"Exam"<<left<<setw(7)<<"Avg"<<setw(7)<<"Grade"<<endl;
        out<<"-----------------------------------------------------------------------------------------"<<endl;
        for (int i = 0; i < currentSize; i++)
        {
            //print to file if its a theater student
            if (strcmp(studentList[i]->getCourse(),"Theater") == 0)
            {
                char tempname[43];
                strcpy(tempname, studentList[i]->getFirst());
                strcat(tempname, " ");
                strcat(tempname, studentList[i]->getLast());
                out<<left<<setw(44)<<tempname<<left<<setw(7)<<studentList[i]->getFinal()<<left<<setw(7)<<fixed<<setprecision(2)<<studentList[i]->finalAvg()<<setw(7)<<letter(studentList[i]->finalAvg())<<endl;;
            }
        }
        out<<"\nCOMPSCI CLASS\n"<<endl;
        out<<left<<setw(44)<<"Student"<<left<<setw(7)<<"Final"<<left<<setw(7)<<"Final"<<setw(7)<<"Letter"<<endl;
        out<<left<<setw(44)<<"Name"<<left<<setw(7)<<"Exam"<<left<<setw(7)<<"Avg"<<setw(7)<<"Grade"<<endl;                           //compsci header
        out<<"-----------------------------------------------------------------------------------------"<<endl;
        for (int i = 0; i < currentSize; i++)
        {
            //print to file if its a compsci student
            if (strcmp(studentList[i]->getCourse(),"Computer Science") == 0)
            {
                char tempname[43];
                strcpy(tempname, studentList[i]->getFirst());
                strcat(tempname, " ");
                strcat(tempname, studentList[i]->getLast());
                out<<left<<setw(44)<<tempname<<left<<setw(7)<<studentList[i]->getFinal()<<left<<setw(7)<<fixed<<setprecision(2)<<studentList[i]->finalAvg()<<setw(7)<<letter(studentList[i]->finalAvg())<<endl;
            }
        }

        out<<"\nOVERALL GRADE DISTRIBUTION"<<endl;
        out<<"A: "<<a<<endl;
        out<<"B: "<<b<<endl;
        out<<"C: "<<c<<endl;                                //print out grade distribution
        out<<"D: "<<d<<endl;
        out<<"F: "<<f<<endl;

        return true;
    }
}
void StudentList::ShowList() const
{
    cout<<left<<setw(30)<<"Last"<<left<<setw(30)<<"First"<<left<<setw(30)<<"Course"<<endl;          //header
    cout<<endl;
    for (int i = 0; i < currentSize; i++)                                                           //itterate through array and print each entry
    {
        cout<<left<<setw(30)<<studentList[i]->getLast()<<left<<setw(30)<<studentList[i]->getFirst()<<studentList[i]->getCourse()<<endl;
    }
}

void StudentList::resize(int sz)
{
    Student **temp = new Student * [currentSize + sz];             //dynamically allocated array of new size

        for(int i =0; i < currentSize; i++)
        {
            temp[i] = studentList[i];                  //copy over new array
        }

        delete [] studentList;                         //delete old array
        studentList = temp;   
        currentSize += sz;

}

char StudentList::letter(double n) const
{
    
    if (n >= 90)
    return 'A';
    else if (n >= 80)
    return 'B';                                                         //return letter grade respective to final grade
    else if (n >= 70)
    return 'C';
    else if (n >= 60)
    return 'D';
    else if (n >= 0)
    return 'F';

}

bool StudentList::tally(char letter, char grade) const
{
    if (letter == grade)
    return true;
    else                                                        //helper func to count grades
    return false;
}