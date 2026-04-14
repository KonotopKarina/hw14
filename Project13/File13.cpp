//#include <iostream>
//#include <windows.h>
//using namespace std;
//
//class Fraction {
//private:
//    int numerator; 
//    int denominator;  
//    int gcd(int a, int b) {
//        if (b == 0) return abs(a);
//        return gcd(b, a % b);
//    }
//
//public:
//    Fraction() {
//        numerator = 0;
//        denominator = 1;
//    }
//
//    Fraction(int num) {
//        numerator = num;
//        denominator = 1;
//    }
//
//    Fraction(int num, int den) {
//        numerator = num;
//        if (den == 0) {
//            cout << "Знаменник не може бути 0\n";
//            denominator = 1;
//        }
//        else {
//            denominator = den;
//        }
//        reduce();
//    }
//
//    void input() {
//        cout << "Введіть чисельник: ";
//        cin >> numerator;
//        cout << "Введіть знаменник: ";
//        cin >> denominator;
//
//        if (denominator == 0) {
//            cout << "Помилка. Знаменник = 1\n";
//            denominator = 1;
//        }
//        reduce();
//    }
//
//    void print() const {
//        if (denominator == 1)
//            cout << numerator;
//        else
//            cout << numerator << "/" << denominator;
//        cout << endl;
//    }
//
//    void reduce() {
//        int d = gcd(numerator, denominator);
//        numerator /= d;
//        denominator /= d;
//
//        if (denominator < 0) {
//            numerator *= -1;
//            denominator *= -1;
//        }
//    }
//
//    Fraction add(const Fraction& other) const {
//        return Fraction(
//            numerator * other.denominator + other.numerator * denominator,
//            denominator * other.denominator
//        );
//    }
//
//    Fraction sub(const Fraction& other) const {
//        return Fraction(
//            numerator * other.denominator - other.numerator * denominator,
//            denominator * other.denominator
//        );
//    }
//
//    Fraction mul(const Fraction& other) const {
//        return Fraction(
//            numerator * other.numerator,
//            denominator * other.denominator
//        );
//    }
//
//    Fraction div(const Fraction& other) const {
//        return Fraction(
//            numerator * other.denominator,
//            denominator * other.numerator
//        );
//    }
//};
//
//
//int main() {
//    SetConsoleCP(65001);
//    SetConsoleOutputCP(65001);
//    Fraction f1(3, 4);
//    Fraction f2(1, 2);
//
//    cout << "f1 = ";
//    f1.print();
//
//    cout << "f2 = ";
//    f2.print();
//
//    Fraction sum = f1.add(f2);
//    cout << "Сума: ";
//    sum.print();
//
//    Fraction diff = f1.sub(f2);
//    cout << "Різниця: ";
//    diff.print();
//
//    Fraction prod = f1.mul(f2);
//    cout << "Добуток: ";
//    prod.print();
//
//    Fraction quot = f1.div(f2);
//    cout << "Частка: ";
//    quot.print();
//
//    return 0;
//}







#include <iostream>
#include <cstring>
#include <vector>
#include <fstream>
#include <windows.h>
using namespace std;
class Contact {
private:
    char* name; 
    char* homePhone;
    char* workPhone;
    char* mobilePhone;
    char* notes;

    static char* copyStr(const char* src) {
        if (!src) return nullptr;
        char* tmp = new char[strlen(src) + 1];
        strcpy(tmp, src);
        return tmp;
    }

public:
    Contact() : name(nullptr), homePhone(nullptr),
        workPhone(nullptr), mobilePhone(nullptr),
        notes(nullptr) {
    }

    Contact(const char* n, const char* mobile,
        const char* home = nullptr,
        const char* work = nullptr,
        const char* note = nullptr) {

        name = copyStr(n);
        mobilePhone = copyStr(mobile);
        homePhone = copyStr(home);
        workPhone = copyStr(work);
        notes = copyStr(note);
    }

    Contact(const Contact& other) {
        name = copyStr(other.name);
        mobilePhone = copyStr(other.mobilePhone);
        homePhone = copyStr(other.homePhone);
        workPhone = copyStr(other.workPhone);
        notes = copyStr(other.notes);
    }

    ~Contact() {
        delete[] name;
        delete[] homePhone;
        delete[] workPhone;
        delete[] mobilePhone;
        delete[] notes;
    }

    const char* getName() const { return name; }
    const char* getMobile() const { return mobilePhone; }

    void setName(const char* n) {
        delete[] name;
        name = copyStr(n);
    }

    void print() const {
        cout << "ПІБ: " << (name ? name : "-") << endl;
        cout << "Моб: " << (mobilePhone ? mobilePhone : "-") << endl;
        cout << "Дом: " << (homePhone ? homePhone : "-") << endl;
        cout << "Роб: " << (workPhone ? workPhone : "-") << endl;
        cout << "Нотатки: " << (notes ? notes : "-") << endl;
    }

    void save(ofstream& out) const {
        out << (name ? name : "") << endl;
        out << (mobilePhone ? mobilePhone : "") << endl;
        out << (homePhone ? homePhone : "") << endl;
        out << (workPhone ? workPhone : "") << endl;
        out << (notes ? notes : "") << endl;
    }

    void load(ifstream& in) {
        char buffer[256];

        auto readField = [&](char*& field) {
            in.getline(buffer, 256);
            delete[] field;
            field = strlen(buffer) ? copyStr(buffer) : nullptr;
            };

        readField(name);
        readField(mobilePhone);
        readField(homePhone);
        readField(workPhone);
        readField(notes);

        in.getline(buffer, 256);
    }
};

class PhoneBook {
private:
    vector<Contact> contacts;

public:
    void add() {
        char name[100], mobile[100], home[100], work[100], notes[100];

        cin.ignore();
        cout << "ПІБ: "; cin.getline(name, 100);
        cout << "Мобільний: "; cin.getline(mobile, 100);
        cout << "Домашній: "; cin.getline(home, 100);
        cout << "Робочий: "; cin.getline(work, 100);
        cout << "Нотатки: "; cin.getline(notes, 100);

        contacts.emplace_back(name, mobile, home, work, notes);
    }

    void showAll() {
        for (const auto& c : contacts)
            c.print();
    }

    void find() {
        char search[100];
        cin.ignore();
        cout << "Введіть ПІБ: ";
        cin.getline(search, 100);

        for (const auto& c : contacts) {
            if (c.getName() && strstr(c.getName(), search))
                c.print();
        }
    }

    void remove() {
        char search[100];
        cin.ignore();
        cout << "Введіть ПІБ для видалення: ";
        cin.getline(search, 100);

        for (auto it = contacts.begin(); it != contacts.end(); ++it) {
            if (it->getName() && strstr(it->getName(), search)) {
                contacts.erase(it);
                cout << "Видалено\n";
                return;
            }
        }
        cout << "Не знайдено\n";
    }

    void saveToFile() {
        ofstream out("phonebook.txt");
        for (const auto& c : contacts)
            c.save(out);
        cout << "Збережено!\n";
    }

    void loadFromFile() {
        ifstream in("phonebook.txt");
        if (!in) return;

        contacts.clear();

        while (!in.eof()) {
            Contact c;
            c.load(in);
            if (c.getName())
                contacts.push_back(c);
        }
        cout << "Завантажено\n";
    }
};

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    PhoneBook pb;
    int choice;

    do {
        cout << "\n=== Телефонна книга ===\n";
        cout << "1. Додати\n";
        cout << "2. Видалити\n";
        cout << "3. Знайти\n";
        cout << "4. Показати всі\n";
        cout << "5. Зберегти\n";
        cout << "6. Завантажити\n";
        cout << "0. Вийти\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: pb.add(); break;
        case 2: pb.remove(); break;
        case 3: pb.find(); break;
        case 4: pb.showAll(); break;
        case 5: pb.saveToFile(); break;
        case 6: pb.loadFromFile(); break;
        }

    } while (choice != 0);

    return 0;
}