// билет23(child)демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<Windows.h>
using namespace std;

int main()
{
    setlocale(0, "rus");
    HANDLE hSem = OpenSemaphore(SEMAPHORE_MODIFY_STATE, FALSE, L"SempDemoVichisl");
    WaitForSingleObject(hSem, INFINITE);
    if (hSem == NULL)
    {
        cout << "Не удалось открыть семафор" << GetLastError() << endl;
    }
    int sum = 0;
    for (int i = 0;i < 10;i++)
    {
        sum += i;
        Sleep(1000);
    }
    cout << "Сумма = " << sum << endl;
    Sleep(2000);
    ReleaseSemaphore(hSem, 1, NULL);
    CloseHandle(hSem);
    
    return 0;
}

