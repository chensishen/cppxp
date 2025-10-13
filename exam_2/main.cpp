#include <iostream>
#include <string>
#include <vector> // Not strictly needed here, but good practice for general C++
#include <windows.h>

// Forward declarations (optional, but can help with organization)
class Person;
class Student;
class Teacher;
class WorkingStudent;

class Person {
protected:
    std::string name;
    int age;

public:
    // Default constructor
    Person() : name("no name"), age(0) {
        std::cout << "Person类的无参构造函数已经执行!" << std::endl;
    }

    // Parameterized constructor
    Person(const std::string& n, int a) : name(n), age(a) {
        std::cout << "Person类的有参构造函数已经执行!" << std::endl;
    }

    // Destructor
    virtual ~Person() { // Virtual destructor for proper cleanup in inheritance
        std::cout << "Person类的析构函数已经执行!" << std::endl;
    }

    // Display function
    virtual void display() const {
        std::cout << "姓名:" << name << " 年龄:" << age << std::endl;
    }
};

class Student : virtual public Person { // Virtual inheritance
protected:
    int no;

public:
    // Default constructor
    Student() : Person(), no(0) { // Explicitly call Person's default constructor
        std::cout << "Student类的无参构造函数已经执行!" << std::endl;
    }

    // Parameterized constructor
    Student(const std::string& n, int a, int id) : Person(n, a), no(id) {
        std::cout << "Student类的有参构造函数已经执行!" << std::endl;
    }

    // Destructor
    ~Student() override {
        std::cout << "Student类的析构函数已经执行!" << std::endl;
    }

    // Display function
    void display() const override {
        std::cout << "姓名:" << Person::name << " 年龄:" << Person::age << " 学号:" << no << std::endl;
    }
};

class Teacher : virtual public Person { // Virtual inheritance
protected:
    std::string title;

public:
    // Default constructor
    Teacher() : Person(), title("no title") { // Explicitly call Person's default constructor
        std::cout << "Teacher类的无参构造函数已经执行！" << std::endl;
    }

    // Parameterized constructor
    Teacher(const std::string& n, int a, const std::string& t) : Person(n, a), title(t) {
        std::cout << "Teacher类的有参构造函数已经执行！" << std::endl;
    }

    // Destructor
    ~Teacher() override {
        std::cout << "Teacher类的析构函数已经执行！" << std::endl;
    }

    // Display function
    void display() const override {
        std::cout << "姓名:" << Person::name << " 年龄:" << Person::age << " 职称:" << title << std::endl;
    }
};

class WorkingStudent : public Student, public Teacher {
public:
    // Default constructor for WorkingStudent
    // It needs to initialize Person, Student, and Teacher.
    // Due to virtual inheritance, Person is initialized by the most derived class.
    // The sample output for default WorkingStudent implies calling parameterized base constructors.
    WorkingStudent() : Person("  ", 0), Student("  ", 0, 0), Teacher("  ", 0, " ") {
        // No specific constructor message for WorkingStudent as per sample output
    }

    // Parameterized constructor for WorkingStudent
    WorkingStudent(const std::string& n, int age_val, int id, const std::string& t)
        : Person(n, age_val), Student(n, age_val, id), Teacher(n, age_val, t) {
        // No specific constructor message for WorkingStudent as per sample output
    }

    // Destructor
    ~WorkingStudent() override {
        // No specific destructor message for WorkingStudent
        // Base class destructors (Teacher, Student, Person) will be called automatically
    }

    // Display function
    void display() const override {
        // Access members carefully due to multiple inheritance and virtual base.
        // Person::name, Person::age are from the unique Person subobject.
        // Student::no is from the Student part.
        // Teacher::title is from the Teacher part.
        std::cout << "姓名:" << Person::name << " 年龄:" << Person::age << " 学号:" << Student::no << std::endl;
        std::cout << "职称:" << Teacher::title << std::endl;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    Person p1;
    p1.display();
    Person p2("zhao", 30);
    p2.display();
    std::cout << std::endl; // To match spacing in sample output

    Student s1;
    s1.display();
    Student s2("qian", 18, 5001);
    s2.display();
    std::cout << std::endl; // To match spacing in sample output

    Teacher t1;
    t1.display();
    Teacher t2("sun", 50, "professor");
    t2.display();
    std::cout << std::endl; // To match spacing in sample output

    WorkingStudent ws1;
    ws1.display();
    WorkingStudent ws2("li", 35, 8002, "lecturer");
    ws2.display();
    // Destructors will be called automatically when objects go out of scope
    // in reverse order of their creation: ws2, ws1, t2, t1, s2, s1, p2, p1.
    return 0;
}