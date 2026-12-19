// билет23демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<Windows.h>


using namespace std;
int main()
{
	setlocale(0, "rus");
	HANDLE hSem = CreateSemaphore(NULL, 2, 2, L"SempDemoVichisl");
	if (hSem == NULL)
	{
		cout << "Не удалось открыть семафор" << GetLastError() << endl;
	}
	wchar_t appName[] = L"D:\\экз сист демо\\билет23(child)демо\\x64\\Debug\\билет23(child)демо.exe ";
	STARTUPINFO si{};
	PROCESS_INFORMATION pi{};
	si.cb = sizeof(si);
	HANDLE hProess[4];
	for (int i = 0;i < 4;i++)
	{
		
		if(CreateProcess(NULL, appName, NULL, NULL, FALSE, NULL, NULL, NULL, &si, &pi))
		{
			cout << "Запуск процесса" << endl;
			hProess[i] = pi.hProcess;
		}
		else {
			cout << "дочерний процесс не создан" << endl;
		}
	}
	WaitForMultipleObjects(4, hProess, TRUE, INFINITE);

	cout << "Все процессы завершили работу" << endl;
	for (int i = 0;i < 4;i++)
	{
		CloseHandle(hProess[i]);
	}
	
	CloseHandle(hSem);

	return 0;
	




}


