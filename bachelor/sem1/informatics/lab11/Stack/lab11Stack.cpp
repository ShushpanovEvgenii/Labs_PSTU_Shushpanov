
#include <iostream>
#include <fstream>
#include <clocale>
using namespace std;

struct Node
{
    int data;
    Node* next;

    Node(int value);
};

struct Stack
{
    Node* top;
    int size;

    Stack();

    void push(int value);
    int pop();
    void insertBefore(int key, int value);
    void eraseK(int number, int K);
    void print();
    void save();
    void destroy();
    void load();
};

Node::Node(int value)
{
    data = value;
    next = nullptr;
}

Stack::Stack()
{
    top = nullptr;
    size = 0;
}

void Stack::push(int value)
{
    Node* newNode = new Node(value);

    newNode->next = top;
    top = newNode;

    size++;
}

int Stack::pop()
{
    Node* temp = top;
    int value = temp->data;

    top = top->next;

    delete temp;
    size--;

    return value;
}

void Stack::insertBefore(int key, int value)
{
    Stack temp;
    bool found = false;

    while (top != nullptr && !found)
    {
        if (top->data == key)
        {
            push(value);
            found = true;
        }
        else
        {
            temp.push(pop());
        }
    }

    while (temp.top != nullptr)
    {
        push(temp.pop());
    }

    if (!found)
    {
        cout << "Ключ не найден!" << endl;
    }
}

void Stack::eraseK(int number, int K)
{
    if (number < 1 || K < 0 || number > size)
    {
        cout << "Некорректные данные!" << endl;
        return;
    }

    Stack temp;

    for (int i = 1; i < number; i++)
    {
        temp.push(pop());
    }

    for (int i = 0; i < K && top != nullptr; i++)
    {
        pop();
    }

    while (temp.top != nullptr)
    {
        push(temp.pop());
    }
}

void Stack::print()
{
    Node* current = top;

    while (current != nullptr)
    {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

void Stack::save()
{
    ofstream file("stack.txt");

    if (!file)
    {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    Node* current = top;

    while (current != nullptr)
    {
        file << current->data << endl;
        current = current->next;
    }

    file.close();
    cout << "Стек записан в файл!" << endl;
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

    if (!file)
    {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    destroy();

    Stack temp;
    int value;

    while (file >> value)
    {
        temp.push(value);
    }

    while (temp.top != nullptr)
    {
        push(temp.pop());
    }

    file.close();
    cout << "Стек восстановлен!" << endl;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    Stack stack;

    int n, value;

    cout << "Количество элементов: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент: ";
        cin >> value;
        stack.push(value);
    }

    cout << "Исходный стек: ";
    stack.print();

    int number, K;

    cout << "Номер элемента для удаления: ";
    cin >> number;

    cout << "Количество элементов K: ";
    cin >> K;

    stack.eraseK(number, K);

    cout << "После удаления: ";
    stack.print();

    int key, newValue;

    cout << "Введите ключ: ";
    cin >> key;

    cout << "Введите новый элемент: ";
    cin >> newValue;

    stack.insertBefore(key, newValue);

    cout << "После добавления: ";
    stack.print();

    stack.save();

    stack.destroy();

    cout << "После уничтожения: ";
    stack.print();

    stack.load();

    cout << "После восстановления: ";
    stack.print();

    stack.destroy();

    return 0;
}
