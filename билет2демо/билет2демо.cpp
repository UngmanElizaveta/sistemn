// билет2демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
using namespace std;
int a = 5;
int b = 5;

int add(int a, int b)
{
	return a + b;
}
int* ptr = (int*)add(a, b);
void printResult(int _ptr)
{
	_ptr = (int)ptr;
	cout << "Результат" <<_ptr<< endl;
}
int main()
{
	setlocale(0, "rus");
	printResult((int)ptr);
	return 0;
}
