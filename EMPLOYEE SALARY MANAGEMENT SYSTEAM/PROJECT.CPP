// EMPLOYEE SALARY MANAGEMENT SYSTEAM
#include <iostream>
#include <fstream>
using namespace std;

class Salary
{
    float basic, allowance, deduction;

public:
        Salary()
    {
        basic     = 0;
        allowance = 0;
        deduction = 0;
    }

        Salary(float b  ,  float a, float d)
    {
        basic     = b;
        allowance = a;
        deduction = d;
    }

        float gross()
    {
        return basic + allowance;
    }

        float net()
    {
        return basic + allowance - deduction;
    }

        void show()
    {
        cout << "Basic Salary  : " << basic     << endl;
        cout << "Allowance     : " << allowance << endl;
        cout << "Deduction     : " << deduction << endl;
        cout << "Gross Salary  : " << gross()   << endl;
        cout << "Net Salary    : " << net()     << endl;
    }

        void save(ofstream &file)
    {
        file << basic     << endl;
        file << allowance << endl;
        file << deduction << endl;
    }
};


class Employee
{
protected:
    int id;
    char name[30]   ,  department[30];
    Salary salary;

public:
    static int count;

        Employee()
    {
        id = 0;
        name[0] = '\0';
        department[0] = '\0';
        count++;
    }

        Employee(int i, char n[], char d[], float b, float a, float de)
    {
        id = i;

        int j = 0;

            while (n[j] != '\0')
        {
            name[j] = n[j];
            j++;
        }

        name[j] = '\0';

        j = 0;

            while (d[j] != '\0')
        {
            department[j] = d[j];
            j++;
        }

        department[j] = '\0';
        salary = Salary(b, a, de);
        count++;
    }

    Employee(const Employee &e)
    {
        id = e.id;
        int j = 0;

            while (e.name[j] != '\0')
        {
            name[j] = e.name[j];
            j++;
        }

        name[j] = '\0';

        j = 0;

            while (e.department[j] != '\0')
        {
            department[j] = e.department[j];
            j++;
        }

        department[j] = '\0';

        salary = e.salary;

        count++;
    }

        virtual ~Employee()
    {
        count--;
    }

        int getId()
    {
        return id;
    }

        void display()
    {
        cout << "ID         : " << id           << endl;
        cout << "Name       : " << name         << endl;
        cout << "Department : " << department   << endl;
        cout << "Net Salary : " << salary.net() << endl;
    }

    virtual void salarySlip() = 0;

        void saveBasic(ofstream &file)
    {
        file << id         << endl;
        file << name       << endl;
        file << department << endl;

        salary.save(file);
    }

    friend void showEmployee(Employee &e);
};

int Employee::count = 0;

void showEmployee(Employee &e)
{
    cout << "\nEmployee Details" << endl;

    cout << "ID         : " << e.id         << endl;
    cout << "Name       : " << e.name       << endl;
    cout << "Department : " << e.department << endl;
}


class PermanentEmployee : public Employee
{
    float bonus;

public:

        PermanentEmployee(int i, char n[], char d[],float b, float a, float de, float bo) : Employee(i, n, d, b, a, de)
    {
        bonus = bo;
    }

        void salarySlip()
    {
        cout << endl;
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~"         << endl;
        cout << "|      Salary  Slip      |"         << endl;
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~"         << endl;
        cout << "Employee Type : Permanent"          << endl;
        cout << "Employee ID   : " << id             << endl;
        cout << "Name          : " << name           << endl;
        cout << "Department    : " << department     << endl;
        salary.show();
        cout << "Bonus         : " << bonus          << endl;
        cout << "Final Salary  : " << salary.net() + bonus << endl;
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~"         << endl;
    }

        void save(ofstream &file)
    {
        file << 1 << endl;

        saveBasic(file);

        file << bonus << endl;
    }
};

class ContractEmployee : public Employee
{
    float contractAmount;

public:

        ContractEmployee(int i, char n[], char d[],float b, float a, float de, float c) : Employee(i, n, d, b, a, de)
    {
        contractAmount = c;
    }

        void salarySlip()
    {   
        cout << endl;
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~"         << endl;
        cout << "|      Salary Slip      |"         << endl;
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~"         << endl;

        cout << "Employee Type : Contract"          << endl;
        cout << "Employee ID   : " << id            << endl;
        cout << "Name          : " << name          << endl;
        cout << "Department    : " << department    << endl;

        salary.show();

        cout << "Contract Pay  : " << contractAmount<< endl;

        cout << "Final Salary  : "
             << salary.net() + contractAmount << endl;
    }

        void save(ofstream &file)
    {
        file << 2 << endl;
        saveBasic(file);
        file << contractAmount << endl;
    }
};

template <class T>
T bigger(T a, T b)
{
    if (a > b)
        return a;
        return b;
}

    class EmployeeSystem
{
    Employee *emp[20];
    int total;

public:

        EmployeeSystem()
    {
        total = 0;

        for (int i = 0; i < 20; i++)
        {
            emp[i] = NULL;
        }
    }

        ~EmployeeSystem()
    {
        for (int i = 0; i < total; i++)
        {
            delete emp[i];
        }
    }

        int findEmployee(int id)
    {
        for (int i = 0; i < total; i++)
        {
            if (emp[i]->getId() == id)
            {
                return i;
            }
        }
        return -1;
    }

        void addEmployee()
    {
            if (total >= 20)
        {
            throw "Employee limit is full";
        }

        int type , id;
        char name[30] , department[30];
        float basic , allowance , deduction , extra;
       
        cout << endl;
        cout << "Enter Employee ID      : ";
        cin >> id;

                    if (findEmployee(id) != -1)
                {
                       throw "Employee ID already exists";
                }

        cout << "Enter Name             : ";
        cin >> name;

        cout << "Enter Department       : ";
        cin >> department;

        cout << "Enter Basic Salary     : ";
        cin >> basic;

        cout << "Enter Allowance        : ";
        cin >> allowance;

        cout << "Enter Deduction        : ";
        cin >> deduction;

        cout << endl;
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
        cout << "|      1. Permanent Employee       |" << endl;
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
        cout << "|      2. Contract Employee        |" << endl;
        cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
        cout << "Enter Type    : ";
        cin >> type;


        if (type == 1)
        {
            cout << "Enter Bonus   : ";
            cin >> extra;

            emp[total] = new PermanentEmployee
                (
                    id,name,department,basic,allowance,deduction,extra
                );
        }

        else if (type == 2)
        {
            cout << "Enter Contract Pay: ";
            cin >> extra;

            emp[total] = new ContractEmployee
                (
                    id,name,department,basic,allowance,deduction,extra
                );
        }

        else
        {
            cout << endl;
            throw "WRONG EMPLOYEE TYPE.";
        }

        total++;
        cout << endl << "EMPLOYEE ADDED SUCCESSFULLY." << endl;
    }

        void showAll()
    {
            if (total == 0)
        {
            cout << endl << "NO EMPLOYEE FOUND." << endl;
            return;
        }

            for (int i = 0; i < total; i++)
        {
            cout << "\n--------------------" << endl;
            emp[i]->display();
        }
    }

        void search()
    {
        int id;

        cout << "Enter Employee ID: ";
        cin >> id;
        cout << endl;
        int pos = findEmployee(id);

            if (pos == -1)
        {
            cout << "Employee not found." << endl;
        }

            else
        {
            emp[pos]->display();
        }
    }

        void salarySlip()
    {
        int id;

        cout << "Enter Employee ID: ";
        cin >> id;
        cout << endl;
        int pos = findEmployee(id);

            if (pos == -1)
        {
            cout << endl << "EMPLOYEE NOT FOUND." << endl;
        }

            else
        {
            emp[pos]->salarySlip();
        }
    }

        void deleteEmployee()
    {
        int id;

        cout << "Enter Employee ID      : ";
        cin >> id;

        int pos = findEmployee(id);

            if (pos == -1)
        {
            cout << "EMPLOYEE NOT FOUND." << endl;
            return;
        }

        delete emp[pos];

            for (int i = pos; i < total - 1; i++)
        {
            emp[i] = emp[i + 1];
        }

        total--;
        emp[total] = NULL;
        cout << "Employee deleted." << endl;
    }

        void saveData()
    {
        ofstream file("employee.txt");

            if (!file)
        {
            throw "File cannot be opened";
        }

        file << total << endl;

           for (int i = 0; i < total; i++)
        {
                PermanentEmployee *p = dynamic_cast<PermanentEmployee *>(emp[i]);

            if (p != NULL)
            {
                p->save(file);
            }

            else
            {
                ContractEmployee *c = dynamic_cast<ContractEmployee *>(emp[i]); 
                c->save(file);
            }
        }
        file.close();
        cout << "Data saved in employee.txt" << endl;
    }

        void loadData()
    {
        ifstream file("employee.txt");

            if (!file)
                {
                       throw "Saved file not found";
                }

            for (int i = 0; i < total; i++)
                {
                        delete emp[i];
                }
                        total = 0;
        int n;
        file >> n;

        for (int i = 0; i < n && i < 20; i++)
        {
            int type , id;
            char name[30] , department[30];
            float basic , allowance , deduction , extra;
           
            file >> type;
            file >> id;
            file >> name;
            file >> department;

            file >> basic;
            file >> allowance;
            file >> deduction;
            file >> extra;

            if (type == 1)
            {
                emp[total] = new PermanentEmployee
                    (
                        id,name,department,basic,allowance,deduction,extra
                    );
            }
            else
            {
                emp[total] = new ContractEmployee
                    (
                        id,name,department,basic,allowance,deduction,extra
                    );
            }
            total++;
        }
            file.close();
            cout << "Data loaded from employee.txt" << endl;
    }

        void showCount()
    {
        cout << endl;
        cout << "CURRENT EMPLOYEEYS   :  " << total << endl;
        cout << "STATIC COUNT         :  " << Employee::count << endl;
    }

        void templateDemo()
    {
        float a, b;
        cout << "Enter two salary values: ";
        cin >> a >> b;
        cout << "Greater value: " << bigger(a, b) << endl;
    }
};

int main()
{
    EmployeeSystem system;
    int choice;

    do
    {
        cout << endl;

        cout << "======================================" << endl;
        cout << "|     Employee Salary Management     |" << endl;
        cout << "======================================" << endl;     
        cout << "|        1. Add Employee             |" << endl;
        cout << "|        2. View All Employees       |" << endl;
        cout << "|        3. Search Employee          |" << endl;
        cout << "|        4. Salary Slip              |" << endl;
        cout << "|        5. Delete Employee          |" << endl;
        cout << "|        6. Save Data                |" << endl;
        cout << "|        7. Load Data                |" << endl;
        cout << "|        8. Employee Count           |" << endl;
        cout << "|        9. Template Demo            |" << endl;
        cout << "|        0. Exit                     |" << endl;
        cout << "======================================" << endl;
        cout << "Enter Choice: ";
        cin >> choice;

        try
        {
            switch (choice)
            {
            case 1:
                system.addEmployee();
                break;

            case 2:
                system.showAll();
                break;

            case 3:
                system.search();
                break;

            case 4:
                system.salarySlip();
                break;

            case 5:
                system.deleteEmployee();
                break;

            case 6:
                system.saveData();
                break;

            case 7:
                system.loadData();
                break;

            case 8:
                system.showCount();
                break;

            case 9:
                system.templateDemo();
                break;

            case 0:
                cout << "Thank you." << endl;
                break;

            default:
                cout << "Wrong choice." << endl;
            }
        }

        catch (const char *msg)
        {
            cout << "Error: " << msg << endl;
        }
    } while (choice != 0);

    return 0;
}