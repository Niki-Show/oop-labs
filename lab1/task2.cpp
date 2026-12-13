#include <iostream>
#include <string>
#include <vector>
#include <clocale> // Для корректного отображения русского языка

using namespace std;

class Book {
private:
    string author;
    string title;
    string type; // "Художественная" или "Техническая"

public:
    // Конструктор с 3 параметрами
    Book(string a, string t, string tp) {
        // Проверка на пустые строки
        if (a.empty() || t.empty()) {
            cout << "!!! Ошибка: Автор или название не могут быть пустыми! Книга не добавлена." << endl;
            author = "Неизвестен";
            title = "Без названия";
            type = "Не определён";
        }
        else {
            author = a;
            title = t;
            type = tp;
        }
    }
    string getAuthor() const { return author; }
    string getTitle() const { return title; }
    string getType() const { return type; }

    void printInfo() const {
        cout << "  Автор: " << author << " | Название: " << title << " | Тип: " << type << endl;
    }
};
class Library {
private:
    vector<Book> books; //управляет памятью, утечек нет

public:
    // Метод добавления книги
    void addBook(const Book& b) {
        // Добавляем книгу, только если у нее есть автор и название
        if (b.getAuthor() != "Неизвестен" && b.getTitle() != "Без названия") {
            books.push_back(b);
        }
    }

    // Метод для вывода всего содержимого библиотеки (для Пункта А)
    void printAll() const {
        cout << "\n[ПУНКТ А] Содержимое библиотеки:" << endl;
        if (books.empty()) {
            cout << "  Библиотека пуста." << endl;
        }
        else {
            for (const auto& b : books) {
                b.printInfo();
            }
        }
    }

    // ПУНКТ Б: Вывод количества через switch
    void countWithSwitch() const {
        int artCount = 0;
        int techCount = 0;

        for (const auto& b : books) {
            string type = b.getType();
            // Преобразуем строку в число для использования в switch
            int typeIndex = 2;
            if (type == "Художественная") typeIndex = 0;
            else if (type == "Техническая") typeIndex = 1;
            switch (typeIndex) {
            case 0:
                artCount++;
                break;
            case 1:
                techCount++;
                break;
            default:
                break;
            }
        }
        cout << "\n[ПУНКТ Б] Подсчет с использованием оператора switch:" 		<< endl;
        cout << "  Художественной литературы: " << artCount << endl;
        cout << "  Технической литературы: " << techCount << endl;
    }
    void countWithoutSwitch() const {
        int artCount = 0;
        int techCount = 0;
        for (const auto& b : books) {
            if (b.getType() == "Художественная") {
                artCount++;
            }
            else if (b.getType() == "Техническая") {
                techCount++;
            }
        }
        cout << "\n[ПУНКТ В] Подсчет без использования оператора switch:" 		<< endl;
        cout << "  Художественной литературы: " << artCount << endl;
        cout << "  Технической литературы: " << techCount << endl;
    }
};
int main() {
    // Настройка русского языка в консоли
    setlocale(LC_ALL, "Russian");
    cout << "==========================================" << endl;
    cout << "     Задание №2 (Библиотека)  " << endl;
    cout << "==========================================" << endl;
    // ВЫПОЛНЕНИЕ ПУНКТА А
    Library myLibrary;
    // Наполняем библиотеку разными книгами (Автор, Название, Тип)
    myLibrary.addBook(Book("Пушкин А.С.", "Евгений Онегин", "Художественная"));
    myLibrary.addBook(Book("Толстой Л.Н.", "Война и мир", "Художественная"));
    myLibrary.addBook(Book("Страуструп Б.", "Язык программирования C++", "Техническая"));
    myLibrary.addBook(Book("Дейтел Х.", "Как программировать на C++", "Техническая"));
    myLibrary.addBook(Book("Лермонтов М.Ю.", "Герой нашего времени", "Художественная"));
    // Проверка Примечания 2 попытка добавить книгу без названия
    cout << "\nПопытка добавить книгу без названия:" << endl;
    myLibrary.addBook(Book("Безымянный автор", "", "Техническая"));
    // Вывод содержимого результат Пункта А
    myLibrary.printAll();
    // ВЫПОЛНЕНИЕ ПУНКТА Б
    myLibrary.countWithSwitch();
    // ВЫПОЛНЕНИЕ ПУНКТА В
    myLibrary.countWithoutSwitch();
    cout << "\n==========================================" << endl;
    cout << "Программа завершена. Утечек памяти нет." << endl;
    cout << "(Использован std::vector для автоматического управления памятью)" << endl;
    return 0;
}
