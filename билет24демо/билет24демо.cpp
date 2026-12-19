// билет24демо.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <ctime>
using namespace std;
void fun(int** matrix, int* sum, int N, int M)
{
    for (int i = 0;i < N;i++)
    {
        sum[i] = 0;
        for (int j = 0;j < M;j++)
        {
            sum[i] += matrix[i][j];
        }
    }
    for (int i = 0;i < N;i++)
    {
        cout << "Сумма = " << sum[i] << endl;
    }
}

int main()
{
    setlocale(0, "rus");
    srand(time(0));
    int N;
    int M;
    cin >> N;
    cin >>M;
    int** matrix = new int* [N];
    for (int i = 0;i < N;i++)
    {
        matrix[i] = new int[M];
    }
    for (int i = 0;i < N;i++)
    {
        for (int j = 0;j < M;j++)
        {
            matrix[i][j] = rand() % 100;
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    int* sum = new int[N];
    fun(matrix, sum, N, M);

    delete[]sum;
    for (int i = 0;i < N;i++)
    {
        delete matrix[i];
    }
    delete[] matrix;
    return 0;
































   /* setlocale(0, "rus");
    srand(time(0));
    cout << "Введите размеры матрицы" << endl;
    int N;
    int M;
   
    cin >> N;
    cin >> M;
    int** matrix = new int* [N];

    for (int i = 0;i < N;i++)
    {
        matrix[i] = new int[M];
    }

    for (int i = 0;i < N;i++)
    {
        for (int j = 0;j < M;j++)
        {
            matrix[i][j] = rand() % 100;
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    int* sum = new int[N];
    fun(matrix, sum, N, M);

    delete[] sum;
    for (int i = 0;i < N;i++)
    {
        delete matrix[i];
    }
    delete[] matrix;
   
    return 0;*/


    
}


