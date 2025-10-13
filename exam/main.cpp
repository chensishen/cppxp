#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // 用于 std::sort
#include <windows.h>


// 学生类定义
class Student {
private:
    std::string no;
    std::string name;
    int score;

public:
    // 默认构造函数
    Student() : score(0) {
    }

    // 带参数的构造函数
    Student(std::string student_no, std::string student_name, int student_score)
        : no(student_no), name(student_name), score(student_score) {
    }

    // 输入学生信息
    void input() {
        std::cin >> no >> name >> score;
    }

    // 输出学生信息
    void output() const {
        std::cout << std::left << ' ' << no
                << ' ' << name
                << ' ' << score << std::endl;
    }

    // 获取成绩
    int getScore() const {
        return score;
    }
};

// 排序器类定义
class Sorter {
public:
    // 静态比较函数，用于升序排序
    static bool compareAscending(const Student &s1, const Student &s2) {
        return s1.getScore() < s2.getScore();
    }

    // 静态比较函数，用于降序排序
    static bool compareDescending(const Student &s1, const Student &s2) {
        return s1.getScore() > s2.getScore();
    }

    // 对学生列表进行排序
    void sortStudents(std::vector<Student> &students, char mode) {
        if (mode == 'A' || mode == 'a') {
            std::sort(students.begin(), students.end(), Sorter::compareAscending);
        } else if (mode == 'D' || mode == 'd') {
            std::sort(students.begin(), students.end(), Sorter::compareDescending);
        }
        // 如果模式无效，则不排序
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    char sortMode;
    std::cout << "请输入排序模式(A/D)？" << std::endl;
    while (true) {
        std::cin >> sortMode;
        if (sortMode == 'A' || sortMode == 'a' || sortMode == 'D' || sortMode == 'd') {
            break;
        }
        std::cout<<"排序模式输入有误，请重试！"<<std::endl;
    }

    const int numStudents = 5;
    std::vector<Student> students(numStudents);

    std::cout << "共需输入" << numStudents << "个学生的信息!" << std::endl;
    for (int i = 0; i < numStudents; ++i) {
        std::cout << "输入第" << i + 1 << "个学生的学号、姓名和成绩：" << std::endl;
        students[i].input();
    }

    std::cout << "排序后的输出结果：" << std::endl;
    std::cout << "学号 "
            << "姓名 "
            << "成绩" << std::endl;
    for (int i = 0; i < numStudents; ++i) {
        students[i].output();
    }

    Sorter sorter; // 创建Sorter对象
    sorter.sortStudents(students, sortMode); // 调用排序方法

    std::cout << "排序后的输出结果：" << std::endl;
    std::cout << "学号 "
            << "姓名 "
            << "成绩" << std::endl;
    for (int i = 0; i < numStudents; ++i) {
        students[i].output();
    }

    return 0;
}
