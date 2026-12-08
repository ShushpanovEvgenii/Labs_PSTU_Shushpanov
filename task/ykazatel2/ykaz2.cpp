
#include <iostream>
using namespace std;

int main()
{
    int a = 12;

    // Создаём указатель, который хранит адрес a
    int* ptr = &a;

    cout << "Nachalo: a = " << a << endl;

    // Создаём независимую копию значения a
    int copy = *ptr;

    cout << "Posle sozdaniya copy: ";
    cout << "a = " << a << ", copy = " << copy << endl;

    // Увеличиваем значение a через указатель
    (*ptr)++;

    cout << "Posle (*ptr)++: ";
    cout << "a = " << a << ", copy = " << copy << endl;

    // Итоговый вывод
    cout << "Itog: " << a << " " << copy << endl;

    return 0;
}
