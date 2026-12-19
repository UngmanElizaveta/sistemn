// билет3демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<Windows.h>
using namespace std;

int mass[10];
int* ptr = mass;
int num = 0;
double srNum = 0;
DWORD WINAPI ThreadNum(LPVOID param)
{
	
	for (int i = 0;i < 10;i++)
	{
		num += *ptr;
		ptr++;
	}
	srNum = num / 10;
	

	return 0;
}

int main()
{
	setlocale(0, "rus");
	
	cout << "Заполните массив цифрами от 0 до 9" << endl;
	for (int i = 0;i < 10;i++)
	{
		cout << "Введите число" << endl;
		cin >> mass[i];
	}
	HANDLE hThread = CreateThread(NULL, 0, ThreadNum, NULL, NULL, NULL);
	cout << "Массив" << endl;
	for (int i = 0;i < 10;i++)
	{
		cout<< mass[i] << " " << endl;
	}
	WaitForSingleObject(hThread, INFINITE);
	CloseHandle(hThread);
	cout << "Среднее занчение " << srNum << endl;
	return 0;
}

