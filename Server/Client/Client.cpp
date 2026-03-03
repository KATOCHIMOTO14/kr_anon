// ==================== CLIENT.CPP ====================
#include <windows.h>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>
using namespace std;

int main(int argc, char* argv[])
{
    setlocale(0, "ru");
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    if (argc < 3) {
        cout << "Ошибка: недостаточно параметров" << endl;
        _getch();
        return 1;
    }

    // Получаем дескрипторы каналов
    HANDLE hWrite = (HANDLE)_strtoui64(argv[1], NULL, 10);
    HANDLE hRead = (HANDLE)_strtoui64(argv[2], NULL, 10);

    cout << "========== CLIENT ==========" << endl;
    cout << "Client запущен, ожидает размер от Server..." << endl;

    DWORD bytes;
    int size;

    // Читаем размер массива
    if (!ReadFile(hRead, &size, sizeof(size), &bytes, NULL)) {
        cout << "Ошибка чтения размера от Server" << endl;
        CloseHandle(hRead);
        CloseHandle(hWrite);
        _getch();
        return 1;
    }

    cout << "Client получил размер массива: " << size << endl;

    // Запрос размера буфера экрана
    COORD bufferSize;
    cout << "\nВведите размер буфера экрана (ширина высота): ";
    cin >> bufferSize.X >> bufferSize.Y;

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleScreenBufferSize(hConsole, bufferSize);

    // Запрос размера курсора
    CONSOLE_CURSOR_INFO cursorInfo;
    cout << "Введите размер курсора (1-100): ";
    cin >> cursorInfo.dwSize;
    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    // Генерируем массив случайных чисел
    srand((unsigned int)time(NULL));
    int* arr = new int[size];

    cout << "\nСгенерированный массив:" << endl;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
        cout << arr[i] << " ";
    }
    cout << endl;

    // Отправляем массив Server'у
    cout << "\nОтправка массива Server'у..." << endl;
    if (!WriteFile(hWrite, arr, size * sizeof(int), &bytes, NULL)) {
        cout << "Массив успешно отправлен Server'у" << endl;
    }

    delete[] arr;
    CloseHandle(hRead);
    CloseHandle(hWrite);

    cout << "\nClient завершил работу. Нажмите любую клавишу..." << endl;
    _getch();
    return 0;
}