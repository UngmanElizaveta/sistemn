// билет4демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <conio.h>
using namespace std;
DWORD WINAPI Count(LPVOID param) {
	for (int i = 0;i < 10;i++) {
		cout << "Счет:" << i << endl;
		Sleep(1000);
	}
	return 0;
}
int main() {
	setlocale(0, "rus");
	wchar_t lpname[256] = L"D:\\экз сист демо\\билет4(child)демо\\x64\\Debug\\билет4(child)демо.exe ";
	wchar_t lphandle[256];
	STARTUPINFO si{};
	PROCESS_INFORMATION pi{};
	si.cb = sizeof(si);
	HANDLE hTread;
	DWORD IdThread;
	cout << "Нажмите любую клавишу, чтобы начать счетчик потока" << endl;
	_getch();
	hTread = CreateThread(NULL, 0, Count, NULL, 0, &IdThread);
	if (hTread == NULL) {
		cout << "Поток не создан" << endl;
		GetLastError();
	}
	if (!SetHandleInformation(hTread, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT))
	{
		std::cout << "Наследование не изменилось, нажмите любую клавишу, чтобы закончить";
		_getch();
		return GetLastError();

	}

	_itow_s((int)hTread, lphandle, 10);
	wcscat_s(lpname, lphandle);
	if (!CreateProcess(NULL, lpname, NULL, NULL, TRUE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi))
	{
		cout << "Процесс не создан" << endl;
		GetLastError();
	}
	CloseHandle(pi.hProcess);
	CloseHandle(pi.hThread);
	WaitForSingleObject(hTread, INFINITE);
	return 0;
}

