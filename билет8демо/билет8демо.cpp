// билет8демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<Windows.h>
const int arrSize = 10;
int arr[arrSize] = { 0 };
HANDLE hSem;
using namespace std;
DWORD WINAPI ThreadAdd(LPVOID param)
{
	for (int i = 0;i < arrSize;i++)
	{
		Sleep(500);
		arr[i] = i + 1;
		ReleaseSemaphore(hSem, 1, NULL);
	}
	return 0;
}
DWORD WINAPI ThreadTransl(LPVOID param)
{
	for (int i = 0;i < arrSize;i++)
	{
		WaitForSingleObject(hSem, INFINITE);
		cout << "Элемент массива - " << i << " равен = " << arr[i] << endl;
		
	}
	return 0;
}
int main()
{
	setlocale(0, "rus");
	hSem = CreateSemaphore(NULL, 0, 2, NULL);
	HANDLE hThread1 = CreateThread(NULL, 0, ThreadAdd, NULL, NULL, NULL);
	HANDLE hThread2 = CreateThread(NULL, 0, ThreadTransl, NULL, NULL, NULL);

	cout << "Массив с его начальными значениями " << endl;
	for (int i = 0;i < arrSize;i++)
	{
		cout << "Элемент массива - " << i << " равен = " << arr[i] << endl;
	}

	cout << "Массив после изменеия его значений" << endl;

	WaitForSingleObject(hThread1, INFINITE);
	WaitForSingleObject(hThread2, INFINITE);

	CloseHandle(hThread1);
	CloseHandle(hThread2);
	CloseHandle(hSem);

	return 0;

}