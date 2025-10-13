// #include <iostream>
// using namespace std;
//
// class Sale {
//     int num;
//     int quantity;
//     double price;
// public:
//     static double discount;
//     static double sum;
//     static int n;
//
//     Sale(int num, int quantity, double price) {
//         this->num = num;
//         this->quantity = quantity;
//         this->price = price;
//
//         double total = quantity * price;
//
//         if (quantity>=10) {
//             total = total*0.98;
//         }
//         total *=discount;
//
//         sum += total;
//         n += quantity;
//     }
//
//     static double Average() {
//         return (n!=0) ? sum/n : 0;
//     }
//     static void display() {
//         cout<<"Sum: "<<sum<<endl;
//         cout << "Average: " << Average() << endl;
//     }
// };
//
// double Sale::discount = 0.95;
// double Sale::sum = 0;
// int Sale::n = 0;
//
// int main() {
//     Sale s1(101, 5, 23.5);
//     Sale s2(102, 12, 24.56);
//     Sale s3(103, 100, 21.5);
//
//     Sale::display();
//     return 0;
// }

#include <iostream>
using namespace std;

class Node {
    friend class LinkedList;
    int data;
    Node *next;
public:
    Node(int d): data(d), next(NULL) {}
};

class LinkedList {
    Node *head;
public:
    LinkedList(): head(NULL) {}

    void insertFront(int value) {
        Node *newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    void append(int value) {
        Node *newNode = new Node(value);
        if (!head) {
            head = newNode;
        }else {
            Node* temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    void display() {
        Node *temp = head;
        while (temp) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout <<"NULL"<< endl;
    }
    void concatenate(LinkedList &other) {
        if (!head) {
            head = other.head;
        }else {
            Node *temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = other.head;
        }
        other.head = nullptr;
    }

    void reversePrint() const {
        reversePrintRecursive(head);
        cout <<"NULL"<< endl;
    }

    void reversePrintRecursive(Node*node)const {
        if (node==nullptr) return;
        reversePrintRecursive(node->next);
        cout << node->data << " ";
    }

    int length() const {
        int count = 0;
        Node *temp = head;
        while (temp) {
            ++count;
            temp = temp->next;
        }
        return count;
    }

    ~LinkedList() {
        Node *temp = head;
        while (temp) {
            Node *next = temp->next;
            delete temp;
            temp = next;
        }
    }
};

int main() {
    LinkedList list1,list2;
    list1.insertFront(10);
    list1.insertFront(20);
    list1.insertFront(30);
    cout<<"display list1:"<<endl;
    list1.display();

    list2.append(100);
    list2.append(200);
    list2.append(300);
    cout<<"display list2:"<<endl;
    list2.display();

    list1.concatenate(list2);
    cout<<"List1 after concatenating List2: "<<endl;
    list1.display();

    cout<<"display list1 in reverse order: "<<endl;
    list1.reversePrint();

    cout<<"length of list1:"<<list1.length()<<endl;
    return 0;
}