// билет9демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<Windows.h>
using namespace std;
int counter1 = 0;
int counter2 = 0;
int counter3 = 0;
HANDLE hMutex;
DWORD WINAPI ThreadOne(LPVOID ppraram)
{
    while (true)
    {
        Sleep(150);
        WaitForSingleObject(hMutex, INFINITE);
      
        counter1++;
       
        if (counter1 >= 50)
        {
            cout << "Перввый поток первым достиг значения 50" << endl;
            break;
        }

        ReleaseMutex(hMutex);
    }
    return 0;
}
DWORD WINAPI ThreadTwo(LPVOID ppraram)
{
    while (true)
    {
        Sleep(100);
        WaitForSingleObject(hMutex, INFINITE);
       
        counter2++;
       
      
        if (counter2 >= 50)
        {
            cout << "Второй поток первым достиг значения 50" << endl;
            break;
        }
        ReleaseMutex(hMutex);
    }
    return 0;
}
DWORD WINAPI ThreadThree(LPVOID ppraram)
{
    while (true)
    {
        Sleep(70);
        WaitForSingleObject(hMutex, INFINITE);
       
        counter3++;
      
      
       
        if (counter3 >= 50)
        {
            cout << "Третий поток первым достиг значения 50" << endl;
            break;
        }
        ReleaseMutex(hMutex);
    }
    return 0;
}


int main()
{
    setlocale(0, "rus");
    hMutex = CreateMutex(NULL, FALSE, NULL);
    HANDLE hThread1 = CreateThread(NULL, 0, ThreadOne, NULL, NULL, NULL);
    HANDLE hThread2 = CreateThread(NULL, 0, ThreadTwo, NULL, NULL, NULL);
    HANDLE hThread3 = CreateThread(NULL, 0, ThreadThree, NULL, NULL, NULL);
    while (true)
    {
        Sleep(1000);
        cout << "-----" << endl;
        cout << "Счетчик 1го потока - " << counter1 << endl;
        cout << "Счетчик 2го потока - " << counter2 << endl;
        cout << "Счетчик 3го потока - " << counter3 << endl;
        if (counter1 >= 50 || counter2 >= 50 || counter3 >= 50) break;
    }
   
    WaitForSingleObject(hThread1, INFINITE);
    WaitForSingleObject(hThread2, INFINITE);    
    WaitForSingleObject(hThread3, INFINITE);

    CloseHandle(hThread1);
    CloseHandle(hThread2);
    CloseHandle(hThread3);
    CloseHandle(hMutex);

    return 0;
}

