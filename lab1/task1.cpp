#include <iostream>
#include <clocale> // Для русского языка
#include <iomanip>

using namespace std;

int main() {

    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите количество элементов массива (n): ";
    cin >> n;
    if (n <= 0) {
        cout << "Размер массива должен быть больше 0." << endl;
        return 1;
    }

    int* arr = new int[n];

    cout << "Введите " << n << " целых чисел:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Элемент [" << i << "]: ";
        cin >> arr[i];
    }

    cout << "\nСодержимое массива:" << endl;
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl << endl;
    cout << "Адрес начала массива (arr[0]): " << arr << endl;

    cout << "\nРасстояние элементов от начала массива:" << endl;
    cout << setw(10) << "Индекс" << setw(15) << "Значение" << setw(20) << "Адрес" << setw(20) << "Смещение (байт)" << endl;
    cout << string(65, '-') << endl;

    for (int i = 0; i < n; i++) {
        // &arr[i] - адрес текущего элемента
        ptrdiff_t offset = (char*)&arr[i] - (char*)arr;

        cout << setw(10) << i
            << setw(15) << arr[i]
            << setw(20) << &arr[i]
            << setw(20) << offset << endl;
    }
    delete[] arr;
    return 0;
}
