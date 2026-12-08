#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>

using namespace std;

const int MAX_LINE = 256;

void createFileF1(const char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        cout << "Ошибка открытия" << filename << " для записи" << endl;
        return;
    }

    const char* lines[10] = {
        "Программирование на языке C++ в ПНИПУ\n",
        "Лабораторная работа номер девять\n",
        "Строковый ввод и вывод через fgets и fputs\n",
        "Изучение работы с текстовыми файлами\n",
        "Кафедра информационных технологий и автоматизированных систем\n",
        "Основы алгоритмизации и программирования на C++\n",
        "Обработка символьных массивов и подстрок\n",
        "Студент группы ИВТ-26-1б выполняет задание\n",
        "Поиск заданной подстроки в текстовом файле\n",
        "Проверка работы программы на языке C++\n"
    };

    for (int i = 0; i < 10; i++) {
        fputs(lines[i], f);
    }

    fclose(f);
}

void printFile(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        cout << "Ошибка открытия" << filename << " для чтения" << endl;
        return;
    }

    char buf[MAX_LINE];
    int lineNum = 1;
    while (fgets(buf, MAX_LINE, f) != NULL) {
        cout << lineNum << ": " << buf;
        lineNum++;
    }

    fclose(f);
}

int copyMatchingLines(const char* fileIn, const char* fileOut, const char* substr) {
    FILE* in = fopen(fileIn, "r");
    if (in == NULL) {
        cout << "Ошибка открытия исходного файла " << fileIn << endl;
        return -1;
    }

    FILE* out = fopen(fileOut, "w");
    if (out == NULL) {
        cout << "Ошибка открытия выходного файла " << fileOut << endl;
        fclose(in);
        return -1;
    }

    char buf[MAX_LINE];
    int count = 0;

    while (fgets(buf, MAX_LINE, in) != NULL) {
        if (strstr(buf, substr) != NULL) {
            fputs(buf, out);
            count++;
        }
    }

    fclose(in);
    fclose(out);
    return count;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const char* file1 = "F1.txt";
    const char* file2 = "F2.txt";

    createFileF1(file1);

    cout << "Содержимое исходного файла F1" << endl;
    printFile(file1);

    char substr[MAX_LINE];
    cout << endl << "Введите подстроку для поиска(с учетом регистра): ";
    cin.getline(substr, MAX_LINE);

    int matchedCount = copyMatchingLines(file1, file2, substr);

    if (matchedCount >= 0) {
        cout << endl << "Содержимое файла F2 (строки с подстрокой \"" << substr << "\")" << endl;
        if (matchedCount == 0) {
            cout << "Подходящих строк не найдено." << endl;
        } else {
            printFile(file2);
        }
        cout << endl << "Количество строк в файле F2: " << matchedCount << endl;
    }

    return 0;
}