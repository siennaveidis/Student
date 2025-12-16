/*Sienna Veidis
COP 3330 sect 5
Assignment 6
Headder file for Student class that creates parent class student and derived classes bio, theater, and compsci. 
Has features neccessary for producing grade reports*/
class Student
{
    public:
    virtual double finalAvg() = 0;
    Student(char * f, char * l);                        //constructor

    const char * getFirst();
    const char * getLast();
    const char * getCourse();                           //getters
    virtual int getFinal() = 0;

    protected:

    char firstName[20];                                 //member data
    char lastName[20];
    char course[17];
};

class Biology : public Student
{
    public:
    double finalAvg();
    Biology(char * last, char * first, int L, int t1, int t2, int t3, int F);               //constructor     
    int getFinal();

    private:

    int labGrade, bioTest1, bioTest2, bioTest3, bioFinal;               //member data
};

class Theater : public Student
{
    public:
    double finalAvg();
    Theater(char * last, char * first, int P, int M, int F);            //constructor
    int getFinal();

    private:

    int participation, theatreMidterm, theatreFinal;                    //member data
};

class ComputerScience : public Student
{
    public:
    double finalAvg();
    ComputerScience(char * last, char * first, double P, int t1, int t2, int F);        //constructor
    int getFinal();

    private:

    int compTest1, compTest2, compFinal;                                        //member data
    double program;
};

