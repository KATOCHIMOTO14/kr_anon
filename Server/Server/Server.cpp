// ==================== SERVER.CPP ====================
#include <windows.h>
#include <iostream>
#include <conio.h>
using namespace std;

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    int size;
    cout << "========== СЕРВЕР ==========" << endl;
    cout << "Введите размер массива: ";
    cin >> size;

    SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };

    HANDLE hClientRead, hClientWrite;   // Канал для Client
    HANDLE hSumRead, hSumWrite;         // Канал для Sum

    // Создаем анонимные каналы
    if (!CreatePipe(&hClientRead, &hClientWrite, &sa, 0)) {
        cout << "Ошибка создания канала для Client" << endl;
        _getch();
        return 1;
    }

    if (!CreatePipe(&hSumRead, &hSumWrite, &sa, 0)) {
        cout << "Ошибка создания канала для Sum" << endl;
        CloseHandle(hClientRead);
        CloseHandle(hClientWrite);
        _getch();
        return 1;
    }

    // Запрещаем наследование ненужных сторон
    SetHandleInformation(hClientRead, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(hSumWrite, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION piClient, piSum;
    char cmd[256];

    // Запускаем процесс Client
    sprintf_s(cmd, "Client.exe %llu %llu",
        (unsigned long long)hClientWrite,
        (unsigned long long)hClientRead);

    if (!CreateProcessA(NULL, cmd, NULL, NULL, TRUE,
        CREATE_NEW_CONSOLE, NULL, NULL, &si, &piClient)) {
        cout << "Ошибка запуска Client" << endl;
        _getch();
        return 1;
    }
    CloseHandle(piClient.hThread);

    cout << "\nНажмите ПКМ (правую кнопку мыши), чтобы передать размер Client'у" << endl;

    DWORD bytes;
    bool running = true;
    char key;

    // Ожидаем ПКМ для отправки размера
    while (true) {
        if (GetAsyncKeyState(VK_RBUTTON) & 0x0001) {
            cout << "\nПередача размера Client'у..." << endl;
            WriteFile(hClientWrite, &size, sizeof(size), &bytes, NULL);
            cout << "Размер " << size << " передан Client" << endl;
            break;
        }
        Sleep(100);
    }
    
    cout << "\nТеперь Client сгенерирует массив и отправит его обратно" << endl;

    // Получаем массив от Client
    int* arr = new int[size];
    cout << "Ожидание массива от Client..." << endl;

    if (ReadFile(hClientRead, arr, size * sizeof(int), &bytes, NULL)) {
        cout << "Получен массив от Client:" << endl;
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
    else {
        cout << "Ошибка получения массива от Client" << endl;
        delete[] arr;
        _getch();
        return 1;
    }

    // Запускаем процесс Sum
    sprintf_s(cmd, "Sum.exe %llu %llu",
        (unsigned long long)hSumRead,
        (unsigned long long)hSumWrite);

    if (!CreateProcessA(NULL, cmd, NULL, NULL, TRUE,
        CREATE_NEW_CONSOLE, NULL, NULL, &si, &piSum)) {
        cout << "Ошибка запуска Sum" << endl;
        _getch();
        return 1;
    }
    CloseHandle(piSum.hThread);


    cout << "\nНажмите ЛКМ (левую кнопку мыши), чтобы передать массив Sum'у" << endl;

    // Ожидаем ЛКМ для отправки массива Sum
    while (true) {
        if (GetAsyncKeyState(VK_LBUTTON) & 0x0001) {
            cout << "\nПередача массива Sum'у..." << endl;

            // Передаем размер Sum
            WriteFile(hSumWrite, &size, sizeof(size), &bytes, NULL);

            // Передаем массив
            WriteFile(hSumWrite, arr, size * sizeof(int), &bytes, NULL);
            cout << "Массив передан Sum" << endl;
            break;
        }
        Sleep(100);
    }

        // Получаем результат от Sum
        int sum;
        cout << "Ожидание результата от Sum..." << endl;

        bool received = false;
        for (int i = 0; i < 10; i++) {
            if (ReadFile(hSumRead, &sum, sizeof(sum), &bytes, NULL)) {
                received = true;
                break;
            }
            Sleep(50);
        }

        if (received) {
            cout << "\n========== РЕЗУЛЬТАТ ==========" << endl;
            cout << "Сумма квадратов чисел, больших N = " << sum << endl;
            cout << "================================" << endl;
        }
        else {
            cout << "Ошибка получения результата от Sum" << endl;
        }

        delete[] arr;

        // Закрываем дескрипторы
        CloseHandle(hClientRead);
        CloseHandle(hClientWrite);
        CloseHandle(hSumRead);
        CloseHandle(hSumWrite);
        CloseHandle(piClient.hProcess);
        CloseHandle(piSum.hProcess);

        cout << "\nСервер завершил работу. Нажмите любую клавишу..." << endl;
        _getch();
        return 0;
    
}