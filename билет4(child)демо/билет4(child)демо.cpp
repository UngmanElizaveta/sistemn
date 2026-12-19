// билет4(child)демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <conio.h>
using namespace std;
int main(int argc, char* argv[]) {
	setlocale(0, "rus");
	HANDLE hTread;
	char c;
	hTread = (HANDLE)atoi(argv[1]);
	while (true) {
		cout << "p-приостановить" << endl;
		cout << "v-возобновить" << endl;
		cout << "z-закрыть" << endl;
		cin >> c;
		if (c == 'p') {
			SuspendThread(hTread);
		}
		if (c == 'v') {
			ResumeThread(hTread);
		}
		if (c == 'z') {
			cout << "close" << endl;
			break;
		}
	}
	TerminateProcess(hTread, 0);
	CloseHandle(hTread);
	return 0;
}

