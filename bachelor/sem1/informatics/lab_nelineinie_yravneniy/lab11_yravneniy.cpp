#include <iostream>
#include <cmath>
#include <iomanip>
#include <clocale>
using namespace std;

double equation(double x)
{
    return x - 2 + sin(1 / x);
}

double derivative(double x)
{
    return 1 - cos(1 / x) / (x * x);
}

double iteration(double (*f)(double), double a, double b, double eps) 
{
    double x = (a + b) / 2;
    double next = 2 - sin(1 / x);
    double difference = abs(next - x);

    int n = 0;

    while (difference > eps && n < 10000)
    {
        x = next;
        next = 2 - sin(1 / x);

        difference = abs(next - x);

        n++;
    }

    cout << "Количество итераций: " << n << endl;
    return next;
}

double newton(double (*f)(double), double (*df)(double), double a, double b, double eps)
{
    double x = (a + b) / 2;
    double next = x - f(x) / df(x);
    double difference = abs(next - x);
    int n = 0;

    while (difference > eps && n < 1000)
    {
        x = next;
        next = x - f(x) / df(x);
        difference = abs(next - x);
        n++;
    }

    cout << "Количество итераций: " << n << endl;
    return next;
}

double bisection(double (*f)(double), double a, double b, double eps)
{
    double c;
    int n = 0;

    while ((b - a) / 2 > eps)
    {
        c = (a + b) / 2;

        if (f(a) * f(c) < 0)
            b = c;
        else
            a = c;

        n++;
    }

    c = (a + b) / 2;

    cout << "Количество итераций: " << n << endl;
    return c;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    double a = 1;
    double b = 2;
    double eps = 0.000001;

    cout << fixed << setprecision(7);

    cout << "Метод итераций:" << endl;
    cout << "Корень: " << iteration(equation, a, b, eps) << endl;

    cout << endl;

    cout << "Метод Ньютона:" << endl;
    cout << "Корень: " << newton(equation, derivative, a, b, eps) << endl;

    cout << endl;

    cout << "Метод половинного деления:" << endl;
    cout << "Корень: " << bisection(equation, a, b, eps) << endl;

    return 0;
}
