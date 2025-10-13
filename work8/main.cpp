#include <iostream>
#include <fstream>
#include <cctype>
#include <iomanip>
using namespace std;

int copy_file() {
    string sourceFile = "source.txt", targetFile = "target.txt";

    ifstream inFile(sourceFile);
    ofstream outFile(targetFile);

    if (!inFile || !outFile) {
        cerr << "can't open file!" << endl;
        return 1;
    }

    char ch;
    while (inFile.get(ch)) {
        if (islower(ch)) {
            ch = toupper(ch);
        } else if (isupper(ch)) {
            ch = tolower(ch);
        }
        outFile.put(ch);
    }
    inFile.close();
    outFile.close();
    cout << "The file is copied and the case is converted." << endl;
    return 0;
}

class Book {
public:
    char title[100];
    char publisher[100];
    char author[100];
    double price;

    void input() {
        cout << "Enter the title: ";
        cin >> title;
        cout << "Enter the publisher: ";
        cin >> publisher;
        cout << "Enter the author: ";
        cin >> author;
        cout << "Enter the price: ";
        cin >> price;
    }

    void display() const {
        cout << setw(20) << title
                << setw(20) << publisher
                << setw(20) << author
                << setw(10) << fixed << setprecision(2) << price << endl;
    }
};

int book_manager() {
    Book books[10];
    fstream file("book.dat", ios::out | ios::binary);
    if (!file) {
        cerr << "can't build file!" << endl;
        return 1;
    }
    cout << "Enter 10 books: ";
    for (int i = 0; i < 3; ++i) {
        cout << "No." << i + 1 << " book:" << endl;
        books[i].input();
        file.write(reinterpret_cast<char *>(&books[i]), sizeof(Book));
    }
    file.close();

    file.open("book.dat", ios::in | ios::binary);
    if (!file) {
        cerr << "can't read file!" << endl;
        return 1;
    }

    Book book;
    double totalPrice = 0.0;
    cout << "\nThe book information is as follows:" << endl;
    cout << setw(20) << "title"
            << setw(20) << "publisher"
            << setw(20) << "author"
            << setw(10) << "price" << endl;

    while (file.read(reinterpret_cast<char *>(&book), sizeof(Book))) {
        book.display();
        totalPrice += book.price;
    }

    cout << "\n total_price: " << totalPrice << endl;

    file.close();
    return 0;
}

int main() {
    // copy_file();
    book_manager();
    return 0;
}
