#include <iostream>
#include <vector>
#include <string>
#include <clocale>
#include <windows.h>

using namespace std;

class Assembly;

class Detail {
protected:
    string name;

    Detail(string n) : name(n) {}

public:
    virtual void show() const {
        cout << "Деталь: " << name;
    }
    virtual ~Detail() {}

    template <typename T>
    friend T* createItem(string n);
};

class Assembly : public Detail {
protected:
    Assembly(string n) : Detail(n) {}

public:
    void show() const override {
        cout << "Сборка: " << name;
    }

    template <typename T>
    friend T* createItem(string n);
};

template <typename T>
T* createItem(string n) {
    return new T(n);
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    cout << "ПУНКТ 1: Детали и Сборки" << endl;

    vector<Detail*> storage;

    storage.push_back(createItem<Detail>("Гайка"));
    storage.push_back(createItem<Detail>("Шестеренка"));
    storage.push_back(createItem<Assembly>("Двигатель"));
    storage.push_back(createItem<Assembly>("Кузов"));

    cout << "Содержимое хранилища:" << endl;
    for (const auto& item : storage) {
        cout << "  - ";
        item->show();
        cout << endl;
    }

    for (auto& item : storage) {
        delete item;
    }
    storage.clear();

    return 0;
}
