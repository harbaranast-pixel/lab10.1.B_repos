#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h> 
using namespace std;

enum Speciality {
	ComputeSciense, Informatyka, MathsAndEconomics,
	PhysicsAndInformatyka, Trudove
};
string specialityStr[] = { "комп'ютерні науки", "інформатика", "математика та економіка",
"фізика та інформатика", "трудове навчання" };

struct Student
{
	string prizv;
	int kurs;
	Speciality speciality;
	int maths;
	int physics;
	union
	{
		int prog;
		int methods;
		int pedag;
	};
};

void Create(Student* s, const int N);
void Print(Student* s, const int N);
void LineSearch(Student* s, const int N);
int SearchFive(Student* s, const int N);

void Create(Student* s, const int N)
{
	int speciality;
	for (int i = 0; i < N; i++)
	{
		cout << "Студент №" << i + 1 << ":" << endl;

		cin.get();
		cin.sync();

		cout << "   прізвище: "; getline(cin, s[i].prizv);
		cout << "   курс: "; cin >> s[i].kurs;
		cout << "    спеціальність (0- комп'ютерні науки,  1-ітформатика, 2- математика та економіка, 3-фізика та інформатика, 4- трудове навчання): ";
		cin >> speciality;
		s[i].speciality = (Speciality)speciality;
		switch (s[i].speciality)
		{
		case ComputeSciense:
			cout << "    оцінка (математика): "; cin >> s[i].maths;
			cout << "    оцінка (фізика): "; cin >> s[i].physics;
			cout << "    оцінка (програмування): "; cin >> s[i].prog;
			break;
		case Informatyka:
			cout << "    оцінка (математика): "; cin >> s[i].maths;
			cout << "    оцінка (фізика): "; cin >> s[i].physics;
			cout << "     оцінка(чисельні методи): "; cin >> s[i].methods;
			break;
		case MathsAndEconomics:
		case PhysicsAndInformatyka:
		case Trudove:
			cout << "    оцінка (математика): "; cin >> s[i].maths;
			cout << "    оцінка (фізика): "; cin >> s[i].physics;
			cout << "     оцінка(педагогіка): "; cin >> s[i].pedag;
			break;

		}
		cout << endl;
	}
}

void Print(Student* s, const int N)
{
	cout << "=============================================================================================================================="
		<< endl;
	cout << "|  №  |   Прізвище   | Курс |       Спеціальність       | Математика | Фізика | Програмування | Методи числення | Педагогіка |"
		<< endl;
	cout << "------------------------------------------------------------------------------------------------------------------------------"
		<< endl;
	for (int i = 0; i < N; i++)
	{
		cout << "| " << setw(3) << right << i + 1 << " ";
		cout << "| " << setw(13) << left << s[i].prizv
			<< "| " << setw(4) << right << s[i].kurs << " "
			<< "| " << setw(26) << left << specialityStr[s[i].speciality];
		cout << "| " << setw(10) << right << s[i].maths << " | " << setw(6) << right << s[i].physics << " ";
		switch (s[i].speciality)
		{
		case ComputeSciense:
			cout << "| " << setw(13) << setprecision(2) << fixed << right << s[i].prog
				<< " |" << setw(16) << " " << " |" << setw(11) << " " << " |" << endl;
			break;
		case Informatyka:
			cout << "| " << setw(13) << " " << " |" << setw(16) << setprecision(2) << fixed <<
				right << s[i].methods << " |" << setw(11) << " " << " |" << endl;
			break;
		case MathsAndEconomics:
		case PhysicsAndInformatyka:
		case Trudove:
			cout << "| " << setw(13) << " " << " |" << setw(16) << " "
				<< " |" << setw(11) << right << s[i].pedag << " |" << endl;
			break;
		}
	}
	cout << "=============================================================================================================================="
		<< endl;
	cout << endl;
}

void LineSearch(Student* s, const int N)
{
	cout << "Прізвище студента, які вчаться без 3(на 'відмінно' і 'добре'): " << endl;
	for (int i = 0; i < N; i++) {
		if (s[i].speciality == ComputeSciense)
			if (s[i].prog > 3 && s[i].maths > 3 && s[i].physics > 3)
				cout << s[i].prizv << endl;
		if (s[i].speciality == Informatyka)
			if (s[i].methods > 3 && s[i].maths > 3 && s[i].physics > 3)
				cout << s[i].prizv << endl;
		if (s[i].speciality == MathsAndEconomics || s[i].speciality == PhysicsAndInformatyka ||
			s[i].speciality == Trudove)
			if (s[i].pedag > 3 && s[i].maths > 3 && s[i].physics > 3)
				cout << s[i].prizv << endl;
	}
}

int SearchFive(Student* s, const int N)
{
	int count = 0;
	for (int i = 0; i < N; i++)
		if (s[i].physics == 5)
			count++;
	return count;

}

int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int N;
	cout << "Введіть N: "; cin >> N;

	Student* s = new Student[N];

	Create(s, N);
	Print(s, N);
	LineSearch(s, N);

	cout << "Кількість судентів, які отримали 5 з фізики: " << SearchFive(s, N) << endl;

	delete[] s;

	return 0;

}
