#include <iostream>
#include <cmath>

int day_month[2][12] = {
    {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
    {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
};

bool isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

class Date {
private:
    int year;
    int month;
    int day;

    int toDays() const {
        int totalDays = 0;
        for (int y = 2000; y < year; ++y) {
            totalDays += isLeap(y) ? 366 : 365;
        }
        int leap = isLeap(year);
        for (int m = 0; m < month - 1; ++m) {
            totalDays += day_month[leap][m];
        }
        totalDays += day;
        return totalDays;
    }

    void fromDays(int totalDays) {
        year = 2000;
        while (totalDays > (isLeap(year) ? 366 : 365)) {
            totalDays -= (isLeap(year) ? 366 : 365);
            year++;
        }
        month = 1;
        int leap = isLeap(year);
        while (totalDays > day_month[leap][month - 1]) {
            totalDays -= day_month[leap][month - 1];
            month++;
        }
        day = totalDays;
    }

public:
    Date(int y = 2000, int m = 1, int d = 1) : year(y), month(m), day(d) {}

    void display() const {
        std::cout << year << "." << month << "." << day;
    }

    Date operator+(int days) const {
        int total = this->toDays() + days;
        Date result;
        result.fromDays(total);
        return result;
    }

    Date operator-(int days) const {
        int total = this->toDays() - days;
        Date result;
        result.fromDays(total);
        return result;
    }

    int operator-(const Date& other) const {
        return this->toDays() - other.toDays();
    }
};

int main() {
    int y, m, d;

    std::cout << "请输入now日期：" << std::endl;
    std::cin >> y >> m >> d;
    Date now(y, m, d);

    std::cout << "请输入then日期：" << std::endl;
    std::cin >> y >> m >> d;
    Date then(y, m, d);

    std::cout << "现在是：";
    now.display();
    std::cout << std::endl;

    std::cout << "另一天是：";
    then.display();
    std::cout << std::endl;

    std::cout << "相差天数：" << now - then << std::endl;

    Date future = now + 100;
    std::cout << "距现在向前100天是：";
    future.display();
    std::cout << std::endl;

    Date past = now - 100;
    std::cout << "距现在向后100天是：";
    past.display();
    std::cout << std::endl;

    return 0;
}