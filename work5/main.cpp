// #include <iostream>
// #include <string>
// using namespace std;
//
// class Employee {
// protected:
//     int ID;
//     string name;
//
// public:
//     Employee(int id, string n): ID(id), name(n) {
//     }
//
//     virtual ~Employee() { cout << "Employee Destructor called\n"; }
//
//     virtual double pay() = 0;
//
//     virtual void print() {
//         cout << "ID: " << ID << ", Name: " << name << endl;
//     }
//
//     void setID(int id) { ID = id; }
//     void setName(string n) { name = n; }
//     int getID() { return ID; }
//     string getName() { return name; }
// };
//
// class Manager : public Employee {
// private:
//     double salary;
//     double comm;
//
// public:
//     Manager(int id, string n, double s, double c)
//         : Employee(id, n), salary(s), comm(c) {
//     }
//
//     ~Manager() override { cout << "Manager Destructor called\n"; }
//
//     double pay() override {
//         return salary + comm;
//     };
//
//     void print() override {
//         Employee::print();
//         cout << "Position: Manager, Salary: " << salary << ", Bonus: " << comm << ", Total Pay: " << pay() << endl;
//     }
//
//     void setSalary(double s) { salary = s; }
//     void setComm(double c) { comm = c; }
//     double getSalary() { return salary; }
//     double getComm() { return comm; }
// };
//
// class Technician : public Employee {
// private:
//     double wage;
//     int hours;
//
// public:
//     Technician(int id, string n, double w, double h)
//         : Employee(id, n), wage(w), hours(h) {
//     }
//
//     ~Technician() override { cout << "Technician Destructor called\n"; }
//
//     double pay() override {
//         return wage * hours;
//     }
//
//     void print() override {
//         Employee::print();
//         cout << "Position: Technician, Hourly Wage: " << wage << ", Hours: " << hours << ", Total Pay: " << pay() <<
//                 endl;
//     }
//
//     void setWage(double w) { wage = w; }
//     void setHours(int h) { hours = h; }
//     double getWage() { return wage; }
//     int getHours() { return hours; }
// };
//
// class Saleman : public Employee {
// private:
//     double salary;
//     double profit;
//
// public:
//     Saleman(int id, string n, double s, double p)
//         : Employee(id, n), salary(s), profit(p) {
//     }
//
//     ~Saleman() override { cout << "Saleman Destructor called\n"; }
//
//     double pay() override {
//         return salary + 0.1 * profit;
//     }
//
//     void print() override {
//         Employee::print();
//         cout << "Position: Saleman, Salary: " << salary << ", Profit: " << profit << ", Total Pay: " << pay() << endl;
//     }
//
//     void setSalary(double s) { salary = s; }
//     void setProfit(double p) { profit = p; }
//     double getSalary() { return salary; }
//     double getProfit() { return profit; }
// };
//
// int main() {
//     Employee* e1 = new Manager(101, "Alice", 8000, 2000);
//     Employee* e2 = new Technician(102, "Bob", 50, 160);
//     Employee* e3 = new Saleman(103, "Charlie", 4000, 30000);
//
//     e1->print();
//     e2->print();
//     e3->print();
//
//     delete e1;
//     delete e2;
//     delete e3;
//
//     return 0;
// }

#include<iostream>
#include<cmath>
using namespace std;

class Shape {
public:
    virtual double area() = 0;
    virtual void show() = 0;
    virtual ~Shape() {
    }
};

class Triangle : public Shape {
private:
    double a, h;

public:
    Triangle(double a, double h) : a(a), h(h) {
    }

    double area() override {
        return a * h * 0.5;
    }

    void show() override {
        cout << "Triangle: base = " << a << ", height = " << h << ", area = " << area() << endl;
    }
};

class Rectangle : public Shape {
private:
    double length, width;

public:
    Rectangle(double length, double width) : length(length), width(width) {
    }

    double area() override {
        return length * width;
    }

    void show() override {
        cout << "Rectangle: length = " << length << ", width = " << width << ", area = " << area() << endl;
    }
};

class Circle : public Shape {
private:
    double radius;

public:
    Circle(double radius) : radius(radius) {
    }

    double area() override {
        return M_PI * radius * radius;
    }

    void show() override {
        cout << "Circle: radius = " << radius << ", area = " << area() << endl;
    }
};

double total(Shape*s[],int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += s[i]->area();
    }
    return sum;
}

int main() {
    Shape* shapes[3];
    shapes[0] = new Triangle(3, 4);
    shapes[1] = new Rectangle(5, 6);
    shapes[2] = new Circle(2.5);

    for (int i = 0; i < 3; ++i) {
        shapes[i]->show();
    }

    cout << "Total Area: " << total(shapes, 3) << endl;

    for (int i = 0; i < 3; ++i) {
        delete shapes[i];
    }

    return 0;
}