// бидет14демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<Windows.h>
using namespace std;
int counter = 0;
HANDLE hMutex;
DWORD WINAPI ThreadCounter(LPVOID param)
{
    int idThread = (int)param;
    while (counter < 1000)
    {
        WaitForSingleObject(hMutex, INFINITE);
        counter++;
        ReleaseMutex(hMutex);
        Sleep(300);
       
    }
    return 0;
}



int main()
{
    setlocale(0, "rus");
    hMutex = CreateMutex(NULL, FALSE, NULL);
  /*  HANDLE hThread1 = CreateThread(NULL, 0, ThreadCounter, NULL, NULL, NULL);
    HANDLE hThread2 = CreateThread(NULL, 0, ThreadCounter2, NULL, NULL, NULL);
    HANDLE hThread3 = CreateThread(NULL, 0, ThreadCounter3, NULL, NULL, NULL);
    HANDLE hThread4 = CreateThread(NULL, 0, ThreadCounter4, NULL, NULL, NULL);
   */
    HANDLE hThread1[4];
    for (int i = 0;i < 4;i++)
    {
         hThread1[i] = CreateThread(NULL, 0, ThreadCounter, NULL, NULL, NULL);
         cout << "работает " << hThread1[i] << " -й поток" << endl;
    }
    while (true)
    {
        cout << "--------" << endl;
        cout << "счетчик равен = " << counter << endl;
        if (counter == 1000)break;
        Sleep(1000);
    }
    for (int i = 0;i < 4;i++)
    {
        WaitForSingleObject(hThread1[i], INFINITE);
    }
    for (int i = 0;i < 4;i++)
    {
        CloseHandle(hThread1[i]);
    }
   /* WaitForSingleObject(hThread1, INFINITE);
    WaitForSingleObject(hThread2, INFINITE);
    WaitForSingleObject(hThread3, INFINITE);
    WaitForSingleObject(hThread4, INFINITE);

    CloseHandle(hThread1);
    CloseHandle(hThread2);
    CloseHandle(hThread3);
    CloseHandle(hThread4);*/
    CloseHandle(hMutex);

    return 0;



}

