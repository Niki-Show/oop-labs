#include <iostream>
#include <cstring>
#include <clocale>
#include <windows.h>

using namespace std;

// Базовый класс Публикация
class Publication {
protected:
    char title[100]; // Массив для названия
    float price;

public:
    virtual void getdata() {
        cout << "  Введите название: ";
        cin.getline(title, 100);

        cout << "  Введите цену: ";
        cin >> price;
        cin.ignore();
    }

    virtual void putdata() const {
        cout << "Название: " << title << " | Цена: " << price << " руб.";
    }

    virtual ~Publication() {}
};

// Класс Книга
class Book : public Publication {
private:
    int pages;

public:
    void getdata() override {
        cout << "\n[Ввод данных для КНИГИ]" << endl;
        Publication::getdata();
        cout << "  Введите количество страниц: ";
        cin >> pages;
        cin.ignore();
    }

    void putdata() const override {
        cout << "[КНИГА] ";
        Publication::putdata();
        cout << " | Страниц: " << pages << endl;
    }
};

// Класс Аудиокнига
class Type : public Publication {
private:
    float duration;

public:
    void getdata() override {
        cout << "\n[Ввод данных для АУДИОКНИГИ]" << endl;
        Publication::getdata();
        cout << "  Введите время записи (в минутах): ";
        cin >> duration;
        cin.ignore();
    }

    void putdata() const override {
        cout << "[АУДИО]  ";
        Publication::putdata();
        cout << " | Длительность: " << duration << " мин." << endl;
    }
};

int main() {
    // Настройки русского языка
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    cout << "--- ПУНКТ 1: Базовые классы ---" << endl;

    Book myBook;
    Type myAudioBook;

    myBook.getdata();
    myAudioBook.getdata();

    cout << "\n--- Вывод данных ---" << endl;
    myBook.putdata();
    myAudioBook.putdata();

    return 0;
}
