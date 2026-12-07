#include <iostream>
#include <fstream>
#include <clocale>
#include <cstdio>
using namespace std;

struct State
{
	char name[50];
	char capital[50];
	int population;
	double area;
};

void creatFile()
{
	ofstream fout("states.txt", ios::binary);
	if (!fout)
	{
		cout << "Ошибка открытия файла!";
		return;
	}

	int n;
	cout << "Количество государств: ";
	cin >> n;

	State s;
	for (int i = 0;i < n;i++)
	{
		cout << "Название: ";
		cin >> s.name;

		cout << "Столица: ";
		cin >> s.capital;

		cout << "Население: ";
		cin >> s.population;

		cout << "Площадь: ";
		cin >> s.area;

		cout << endl;

		fout.write((char*)&s, sizeof(State));
		
	}
	fout.close();
}

void coutFile()
{
	ifstream fin("states.txt", ios::binary);
	if (!fin)
	{
		cout << "Ошибка открытия файла!";
		return;
	}

	State s;
	while (fin.read((char*)&s, sizeof(State)))
	{
		cout << "Название: " << s.name << endl;
		cout << "Столица: " << s.capital << endl;
		cout << "Население: " << s.population << endl;
		cout << "Площадь: " << s.area << endl;
		cout << endl;
	}
	
	fin.close();
}

int findState(int number)
{
	ifstream fin("states.txt", ios::binary);
	State s;
	int i = 1;
	while (fin.read((char*)&s, sizeof(State)))
	{
		if (i == number)
		{
			fin.close();
			return 1;
		}
		i++;
	}
	fin.close();
	return 0;
}

void deleteStates(int limit)
{
	ifstream fin("states.txt", ios::binary);
	ofstream fout("temp.txt", ios::binary);

	State s;

	while (fin.read((char*)&s, sizeof(State)))
	{
		if (s.population >= limit)
		{
			fout.write((char*)&s, sizeof(State));
		}
	}

	fin.close();
	fout.close();
	remove("states.txt");
	rename("temp.txt", "states.txt");
}

void addState(int number)
{
	if (!findState(number))
	{
		cout << "Такого номера нет!";
		return;
	}

	ifstream fin("states.txt", ios::binary);
	ofstream fout("temp.txt", ios::binary);
	State s;
	int i = 1;
	while (fin.read((char*)&s, sizeof(State)))
	{
		fout.write((char*)&s, sizeof(State));
		if (i == number)
		{
			State newState;

			cout << "Название: ";
			cin >> newState.name;

			cout << "Столица: ";
			cin >> newState.capital;

			cout << "Население: ";
			cin >> newState.population;

			cout << "Площадь: ";
			cin >> newState.area;

			fout.write((char*)&newState, sizeof(State));
		}

		i++;
	}

	fin.close();
	fout.close();
	remove("states.txt");
	rename("temp.txt", "states.txt");
}

int main()
{
	setlocale(LC_ALL, ".UTF8");

	creatFile();

	cout << "Исходный файл:\n";
	coutFile();
	cout << endl;

	int limit;
	cout << "Введите минимальное население: ";
	cin >> limit;
	cout << endl;

	deleteStates(limit);

	cout << "После удаления:\n";
	coutFile();
	cout << endl;

	int number;
	cout << "После какого номера добавить государство? ";
	cin >> number;

	cout << endl;

	addState(number);

	cout << "Итоговый файл:\n";
	coutFile();

	return 0;
}