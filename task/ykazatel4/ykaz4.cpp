
#include <iostream>
using namespace std;

int main()
{
    int a = 5, b = 8;

    // Создаём первую ссылку на a
    int& r = a;

    // Создаём вторую ссылку на a
    int& s = a;

    // Создаём независимую копию a
    int copy = a;

    cout << "Nachalo: a = " << a
        << ", b = " << b
        << ", copy = " << copy << endl;

    // Изменяем a через ссылку r
    r = b;

    cout << "Posle r = b: a = " << a
        << ", b = " << b
        << ", copy = " << copy << endl;

    // Увеличиваем a через ссылку s
    s += 2;

    cout << "Posle s += 2: a = " << a
        << ", b = " << b
        << ", copy = " << copy << endl;

    // Присваиваем b значение копии
    b = copy;

    cout << "Posle b = copy: a = " << a
        << ", b = " << b
        << ", copy = " << copy << endl;

    // Итоговый вывод
    cout << "Itog: " << a << " " << b << " "
        << r << " " << s << " " << copy << endl;

    return 0;
}
