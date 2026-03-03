// ==================== SUM.CPP ====================
#include <windows.h>
#include <iostream>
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
    HANDLE hRead = (HANDLE)_strtoui64(argv[1], NULL, 10);
    HANDLE hWrite = (HANDLE)_strtoui64(argv[2], NULL, 10);

    cout << "========== SUM ==========" << endl;
    cout << "Sum запущен, ожидает данные от Server..." << endl;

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

    cout << "Sum получил размер массива: " << size << endl;

    // Читаем массив
    int* arr = new int[size];
    if (!ReadFile(hRead, arr, size * sizeof(int), &bytes, NULL)) {
        cout << "Ошибка чтения массива от Server" << endl;
        delete[] arr;
        CloseHandle(hRead);
        CloseHandle(hWrite);
        _getch();
        return 1;
    }

    cout << "Полученный массив:" << endl;
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;

    // Запрашиваем число N
    int N;
    cout << "\nВведите число N: ";
    cin >> N;

    // Вычисляем сумму квадратов чисел, больших N
    int sum = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > N) {
            sum += arr[i] * arr[i];
        }
    }

    cout << "Сумма квадратов чисел > " << N << " = " << sum << endl;

    cout << "\nДважды нажмите ЛКМ для отправки результата..." << endl;

    // Ожидаем двойного нажатия левой кнопки мыши
    while (true) {
        if (GetAsyncKeyState(VK_LBUTTON) & 0x0001) {
            Sleep(200);
            if (GetAsyncKeyState(VK_LBUTTON) & 0x0001) {
                break;
            }
        }
        Sleep(50);
    }

    // Отправляем результат Server'у
    cout << "Отправка результата Server'у..." << endl;
    if (hWrite != INVALID_HANDLE_VALUE && hWrite != NULL) {
        if (!WriteFile(hWrite, &sum, sizeof(sum), &bytes, NULL)) {
            cout << "Ошибка отправки результата" << endl;
        }
        else {
            cout << "Результат успешно отправлен Server'у" << endl;
            // !!! ИЗМЕНЕНО: Принудительно сбрасываем буфер
            FlushFileBuffers(hWrite);
        }
    }
    else {
        cout << "Ошибка: невалидный дескриптор для записи" << endl;
    }
    Sleep(100);

    delete[] arr;
    CloseHandle(hRead);
    CloseHandle(hWrite);

    cout << "\nSum завершил работу. Нажмите любую клавишу..." << endl;
    _getch();
    return 0;
}