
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

struct Queue
{
    Node* front;
    Node* rear;
    int size;

    Queue()
    {
        front = nullptr;
        rear = nullptr;
        size = 0;
    }

    void enqueue(int value);
    int dequeue();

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

void Queue::enqueue(int value)
{
    Node* temp = new Node(value);

    if (front == nullptr)
    {
        front = temp;
        rear = temp;
    }
    else
    {
        rear->next = temp;
        rear = temp;
    }

    size++;
}

int Queue::dequeue()
{
    if (front == nullptr)
    {
        return 0;
    }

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

void Queue::pushBack(int value)
{
    enqueue(value);
}

void Queue::insertBefore(int key, int value)
{
    if (front == nullptr)
    {
        cout << "Очередь пуста!\n";
        return;
    }

    Queue buffer;
    bool inserted = false;
    int count = size;

    for (int i = 0; i < count; i++)
    {
        int current = dequeue();

        if (!inserted && current == key)
        {
            buffer.enqueue(value);
            inserted = true;
        }

        buffer.enqueue(current);
    }

    while (buffer.size > 0)
    {
        enqueue(buffer.dequeue());
    }

    if (!inserted)
    {
        cout << "Элемент не найден!\n";
    }
}

void Queue::insertK(int index, int K)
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

    Queue buffer;
    int count = size;

    for (int i = 1; i <= count; i++)
    {
        if (i == index)
        {
            for (int j = 0; j < K; j++)
            {
                int value;

                cout << "Введите элемент: ";
                cin >> value;

                buffer.enqueue(value);
            }
        }

        buffer.enqueue(dequeue());
    }

    if (index == count + 1)
    {
        for (int i = 0; i < K; i++)
        {
            int value;

            cout << "Введите элемент: ";
            cin >> value;

            buffer.enqueue(value);
        }
    }

    while (buffer.size > 0)
    {
        enqueue(buffer.dequeue());
    }
}

void Queue::eraseK(int index, int K)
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

    Queue buffer;
    int count = size;

    for (int i = 1; i <= count; i++)
    {
        int value = dequeue();

        if (i < index || i >= index + K)
        {
            buffer.enqueue(value);
        }
    }

    while (buffer.size > 0)
    {
        enqueue(buffer.dequeue());
    }
}

void Queue::coutt()
{
    if (front == nullptr)
    {
        cout << "Очередь пуста!\n";
        return;
    }

    Node* current = front;

    while (current != nullptr)
    {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

void Queue::printSort()
{
    cout << "Очередь: ";
    coutt();
}

void Queue::insertSorted(int value)
{
    Queue buffer;
    bool inserted = false;
    int count = size;

    for (int i = 0; i < count; i++)
    {
        int current = dequeue();

        if (!inserted && value > current)
        {
            buffer.enqueue(value);
            inserted = true;
        }

        buffer.enqueue(current);
    }

    if (!inserted)
    {
        buffer.enqueue(value);
    }

    while (buffer.size > 0)
    {
        enqueue(buffer.dequeue());
    }
}

void Queue::sortInsertion()
{
    Queue sorted;

    while (size > 0)
    {
        int value = dequeue();

        sorted.insertSorted(value);

        cout << "Очередь: ";
        sorted.coutt();
    }

    while (sorted.size > 0)
    {
        enqueue(sorted.dequeue());
    }
}

void Queue::sortDescending()
{
    if (size < 2)
    {
        cout << "Недостаточно элементов для сортировки!\n";
        return;
    }

    cout << "\nСортировка вставками по убыванию:\n";

    sortInsertion();

    cout << "Итоговая очередь: ";
    coutt();
}

void Queue::save()
{
    ofstream file("queue.txt");

    if (!file.is_open())
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Node* current = front;

    while (current != nullptr)
    {
        file << current->data << endl;
        current = current->next;
    }

    file.close();

    cout << "Очередь сохранена!\n";
}

void Queue::destroy()
{
    while (front != nullptr)
    {
        dequeue();
    }
}

void Queue::load()
{
    ifstream file("queue.txt");

    if (!file.is_open())
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    destroy();

    int value;

    while (file >> value)
    {
        enqueue(value);
    }

    file.close();

    cout << "Очередь восстановлена!\n";
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    Queue queue;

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

        queue.pushBack(value);
    }

    cout << "\nИсходная очередь:\n";
    queue.coutt();

    cout << "\nВведите номер элемента для удаления: ";
    cin >> number;

    cout << "Введите количество элементов для удаления: ";
    cin >> K;

    queue.eraseK(number, K);

    cout << "\nПосле удаления:\n";
    queue.coutt();

    cout << "\nПеред каким элементом добавить новый элемент: ";
    cin >> key;

    cout << "Введите значение нового элемента: ";
    cin >> value;

    queue.insertBefore(key, value);

    cout << "\nПосле добавления:\n";
    queue.coutt();

    cout << "\nВведите индекс для добавления K элементов: ";
    cin >> number;

    cout << "Введите количество элементов: ";
    cin >> K;

    queue.insertK(number, K);

    cout << "\nПосле добавления K элементов:\n";
    queue.coutt();

    queue.save();

    queue.destroy();

    cout << "\nПосле уничтожения:\n";
    queue.coutt();

    queue.load();

    cout << "\nПосле восстановления:\n";
    queue.coutt();

    queue.sortDescending();

    queue.destroy();

    return 0;
}
