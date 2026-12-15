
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

struct Queue
{
    Node* front;
    Node* rear;
    int size;

    Queue();

    void enqueue(int value);
    int dequeue();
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

Queue::Queue()
{
    front = nullptr;
    rear = nullptr;
    size = 0;
}

void Queue::enqueue(int value)
{
    Node* newNode = new Node(value);

    if (front == nullptr)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    size++;
}

int Queue::dequeue()
{
    Node* temp = front;
    int value = temp->data;

    front = front->next;

    if (front == nullptr)
    {
        rear = nullptr;
    }

    delete temp;
    size--;

    return value;
}

void Queue::insertBefore(int key, int value)
{
    Queue temp;
    bool found = false;

    while (front != nullptr)
    {
        int current = dequeue();

        if (current == key && !found)
        {
            temp.enqueue(value);
            found = true;
        }

        temp.enqueue(current);
    }

    while (temp.front != nullptr)
    {
        enqueue(temp.dequeue());
    }

    if (!found)
    {
        cout << "Ключ не найден!" << endl;
    }
}

void Queue::eraseK(int number, int K)
{
    if (number < 1 || K < 0 || number > size)
    {
        cout << "Некорректные данные!" << endl;
        return;
    }

    Queue temp;

    for (int i = 1; i < number; i++)
    {
        temp.enqueue(dequeue());
    }

    for (int i = 0; i < K && front != nullptr; i++)
    {
        dequeue();
    }

    while (front != nullptr)
    {
        temp.enqueue(dequeue());
    }

    while (temp.front != nullptr)
    {
        enqueue(temp.dequeue());
    }
}

void Queue::print()
{
    Node* current = front;

    while (current != nullptr)
    {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

void Queue::save()
{
    ofstream file("queue.txt");

    if (!file)
    {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    Node* current = front;

    while (current != nullptr)
    {
        file << current->data << endl;
        current = current->next;
    }

    file.close();
    cout << "Очередь записана в файл!" << endl;
}

void Queue::destroy()
{
    while (front != nullptr)
    {
        dequeue();
    }

    rear = nullptr;
}

void Queue::load()
{
    ifstream file("queue.txt");

    if (!file)
    {
        cout << "Ошибка открытия файла!" << endl;
        return;
    }

    destroy();

    int value;

    while (file >> value)
    {
        enqueue(value);
    }

    file.close();
    cout << "Очередь восстановлена!" << endl;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    Queue queue;

    int n, value;

    cout << "Количество элементов: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент: ";
        cin >> value;
        queue.enqueue(value);
    }

    cout << "Исходная очередь: ";
    queue.print();

    int number, K;

    cout << "Номер элемента для удаления: ";
    cin >> number;

    cout << "Количество элементов K: ";
    cin >> K;

    queue.eraseK(number, K);

    cout << "После удаления: ";
    queue.print();

    int key, newValue;

    cout << "Введите ключ: ";
    cin >> key;

    cout << "Введите новый элемент: ";
    cin >> newValue;

    queue.insertBefore(key, newValue);

    cout << "После добавления: ";
    queue.print();

    queue.save();

    queue.destroy();

    cout << "После уничтожения: ";
    queue.print();

    queue.load();

    cout << "После восстановления: ";
    queue.print();

    queue.destroy();

    return 0;
}
