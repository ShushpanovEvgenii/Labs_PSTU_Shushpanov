
#include <iostream>
#include <fstream>
#include <clocale>
using namespace std;

struct Node
{
    int data;
    Node* next;

    Node(int value)
    {
        data = value;
        next = nullptr;
    }
};

struct Stack
{
    Node* top;
    int size;

    Stack()
    {
        top = nullptr;
        size = 0;
    }

    void push(int value);
    int pop();

    void pushBack(int value);
    void insertBefore(int key, int value);
    void insertK(int index, int K);
    void eraseK(int index, int K);

    void coutt();
    void printSort();

    void insertSorted(int value);
    void sortInsertion();
    void sortDescending();

    void save();
    void destroy();
    void load();
};

void Stack::push(int value)
{
    Node* temp = new Node(value);

    temp->next = top;
    top = temp;
    size++;
}

int Stack::pop()
{
    if (top == nullptr)
    {
        return 0;
    }

    Node* temp = top;
    int value = temp->data;

    top = top->next;

    delete temp;
    size--;

    return value;
}

void Stack::pushBack(int value)
{
    Stack buffer;

    while (size > 0)
    {
        buffer.push(pop());
    }

    push(value);

    while (buffer.size > 0)
    {
        push(buffer.pop());
    }
}

void Stack::insertBefore(int key, int value)
{
    if (top == nullptr)
    {
        cout << "Стек пуст!\n";
        return;
    }

    Stack buffer;

    while (size > 0 && top->data != key)
    {
        buffer.push(pop());
    }

    if (size == 0)
    {
        while (buffer.size > 0)
        {
            push(buffer.pop());
        }

        cout << "Элемент не найден!\n";
        return;
    }

    push(value);

    while (buffer.size > 0)
    {
        push(buffer.pop());
    }
}

void Stack::insertK(int index, int K)
{
    if (index < 1 || index > size + 1 || K < 0)
    {
        cout << "Неверные данные!\n";
        return;
    }

    if (K == 0)
    {
        return;
    }

    Stack buffer;
    Stack input;

    for (int i = 1; i < index; i++)
    {
        buffer.push(pop());
    }

    for (int i = 0; i < K; i++)
    {
        int value;

        cout << "Введите элемент: ";
        cin >> value;

        input.push(value);
    }

    while (input.size > 0)
    {
        push(input.pop());
    }

    while (buffer.size > 0)
    {
        push(buffer.pop());
    }
}

void Stack::eraseK(int index, int K)
{
    if (index < 1 || index > size || K < 0)
    {
        cout << "Неверные данные!\n";
        return;
    }

    if (K == 0)
    {
        return;
    }

    Stack buffer;

    for (int i = 1; i < index; i++)
    {
        buffer.push(pop());
    }

    for (int i = 0; i < K && size > 0; i++)
    {
        pop();
    }

    while (buffer.size > 0)
    {
        push(buffer.pop());
    }
}

void Stack::coutt()
{
    if (top == nullptr)
    {
        cout << "Стек пуст!\n";
        return;
    }

    Node* current = top;

    while (current != nullptr)
    {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

void Stack::printSort()
{
    cout << "Стек: ";
    coutt();
}

void Stack::insertSorted(int value)
{
    if (top == nullptr || top->data <= value)
    {
        push(value);
        return;
    }

    int temp = pop();

    insertSorted(value);

    push(temp);
}

void Stack::sortInsertion()
{
    if (top == nullptr)
    {
        return;
    }

    int value = pop();

    sortInsertion();

    insertSorted(value);

    printSort();
}

void Stack::sortDescending()
{
    if (size < 2)
    {
        cout << "Недостаточно элементов для сортировки!\n";
        return;
    }

    cout << "\nСортировка вставками по убыванию:\n";

    sortInsertion();

    cout << "Итоговый стек: ";
    coutt();
}

void Stack::save()
{
    ofstream file("stack.txt");

    if (!file.is_open())
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Node* current = top;

    while (current != nullptr)
    {
        file << current->data << endl;
        current = current->next;
    }

    file.close();

    cout << "Стек сохранен!\n";
}

void Stack::destroy()
{
    while (top != nullptr)
    {
        pop();
    }
}

void Stack::load()
{
    ifstream file("stack.txt");

    if (!file.is_open())
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    destroy();

    Stack buffer;
    int value;

    while (file >> value)
    {
        buffer.push(value);
    }

    while (buffer.size > 0)
    {
        push(buffer.pop());
    }

    file.close();

    cout << "Стек восстановлен!\n";
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    Stack stack;

    int n;
    int value;
    int number;
    int K;
    int key;

    cout << "Введите количество элементов: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент: ";
        cin >> value;

        stack.pushBack(value);
    }

    cout << "\nИсходный стек:\n";
    stack.coutt();

    cout << "\nВведите номер элемента для удаления: ";
    cin >> number;

    cout << "Введите количество элементов для удаления: ";
    cin >> K;

    stack.eraseK(number, K);

    cout << "\nПосле удаления:\n";
    stack.coutt();

    cout << "\nПеред каким элементом добавить новый элемент: ";
    cin >> key;

    cout << "Введите значение нового элемента: ";
    cin >> value;

    stack.insertBefore(key, value);

    cout << "\nПосле добавления:\n";
    stack.coutt();

    cout << "\nВведите индекс для добавления K элементов: ";
    cin >> number;

    cout << "Введите количество элементов: ";
    cin >> K;

    stack.insertK(number, K);

    cout << "\nПосле добавления K элементов:\n";
    stack.coutt();

    stack.save();

    stack.destroy();

    cout << "\nПосле уничтожения:\n";
    stack.coutt();

    stack.load();

    cout << "\nПосле восстановления:\n";
    stack.coutt();

    stack.sortDescending();

    stack.destroy();

    return 0;
}
