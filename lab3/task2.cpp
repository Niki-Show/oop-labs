#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <windows.h>

using namespace std;

class Base;
class Derived;

Base* createBase(int id);
Base* createDerived(int id);

class Base {
protected:
    int id;
    Base(int i) : id(i) {}

public:
    friend Base* createBase(int id);

    virtual Base* clone() const {
        return new Base(*this);
    }

    virtual void printType() const {
        cout << "Я объект класса Base (ID: " << id << ")";
    }

    virtual ~Base() {}
};

class Derived : public Base {
protected:
    Derived(int i) : Base(i) {}

public:
    friend Base* createDerived(int id);

    Base* clone() const override {
        return new Derived(*this);
    }

    void printType() const override {
        cout << "Я объект класса Derived (ID: " << id << ")";
    }
};

Base* createBase(int id) {
    return new Base(id);
}

Base* createDerived(int id) {
    return new Derived(id);
}

void add(vector<Base*>& storage, Base obj) {
    storage.push_back(obj.clone());
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    cout << "--- ПУНКТ 2: Случайные Base и Derived ---" << endl;

    vector<Base*> storage;

    cout << "Создание объектов..." << endl;
    for (int i = 0; i < 6; i++) {
        int randomNum = rand() % 100;

        if (randomNum % 2 == 0) {
            Base* b = createBase(randomNum);
            add(storage, *b);
            delete b;
        }
        else {
            Base* d = createDerived(randomNum);
            add(storage, *d);
            delete d;
        }
    }

    cout << "\nДемонстрация поведения объектов из хранилища:" << endl;
    for (const auto& item : storage) {
        item->printType();
        cout << endl;
    }

    cout << "\nОчистка памяти..." << endl;
    for (auto& item : storage) {
        delete item;
    }
    storage.clear();
    cout << "Готово!" << endl;

    return 0;
}
