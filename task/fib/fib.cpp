#include <iostream>
#include <clocale>
using namespace std;

int fib(int n)
{
	if (n == 1)
	{
		return 0;
	}
	if (n == 2)
	{
		return 1;
	}
	return fib(n - 2) + fib(n - 1);
}

int main()
{
	setlocale(LC_ALL, ".UTF8");
	int n;
	cout << "Введите количество чисел: ";
	cin >> n;
	cout << "Сумма первых " << n << " чисел Фибоначчи: " << fib(n);
	return 0;
}