/*Sienna Veidis
COP 3330 sect 5
Assignment 6
Implementation file for Student class that creates parent class student and derived classes bio, theater, and compsci. 
Has features neccessary for producing grade reports*/
#include <iostream>
#include "student.h"
#include <cctype>
#include <cstring>

Student::Student(char * l, char * f)
{
    strcpy(lastName, l);                            //parent constructor
    strcpy(firstName, f);
}

const char * Student::getFirst() 
{
    return firstName;                                   //accessor for print out
}
const char * Student::getLast() 
{
    return lastName;                                  //accessor for print out
}
const char * Student::getCourse() 
{
    return course;                                  //accessor for print out
}
double Biology::finalAvg()
{
    double avg = (labGrade * .3) + (bioTest1 * .15) + (bioTest2 * .15) +  (bioTest3 * .15) + (bioFinal * .25);          //equation for bio final grade
    return avg;
}

int Biology::getFinal()
{
    return bioFinal;                                    //accessor for print out
}

Biology::Biology(char * last, char * first, int L, int t1, int t2, int t3, int F) : Student (last, first)
{
    strcpy(course, "Biology");

    labGrade = L;
    bioTest1 = t1;
    bioTest2 = t2;                                   //assigns member data
    bioTest3 = t3;
    bioFinal = F;
}

double Theater::finalAvg()
{
    double avg = (participation * .4) + (theatreMidterm * .25) +(theatreFinal * .35);                             //equation for theater final grade
    return avg;
}

int Theater::getFinal()
{
    return theatreFinal;                    //accessor for print out
}

Theater::Theater(char * last, char * first, int P, int M, int F) : Student (last, first)
{
    strcpy(course, "Theater");

    participation = P;
    theatreMidterm = M;                      //assigns member data
    theatreFinal = F;

}

double ComputerScience::finalAvg()
{
    double avg = (program * .3) + (compTest1 * .20) + (compTest2 * .20) +  (compFinal * .30);                     //equation for compsci final grade
    return avg;
}

int ComputerScience::getFinal() 
{
    return compFinal;                           //accessor for print out
}

ComputerScience::ComputerScience(char * last, char * first,double P, int t1, int t2, int F) : Student (last, first)
{
    strcpy(course, "Computer Science");

    program = P;
    compTest1 = t1;                 //assigns member data
    compTest2 = t2;
    compFinal = F;
}