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
    void insertK(int index, int K);
    void eraseK(int index, int K);
    void coutt();
    void printSort(Node* sorted, Node* current);
    void sortDescending();
    void save();
    void destroy();
    void load();
};

void List::pushBack(int value)
{
    Node* temp = new Node(value);

    if (head == nullptr)
    {
        head = temp;
        return;
    }

    Node* current = head;

    while (current->next != nullptr)
    {
        current = current->next;
    }

    current->next = temp;
}

void List::insertBefore(int key, int value)
{
    if (head == nullptr)
    {
        cout << "Список пуст!\n";
        return;
    }

    if (head->data == key)
    {
        Node* temp = new Node(value);
        temp->next = head;
        head = temp;
        return;
    }

    Node* current = head;

    while (current->next != nullptr && current->next->data != key)
    {
        current = current->next;
    }

    if (current->next == nullptr)
    {
        cout << "Элемент не найден!\n";
        return;
    }

    Node* temp = new Node(value);
    temp->next = current->next;
    current->next = temp;
}

void List::insertK(int index, int K)
{
    if (index < 1 || K < 0)
    {
        cout << "Неверные данные!\n";
        return;
    }

    if (K == 0)
    {
        return;
    }

    Node** position = &head;

    for (int i = 1; i < index; i++)
    {
        if (*position == nullptr)
        {
            cout << "Неверный индекс!\n";
            return;
        }

        position = &((*position)->next);
    }

    for (int i = 0; i < K; i++)
    {
        int value;

        cout << "Введите элемент: ";
        cin >> value;

        Node* temp = new Node(value);

        temp->next = *position;
        *position = temp;

        position = &(temp->next);
    }
}

void List::eraseK(int index, int K)
{
    if (index < 1 || K < 0)
    {
        cout << "Неверные данные!\n";
        return;
    }

    if (K == 0)
    {
        return;
    }

    Node** position = &head;

    for (int i = 1; i < index; i++)
    {
        if (*position == nullptr)
        {
            cout << "Неверный индекс!\n";
            return;
        }

        position = &((*position)->next);
    }

    if (*position == nullptr)
    {
        cout << "Элемент не найден!\n";
        return;
    }

    for (int i = 0; i < K && *position != nullptr; i++)
    {
        Node* temp = *position;
        *position = temp->next;
        delete temp;
    }
}

void List::coutt()
{
    if (head == nullptr)
    {
        cout << "Список пуст!\n";
        return;
    }

    Node* current = head;

    while (current != nullptr)
    {
        cout << current->data << " ";
        current = current->next;
    }

    cout << endl;
}

void List::printSort(Node* sorted, Node* current)
{
    Node* temp = sorted;

    while (temp != nullptr)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }

    cout << "| ";

    temp = current;

    while (temp != nullptr)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }

    cout << endl;
}

void List::sortDescending()
{
    if (head == nullptr || head->next == nullptr)
    {
        cout << "Недостаточно элементов для сортировки!\n";
        return;
    }

    Node* sorted = head;
    Node* current = head->next;

    sorted->next = nullptr;

    cout << "\nСортировка по убыванию:\n";

    printSort(sorted, current);

    while (current != nullptr)
    {
        Node* next = current->next;

        if (current->data > sorted->data)
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Node* temp = sorted;

            while (temp->next != nullptr &&
                temp->next->data >= current->data)
            {
                temp = temp->next;
            }

            current->next = temp->next;
            temp->next = current;
        }

        printSort(sorted, next);

        current = next;
    }

    head = sorted;

    cout << "Итоговый список: ";
    coutt();
}

void List::save()
{
    ofstream file("list.txt");

    if (!file.is_open())
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    Node* current = head;

    while (current != nullptr)
    {
        file << current->data << endl;
        current = current->next;
    }

    file.close();

    cout << "Список сохранен!\n";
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

    if (!file.is_open())
    {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    destroy();

    int value;

    while (file >> value)
    {
        pushBack(value);
    }

    file.close();

    cout << "Список восстановлен!\n";
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    List list;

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

        list.pushBack(value);
    }

    cout << "\nИсходный список:\n";
    list.coutt();

    cout << "\nВведите номер элемента для удаления: ";
    cin >> number;

    cout << "Введите количество элементов для удаления: ";
    cin >> K;

    list.eraseK(number, K);

    cout << "\nПосле удаления:\n";
    list.coutt();

    cout << "\nПеред каким элементом добавить новый элемент: ";
    cin >> key;

    cout << "Введите значение нового элемента: ";
    cin >> value;

    list.insertBefore(key, value);

    cout << "\nПосле добавления:\n";
    list.coutt();

    cout << "\nВведите индекс для добавления K элементов: ";
    cin >> number;

    cout << "Введите количество элементов: ";
    cin >> K;

    list.insertK(number, K);

    cout << "\nПосле добавления K элементов:\n";
    list.coutt();

    list.save();

    list.destroy();

    cout << "\nПосле уничтожения:\n";
    list.coutt();

    list.load();

    cout << "\nПосле восстановления:\n";
    list.coutt();

    list.sortDescending();

    list.destroy();

    return 0;
}
