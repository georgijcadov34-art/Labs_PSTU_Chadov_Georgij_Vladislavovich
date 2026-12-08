#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

int* createArray(int n) {
    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100 - 20;
    }
    return arr;
}

void printArray(const int* arr, int n) {
    if (n <= 0 || arr == nullptr) {
        cout << "Массив пуст." << endl;
        return;
    }
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void removeLessThanAverage(int*& arr, int& n) {
    if (n <= 0 || arr == nullptr) return;

    long long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    double avg = static_cast<double>(sum) / n;
    cout << "Среднее арифметическое элементов: " << avg << endl;

    int newSize = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] >= avg) {
            newSize++;
        }
    }

    int* newArr = (newSize > 0) ? new int[newSize] : nullptr;
    int idx = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] >= avg) {
            newArr[idx++] = arr[i];
        }
    }

    delete[] arr;
    arr = newArr;
    n = newSize;
}

void addToFront(int*& arr, int& n, int key) {
    int newSize = n + 1;
    int* newArr = new int[newSize];

    newArr[0] = key;
    for (int i = 0; i < n; i++) {
        newArr[i + 1] = arr[i];
    }

    delete[] arr;
    arr = newArr;
    n = newSize;
}

void freeArray(int*& arr) {
    delete[] arr;
    arr = nullptr;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand(static_cast<unsigned int>(time(nullptr)));

    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    if (n <= 0) {
        cout << "Размер массива должен быть положительным числом." << endl;
        return 1;
    }

    int* arr = createArray(n);
    cout << "Исходный массив: ";
    printArray(arr, n);

    removeLessThanAverage(arr, n);
    cout << "Массив после удаления элементов меньше среднего: ";
    printArray(arr, n);

    int key;
    cout << "Введите значение ключа для добавления в начало массива: ";
    cin >> key;

    addToFront(arr, n, key);
    cout << "Итоговый массив после добавления ключа в начало: ";
    printArray(arr, n);

    freeArray(arr);

    return 0;
}