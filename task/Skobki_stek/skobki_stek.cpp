#include <iostream>
#include <clocale>
#include <string>
using namespace std;

struct Node
{
	Node* next;
	char data;
};

struct Stack
{
	Node* head;
	int size;
};

void setNode(Node*& temp, char data, Node* next)
{
	temp = new Node;
	temp->next = next;
	temp->data = data;
}

void SetStack(Stack& MyStack)
{
	MyStack.head = nullptr;
	MyStack.size = 0;
}

void Push(Stack& MyStack, char data)
{
	Node* newNode;
	setNode(newNode, data, MyStack.head);
	MyStack.head = newNode;
	MyStack.size++;
}

void Pop(Stack& MyStack)
{
	if (MyStack.head != nullptr)
	{
		Node* temp = MyStack.head;

		MyStack.head = MyStack.head->next;
		delete temp;
		MyStack.size--;
	}
}

void ClearSteck(Stack& MyStack)
{
	while (MyStack.head != nullptr)
	{
		Pop(MyStack);
	}
}

bool Check(string s)
{
	Stack MyStack;
	SetStack(MyStack);

	bool f = true;

	for (int i = 0;i < s.size() && f==true;i++)
	{
		char data = s[i];
		if (data == '(' || data == '[' || data == '{')
		{
			Push(MyStack, data);
		}
		else if (data == ')' || data == ']' || data == '}')
		{
			if (MyStack.head == nullptr)
			{
				f = false;
			}
			else
			{
				if ((data == ')' && MyStack.head->data == '(') ||
					(data == ']' && MyStack.head->data == '[') ||
					(data == '}' && MyStack.head->data == '{'))
				{
					Pop(MyStack);
				}
				else
				{
					f = false;
				}
			}
		}
	}
	if (MyStack.head != nullptr)
	{
		f = false;
	}
	ClearSteck(MyStack);
	return f;
}

int main()
{
	setlocale(LC_ALL, ".UTF8");
	string s;
	cout << "Введите предложение: ";
	getline(cin, s);
	if (Check(s))
	{
		cout << "Все скобки расположены верно";
	}
	else
	{
		cout << "Ошибка! Скобки расположены неверно";
	}

	return 0;
}
