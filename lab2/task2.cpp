#include <iostream>
#include <cstring>
#include <clocale>
#include <windows.h>

using namespace std;
// Базовый класс Публикация
class Publication {
protected:
    char title[100];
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
// Базовый класс Продажи
class Sales {
protected:
    float salesArray[3]; // продажи за 3 месяца

public:
    Sales() {
        for (int i = 0; i < 3; i++) {
            salesArray[i] = 0.0f;
        }
    }

    // Метод ввода продаж
    void getSalesData() {
        cout << "  Введите объем продаж за последние 3 месяца:" << endl;
        for (int i = 0; i < 3; i++) {
            cout << "    Месяц " << i + 1 << ": ";
            cin >> salesArray[i];
        }
        cin.ignore();
    }

    // Метод вывода продаж
    void putSalesData() const {
        cout << " | Продажи за 3 мес.: ["
            << salesArray[0] << ", "
            << salesArray[1] << ", "
            << salesArray[2] << "]";
    }
};
// Класс Книга
class Book : public Publication, public Sales {
private:
    int pages;

public:
    void getdata() override {
        cout << "\n[Ввод данных для КНИГИ]" << endl;
        Publication::getdata(); // Ввод названия и цены
        cout << "  Введите количество страниц: ";
        cin >> pages;
        cin.ignore();
        getSalesData(); // Ввод продаж
    }

    void putdata() const override {
        cout << "[КНИГА] ";
        Publication::putdata(); // Вывод названия и цены
        cout << " | Страниц: " << pages;
        putSalesData(); // Вывод продаж
        cout << endl;
    }
};
// Класс Аудиокнига
class Type : public Publication, public Sales {
private:
    float duration;

public:
    void getdata() override {
        cout << "\n[Ввод данных для АУДИОКНИГИ]" << endl;
        Publication::getdata();
        cout << "  Введите время записи (в минутах): ";
        cin >> duration;
        cin.ignore();
        getSalesData();
    }

    void putdata() const override {
        cout << "[АУДИО]  ";
        Publication::putdata();
        cout << " | Длительность: " << duration << " мин.";
        putSalesData();
        cout << endl;
    }
};
int main() {
    // Настройки русского языка
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    cout << "--- ПУНКТ 2: Множественное наследование и продажи ---" << endl;

    Book myBook;
    Type myAudioBook;

    // Ввод данных
    myBook.getdata();
    myAudioBook.getdata();

    // Вывод данных
    cout << "\n--- Вывод данных ---" << endl;
    myBook.putdata();
    myAudioBook.putdata();

    return 0;
}
