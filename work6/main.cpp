#include <iostream>
#include <iomanip>
#include <thread>
#include <chrono>
using namespace std;

class Date {
public:
    int year, month, day;
    static int days[2][13];

    bool isLeapYear(int y) const {
        return ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0);
    }

    int getTotalDays() const {
        int total = 0;
        for (int y = 1; y < year; ++y)
            total += isLeapYear(y) ? 366 : 365;
        for (int m = 1; m < month; ++m)
            total += days[isLeapYear(year)][m];
        total += day;
        return total;
    }

    void fromTotalDays(int total) {
        year = 1;
        while (true) {
            int yDays = isLeapYear(year) ? 366 : 365;
            if (total <= yDays) break;
            total -= yDays;
            year++;
        }
        month = 1;
        while (true) {
            int mDays = days[isLeapYear(year)][month];
            if (total <= mDays) break;
            total -= mDays;
            month++;
        }
        day = total;
    }

public:
    Date(int y = 2000, int m = 1, int d = 1): year(y), month(m), day(d) {
    }

    Date operator+(int n) const {
        int total = getTotalDays() + n;
        Date result;
        result.fromTotalDays(total);
        return result;
    }

    Date operator-(int n) const {
        int total = getTotalDays() - n;
        Date result;
        result.fromTotalDays(total);
        return result;
    }

    int operator-(const Date &d) const {
        return this->getTotalDays() - d.getTotalDays();
    }

    friend ostream &operator<<(ostream &os, const Date &d) {
        os << setw(4) << setfill('0') << d.year << "-"
                << setw(2) << d.month << "-"
                << setw(2) << d.day;
        return os;
    }

    friend istream &operator>>(istream &is, Date &d) {
        char sep1, sep2;
        is >> d.year >> sep1 >> d.month >> sep2 >> d.day;
        return is;
    }
};

int Date::days[2][13] = {
    {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
    {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
};


class Timer {
private:
    int hours, minutes, seconds;

    void normalize() {
        if (seconds < 0 && (minutes > 0 || hours > 0)) {
            seconds += 60;
            minutes--;
        }
        if (minutes < 0 && hours > 0) {
            minutes += 60;
            hours--;
        }
    }

public:
    Timer(int h = 0, int m = 0, int s = 0): hours(h), minutes(m), seconds(s) {
    }

    Timer &operator--() {
        if (hours == 0 && minutes == 0 && seconds == 0)return *this;
        seconds--;
        normalize();
        return *this;
    }

    Timer operator--(int) {
        Timer temp = *this;
        --(*this);
        return temp;
    }

    friend ostream &operator<<(ostream &os, const Timer &t) {
        os << setw(2) << setfill('0') << t.hours << ":"
                << setw(2) << t.minutes << ":"
                << setw(2) << t.seconds;
        return os;
    }

    friend istream &operator>>(istream &is, Timer &t) {
        char sep1, sep2;
        is >> t.hours >> sep1 >> t.minutes >> sep2 >> t.seconds;
        return is;
    }
};
// int main() {
//     Date d1(2024, 5, 27);
//     cout << "Original date:" << d1 << endl;
//
//     Date d2;
//     cout << "Enter a date (format: YYYY-MM-DD): ";
//     cin >> d2;
//     cout << "Original date:" << d2 << endl;
//
//     Date d3;
//     d3 = d1 + 40;
//     cout << "Add 40 days:" << d3 << endl;
//
//     Date d4;
//     d4 = d1 - 40;
//     cout << "Delete 40 days:" << d3 << endl;
//
//     cout << "Difference in days:" << d3 - d4 << " days" << endl;
//     return 0;
// }



int main() {

    Timer t(0, 1, 5);
    cout << "current time: " << t << endl;
    for (int i = 0; i < 10; ++i) {
        t--;
        cout << "Countdown: " << t << endl;
    }
}

