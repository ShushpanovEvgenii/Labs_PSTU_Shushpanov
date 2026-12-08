
#include <iostream>
using namespace std;

int main()
{
    int a = 10;
    int b = 20;

    // Создаём ссылку r на переменную a
    int& r = a;

    cout << "Nachalnye znacheniya: ";
    cout << "a = " << a << ", b = " << b << endl;

    // Присваиваем a значение b через ссылку r
    r = b;

    cout << "Posle r = b: ";
    cout << "a = " << a << ", b = " << b << endl;

    // Увеличиваем a на 1 через ссылку r
    r++;

    cout << "Posle r++: ";
    cout << "a = " << a << ", b = " << b << endl;

    // Итоговый вывод
    cout << "Itog: " << a << " " << b << endl;

    return 0;
}
