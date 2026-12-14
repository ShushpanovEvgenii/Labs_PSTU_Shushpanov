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

struct List
{
    Node* head;

    List()
    {
        head = nullptr;
    }

    void pushBack(int value);
    void insertBefore(int key, int value);
    void eraseK(int number, int K);
    void coutt();
    void save();
    void destroy();
    void load();
};


void List::pushBack(int value)
{
    Node* newNode = new Node(value);

    if (head == nullptr)
    {
        head = newNode;
        return;
    }

    Node* current = head;

    while (current->next != nullptr)
    {
        current = current->next;
    }

    current->next = newNode;
}

void List::insertBefore(int key, int value)
{
    Node* current = head;
    Node* prev = nullptr;

    while (current != nullptr && current->data != key)
    {
        prev = current;
        current = current->next;
    }

    if (current == nullptr)
    {
        cout << "Ключ не найден!" << endl;
        return;
    }

    Node* newNode = new Node(value);

    newNode->next = current;

    if (prev == nullptr)
    {
        head = newNode;
    }
    else
    {
        prev->next = newNode;
    }
}

void List::eraseK(int number, int K)
{
    if (number < 1 || K < 0)
    {
        cout << "Некорректные данные!" << endl;
        return;
    }

    Node* current = head;
    Node* prev = nullptr;

    int i = 1;

    while (current != nullptr && i < number)
    {
        prev = current;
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
        delete temp;
    }

    if (prev == nullptr)
    {
        head = current;
    }
    else
    {
        prev->next = current;
    }
}

void List::coutt()
{
    Node* n = head;

    while (n != nullptr)
    {
        cout << n->data << " ";
        n = n->next;
    }

    cout << endl;
}

void List::save()
{
    ofstream file("list.txt");

    if (!file)
    {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    Node* n = head;

    while (n != nullptr)
    {
        file << n->data << endl;
        n = n->next;
    }

    file.close();

    cout << "Список записан в файл!" << endl;
}

void List::destroy()
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;

        delete temp;
    }
}

void List::load()
{
    ifstream file("list.txt");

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

    List list;

    int n, value;

    cout << "Введите количество элементов: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент: ";
        cin >> value;

        list.pushBack(value);
    }

    cout << "\nИсходный список: ";
    list.coutt();

    int number, K;

    cout << "\nВведите номер элемента для удаления: ";
    cin >> number;

    cout << "Введите количество элементов K: ";
    cin >> K;

    list.eraseK(number, K);

    cout << "После удаления: ";
    list.coutt();

    int key, newValue;

    cout << "\nВведите ключ: ";
    cin >> key;

    cout << "Введите новый элемент: ";
    cin >> newValue;

    list.insertBefore(key, newValue);

    cout << "После добавления: ";
    list.coutt();

    list.save();

    list.destroy();

    cout << "\nПосле уничтожения: ";
    list.coutt();

    list.load();

    cout << "После восстановления: ";
    list.coutt();

    list.destroy();

    return 0;
}
