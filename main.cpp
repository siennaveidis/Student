/*Sienna Veidis
COP 3330 sect 5
Assignment 6
Main program that implements Student class file and StudentList class file*/
#include "studentlist.h"
#include <cctype>
#include <cstring>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;
int main ()
{

    StudentList list;
    cout<<"          *** Student List menu ***\n";
    cout<<"    I       Import students from a file\n";
    cout<<"    S       Show student list (brief)\n";                        //prints menu
    cout<<"    E       Export a grade report (to file)\n";
    cout<<"    M       Show this Menu\n";
    cout<<"    Q       Quit Program\n";

    char choice;
    string infile,outfile;
    do 
    {
        cout<<"Enter choice: "<<endl;
        cin>>choice;
        switch (choice)
        {
            case 'i':
            case 'I': cout<<"Enter file name: "<<endl;                         //prompt and read in
                        cin>>infile;
                        list.ImportFile(infile.c_str());                       //converts sting to c string to use as function param
                        break;


            case 's':
            case 'S': list.ShowList();                                      //show list func
                    break;

            case 'e':
            case 'E': cout<<"Enter file name: "<<endl;                         //prompt and read in
                        cin>>outfile;
                    list.CreateReportFile(outfile.c_str());                 //converts sting to c string to use as function param
                    break;

            case 'm':
            case 'M':cout<<"          *** Student List menu ***\n";
                        cout<<"    I       Import students from a file\n";
                        cout<<"    S       Show student list (brief)\n";
                        cout<<"    E       Export a grade report (to file)\n";                  //prints menu
                        cout<<"    M       Show this Menu\n";
                        cout<<"    Q       Quit Program\n";
                        break;

            case 'q':
            case 'Q': cout<<"Bye"<<endl;
                    break;
            default: cout<<"Invalid choice."<<endl;

        }

    } while (choice != 'q' && choice != 'Q');



    return 0;
}