// билет11демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<Windows.h>
using namespace std;
int counter1 = 0;
int counter2 = 0;
int counter3= 0;
HANDLE hEvent;
DWORD WINAPI ThreadOne(LPVOID param)
{
    WaitForSingleObject(hEvent, INFINITE);
    while (counter1 < 100)
    {
        counter1++;
        Sleep(30);
    }
    return 0;
}
DWORD WINAPI ThreadTwo(LPVOID param)
{
    while (counter2 < 100)
    {
        counter2++;
        Sleep(50);
        if(counter2>=100 && counter3>=100)
        {
            SetEvent(hEvent);
        }
    }
    return 0;
}
DWORD WINAPI ThreadThree(LPVOID param)
{
    while (counter3 < 100)
    {
        counter3++;
        Sleep(100);
        if (counter2 >= 100 && counter3 >= 100)
        {
            SetEvent(hEvent);
        }
    }
    return 0;
}

int main()
{
    setlocale(0, "rus");
    hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    HANDLE hTread1 = CreateThread(NULL, 0, ThreadOne, NULL, NULL, NULL);
    HANDLE hTread2 = CreateThread(NULL, 0, ThreadTwo, NULL, NULL, NULL);
    HANDLE hTread3 = CreateThread(NULL, 0, ThreadThree, NULL, NULL, NULL);
    while (true)
    {
        Sleep(1000);
        cout << "----" << endl;
        cout << "Счетчик первого потока равен = " << counter1 << endl;
        cout << "Счетчик второго потока равен = " << counter2 << endl;
        cout << "Счетчик третьего потока равен = " << counter3 << endl;
       
        if (counter1 >= 100 && counter2 >= 100 && counter3 >= 100) break;
    }
    WaitForSingleObject(hTread1, INFINITE);
    WaitForSingleObject(hTread2, INFINITE);
    WaitForSingleObject(hTread3, INFINITE);

    ResetEvent(hEvent);

    CloseHandle(hTread1);
    CloseHandle(hTread2);
    CloseHandle(hTread3);
    CloseHandle(hEvent);

    return 0;
}


