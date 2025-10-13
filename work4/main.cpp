#include <iostream>
#include <cmath>
using namespace std;

class Point {
protected:
    double x, y;

public:
    Point(double x = 0, double y = 0): x(x), y(y) {
    };

    virtual void show() const {
        cout << "Point(" << x << "," << y << ")" << endl;
    };

    virtual double area() const {
        return 0.0;
    }

    double getX() const { return x; }
    double getY() const { return y; }
};

class Circle : public Point {
protected:
    double radius;

public:
    Circle(double x = 0, double y = 0, double r = 0): Point(x, y), radius(r) {
    };

    void show() const override {
        cout << "Circle center at (" << x << ", " << y << "), radius = " << radius << endl;
    }

    double area() const override {
        return M_PI * radius * radius;
    }
};

class Line {
protected:
    Point p1, p2;

public:
    Line(Point p1, Point p2): p1(p1), p2(p2) {
    };

    void show() const {
        cout << "Line from ";
        p1.show();
        cout << " to ";
        p2.show();
    }

    double length() const {
        return sqrt(pow(p1.getX() - p2.getX(), 2) + pow(p1.getY() - p2.getY(), 2));
    }

    double area() const {
        return 0.0;
    }
};

int main() {
    Point p(1, 2);
    p.show();
    cout << "Area of point: " << p.area() << endl << endl;

    Circle c(0, 0, 5);
    c.show();
    cout << "Area of circle: " << c.area() << endl << endl;

    Line l(p, Point(4, 6));
    l.show();
    cout << "Length of line: " << l.length() << endl;
    cout << "Area of line: " << l.area() << endl;

    return 0;
}

// #include <iostream>
// using namespace std;
//
// class Vehicle {
// public:
//     string brand;
//
//     Vehicle(string b = "Generic"): brand(b) {
//     }
//
//     void show() const { cout << "Brand: " << brand << endl; }
// };
//
// class Car : public Vehicle {
// public:
//     Car(string b): Vehicle(b) {
//     }
// };
//
// class Truck : public Vehicle {
// public:
//     Truck(string b): Vehicle(b) {
//     }
// };
//
// class Pickup : public Truck, public Car {
// public:
//     Pickup(string b): Truck(b), Car(b) {
//     }
//
//     void show() const {
//         Car::show();
//         Truck::show();
//     }
// };
//
// // class Vehicle {
// // public:
// //     string brand;
// //     Vehicle(string b = "Generic") : brand(b) {}
// //     void show() const { cout << "Brand: " << brand << endl; }
// // };
// //
// // class Car : virtual public Vehicle {
// // public:
// //     Car(string b = "Car") : Vehicle(b) {}
// // };
// //
// // class Truck : virtual public Vehicle {
// // public:
// //     Truck(string b = "Truck") : Vehicle(b) {}
// // };
// //
// // class Pickup : public Car, public Truck {
// // public:
// //     Pickup(string b) {
// //         brand = b;
// //     }
// //     void show() {
// //         cout << "Pickup - ";
// //         Vehicle::show();
// //     }
// // };
//
// int main() {
//     Pickup p("Ford");
//     p.show();
//     return 0;
// }
