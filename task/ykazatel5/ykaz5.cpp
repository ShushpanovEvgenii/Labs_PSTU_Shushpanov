
#include <iostream>
using namespace std;

int main()
{
    int a = 2, b = 5, c = 8;

    // Указатель p указывает на переменную a
    int* p = &a;

    // Создаём ссылку r на переменную a
    int& r = a;

    // Создаём копию значения a
    int copy = *p;

    cout << "Nachalo: a = " << a
        << ", b = " << b
        << ", c = " << c
        << ", copy = " << copy << endl;

    // Присваиваем a значение b через указатель
    *p = b;

    cout << "Posle *p = b: ";
    cout << "a = " << a << ", b = " << b
        << ", c = " << c << endl;

    // Перенаправляем p на переменную c
    p = &c;

    cout << "Posle p = &c: ";
    cout << "a = " << a << ", b = " << b
        << ", c = " << c << endl;

    // Присваиваем a значение c через ссылку
    r = *p;

    cout << "Posle r = *p: ";
    cout << "a = " << a << ", b = " << b
        << ", c = " << c << endl;

    // Изменяем c через указатель
    *p = b + copy;

    cout << "Posle *p = b + copy: ";
    cout << "a = " << a << ", b = " << b
        << ", c = " << c << endl;

    // Перенаправляем p на переменную b
    p = &b;

    cout << "Posle p = &b: ";
    cout << "a = " << a << ", b = " << b
        << ", c = " << c << endl;

    // Присваиваем b значение a - copy
    *p = r - copy;

    cout << "Posle *p = r - copy: ";
    cout << "a = " << a << ", b = " << b
        << ", c = " << c << endl;

    // Увеличиваем a через ссылку r
    r++;

    cout << "Posle r++: ";
    cout << "a = " << a << ", b = " << b
        << ", c = " << c << endl;

    // Итоговый вывод
    cout << "Itog: " << a << " " << b << " "
        << c << " " << copy << endl;

    return 0;
}
