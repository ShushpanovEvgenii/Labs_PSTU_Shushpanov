
#include <iostream>
#include <fstream>
#include <clocale>
using namespace std;

struct Node
{
    int data;
    Node* next;
    Node* prev;

    Node(int value);
};

struct DoubleList
{
    Node* head;
    Node* tail;

    DoubleList();

    void pushBack(int value);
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
    prev = nullptr;
}

DoubleList::DoubleList()
{
    head = nullptr;
    tail = nullptr;
}

void DoubleList::pushBack(int value)
{
    Node* newNode = new Node(value);

    if (head == nullptr)
    {
        head = newNode;
        tail = newNode;
        return;
    }

    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
}

void DoubleList::insertBefore(int key, int value)
{
    Node* current = head;

    while (current != nullptr && current->data != key)
    {
        current = current->next;
    }

    if (current == nullptr)
    {
        cout << "Ключ не найден!" << endl;
        return;
    }

    Node* newNode = new Node(value);

    newNode->next = current;
    newNode->prev = current->prev;

    if (current->prev == nullptr)
    {
        head = newNode;
    }
    else
    {
        current->prev->next = newNode;
    }

    current->prev = newNode;
}

void DoubleList::eraseK(int number, int K)
{
    if (number < 1 || K < 0)
    {
        cout << "Некорректные данные!" << endl;
        return;
    }

    Node* current = head;
    int i = 1;

    while (current != nullptr && i < number)
    {
        current = current->next;
        i++;
    }

    if (current == nullptr)
    {
        cout << "Элемент не найден!" << endl;
        return;
    }

    for (int j = 0; j < K && current != nullptr; j++)
    {
        Node* temp = current;
        current = current->next;

        if (temp->prev == nullptr)
        {
            head = current;
        }
        else
        {
            temp->prev->next = current;
        }

        if (current == nullptr)
        {
            tail = temp->prev;
        }
        else
        {
            current->prev = temp->prev;
        }

        delete temp;
    }
}

void DoubleList::print()
{
    Node* current = head;

    while (current != nullptr)
    {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

void DoubleList::save()
{
    ofstream file("doublelist.txt");

    if (!file)
    {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    Node* current = head;

    while (current != nullptr)
    {
        file << current->data << endl;
        current = current->next;
    }

    file.close();
    cout << "Список записан в файл!" << endl;
}

void DoubleList::destroy()
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    tail = nullptr;
}

void DoubleList::load()
{
    ifstream file("doublelist.txt");

    if (!file)
    {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    destroy();

    int value;

    while (file >> value)
    {
        pushBack(value);
    }

    file.close();
    cout << "Список восстановлен!" << endl;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    DoubleList list;

    int n, value;

    cout << "Количество элементов: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент: ";
        cin >> value;
        list.pushBack(value);
    }

    cout << "Исходный список: ";
    list.print();

    int number, K;

    cout << "Номер элемента для удаления: ";
    cin >> number;

    cout << "Количество элементов K: ";
    cin >> K;

    list.eraseK(number, K);

    cout << "После удаления: ";
    list.print();

    int key, newValue;

    cout << "Введите ключ: ";
    cin >> key;

    cout << "Введите новый элемент: ";
    cin >> newValue;

    list.insertBefore(key, newValue);

    cout << "После добавления: ";
    list.print();

    list.save();

    list.destroy();

    cout << "После уничтожения: ";
    list.print();

    list.load();

    cout << "После восстановления: ";
    list.print();

    list.destroy();

    return 0;
}
