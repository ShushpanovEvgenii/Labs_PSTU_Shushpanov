
#include <iostream>
using namespace std;

int main()
{
    int a = 4, b = 9;

    // Указатель p указывает на a
    int* p = &a;

    // Копируем адрес p в q
    // Теперь q тоже указывает на a
    int* q = p;

    // Создаём ссылку r на переменную a
    int& r = *p;

    cout << "Nachalo: a = " << a
        << ", b = " << b << endl;

    // Перенаправляем p на переменную b
    p = &b;

    cout << "Posle p = &b: a = " << a
        << ", b = " << b << endl;

    // Прибавляем значение b к a через q и p
    *q += *p;

    cout << "Posle *q += *p: a = " << a
        << ", b = " << b << endl;

    // Присваиваем b значение a - 3
    *p = r - 3;

    cout << "Posle *p = r - 3: a = " << a
        << ", b = " << b << endl;

    // Теперь q тоже указывает на b
    q = p;

    cout << "Posle q = p: a = " << a
        << ", b = " << b << endl;

    // Прибавляем a к b
    *q += r;

    cout << "Posle *q += r: a = " << a
        << ", b = " << b << endl;

    // Итоговый вывод
    cout << "Itog: " << a << " " << b
        << " " << r << endl;

    return 0;
}
