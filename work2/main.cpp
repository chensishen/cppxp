#include <iostream>
#include <string.h>
#include <string>
using namespace std;

class FDAccount {
    string accountNumber;
    string accountName;
    double balance;
    int termMonths;
    float interestRate;
    public:
        FDAccount(string accountNumber, string accountName, double balance, int termMonths, float interestRate) {
            this->accountNumber = accountNumber;
            this->accountName = accountName;
            this->balance = balance;
            this->termMonths = termMonths;
            this->interestRate = interestRate;
        };

        void withdraw(double amount) {
            if (amount > balance) {
                cout << "You can't withdraw more than " << amount << endl;
            }else {
                balance -= amount;
                cout << "withdraw is successful " << amount << " ,current balance:" << balance << endl;
            }
        }

        double getBalance() const {
            return balance;
        }

        void displayInfo() const {
            cout << "accountNumber: " << accountNumber << endl;
            cout << "accountName: " << accountName << endl;
            cout << "balance: " << balance << endl;
            cout << "termMonths: " << termMonths << "months" << endl;
            cout << "interestRate: " << interestRate << "%" << endl;
        }
};

class Student {
    int sno;
    char name[50];
    char sex;

    public:
        Student(int sno, const char* name, char sex) {
            this->sno = sno;
            strncpy(this->name, name, sizeof(name));
            this->name[sizeof(this->name) - 1] = '\0';
            this->sex = sex;
        }

        Student(const Student& other) {
            sno = other.sno;
            strcpy(name, other.name);
            sex = other.sex;
        }

        void display() const {
            cout << "sno: " << sno << ", name: " << name << ", sex: " << sex << endl;
        }
};

class StudentDeep {
    int sno;
    char* name;
    char sex;
public:
    StudentDeep(int sno, const char* name, char sex) {
        this->sno = sno;
        this->name = new char[strlen(name) + 1];
        strcpy(this->name, name);
        this->sex = sex;
    }

    StudentDeep(const StudentDeep& other) {
        sno = other.sno;
        name = new char[strlen(other.name) + 1];
        strcpy(name, other.name);
        sex = other.sex;
    }

    ~StudentDeep() {
        delete[] name;
    }

    void display() const {
        cout << "sno: " << sno << ", name: " << name << ", sex: " << sex << endl;
    }

};

int main() {
    FDAccount myAccount("1234","cxk",1000,5,0.5);
    myAccount.displayInfo();
    myAccount.withdraw(100);
    cout << "current balance: " << myAccount.getBalance() << endl;

    cout << "\n=== shallow copy Student ===\n";
    Student stu1(101, "wxx", 'M');
    Student stu2 = stu1; // 浅拷贝
    stu1.display();
    stu2.display();

    cout << "\n=== deep copy Student ===\n";
    StudentDeep stu3(102, "bbc", 'F');
    StudentDeep stu4 = stu3;
    stu3.display();
    stu4.display();

    return 0;
}