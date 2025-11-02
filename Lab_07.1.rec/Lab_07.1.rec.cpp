//Лабораторна робота 7.1.рек
// Варіант 16

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <time.h>
#include <locale.h>
#include <windows.h>
using namespace std;

void Create(int** z, const int rowCount, const int colCount, const int Low, const int High, int i, int j);
void Print(int** z, const int rowCount, const int colCount, int i, int j);
void Sort(int** z, const int rowCount, const int colCount);
void Change(int** z, const int row1, const int row2, const int colCount, int j = 0);
void Sum(int** a, const int rowCount, const int colCount, int i, int j, int& S);
void Count(int** z, const int rowCount, const int colCount, int& N, int i, int j);
void Replace(int** z, const int rowCount, const int colCount, int i=0, int j=0);


int main()
{
	setlocale(LC_ALL, "Ukrainian");
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	srand((unsigned)time(NULL));

	const int rowCount = 7;
	const int colCount = 5;

	int Low = 11;
	int High = 67;

	int S = 0;
	int N = 0;

	int** Z = new int* [rowCount];
	for (int i = 0; i < rowCount; i++)
	{
		Z[i] = new int[colCount];
	}

	Create(Z, rowCount, colCount, Low, High, 0, 0);
	cout << "Початковий масив:" << endl;
	Print(Z, rowCount, colCount, 0, 0);
	cout << "------------------------------------------" << endl;

	Sort(Z, rowCount, colCount);
	cout << "Впорядкований масив:" << endl;
	Print(Z, rowCount, colCount, 0, 0);
	cout << "------------------------------------------" << endl;

	Count(Z, rowCount, colCount, N, 0, 0);
	Sum(Z, rowCount, colCount, 0, 0, S);
	cout << "Кількість елементів масиву:" << N << endl;
	cout << "Сума елементів масиву:" << S << endl;
	cout << "------------------------------------------" << endl;

	Replace(Z, rowCount, colCount);
	cout << "Масив з заміною:" << endl;
	Print(Z, rowCount, colCount, 0, 0);
	cout << "------------------------------------------" << endl;


	for (int i = 0; i < rowCount; i++)
		delete[] Z[i];
	delete[] Z;

	return 0;
}

void Create(int** z, const int rowCount, const int colCount, const int Low, const int High, int i, int j)
{
	z[i][j] = Low + rand() % (High - Low + 1);
	if (j < colCount - 1)
		Create(z, rowCount, colCount, Low, High, i, j + 1);
	else
		if (i < rowCount - 1)
			Create(z, rowCount, colCount, Low, High, i + 1, 0);
}

void Print(int** z, const int rowCount, const int colCount, int i, int j)
{
	cout << setw(4) << z[i][j];
	if (j < colCount - 1)
		Print(z, rowCount, colCount, i, j + 1);
	else
		if (i < rowCount - 1)
		{
			cout << endl;
			Print(z, rowCount, colCount, i + 1, 0);
		}
		else
			cout << endl << endl;
}

void Sort(int** z, const int rowCount, const int colCount)
{
	if (rowCount <= 1)
	{
		return;
	}

	for (int i1 = 0; i1 < rowCount - 1; i1++)
	{
		if ((z[i1][0] < z[i1 + 1][0])
			||
			(z[i1][0] == z[i1 + 1][0] &&
				z[i1][1] < z[i1 + 1][1])
			||
			(z[i1][0] == z[i1 + 1][0] &&
				z[i1][1] == z[i1 + 1][1] &&
				z[i1][2] < z[i1 + 1][2]))
		{
			Change(z, i1, i1 + 1, colCount);
		}
	}

	Sort(z, rowCount - 1, colCount);
}

void Change(int** z, const int row1, const int row2, const int colCount, int j)
{
	if (j == colCount)
	{
		return;
	}

	int tmp = z[row1][j];
	z[row1][j] = z[row2][j];
	z[row2][j] = tmp;

	Change(z, row1, row2, colCount, j + 1);
}

void Count(int** z, const int rowCount, const int colCount, int& N,
	int i = 0, int j = 0)
{

	if (i == rowCount)
	{
		return;
	}

	if (z[i][j] % 2 != 0 && z[i][j] % 13 != 0)
	{
		N++;
	}

	if (j + 1 < colCount)
	{
		Count(z, rowCount, colCount, N, i, j + 1);
	}
	else
	{
		Count(z, rowCount, colCount, N, i + 1, 0);
	}
}

void Sum(int** z, const int rowCount, const int colCount, int i, int j, int& S)
{
	if (z[i][j] % 2 != 0 && z[i][j] % 13 != 0)
		S += z[i][j];
	if (j < colCount - 1)
		Sum(z, rowCount, colCount, i, j + 1, S);
	else
		if (i < rowCount - 1)
			Sum(z, rowCount, colCount, i + 1, 0, S);
}

void Replace(int** z, const int rowCount, const int colCount, int i, int j)
{
	if (i == rowCount)
	{
		return;
	}

	if (z[i][j] % 2 != 0 && z[i][j] % 13 != 0)
	{
		z[i][j] = 0;
	}

	if (j + 1 < colCount)
	{
		Replace(z, rowCount, colCount, i, j + 1);
	}
	else
	{
		Replace(z, rowCount, colCount, i + 1, 0);
	}
}