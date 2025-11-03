#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
using namespace std;

struct Calculation {
	double num1;
	double num2;
	char operation;
	double result;
};

double performCalculation(double a, double b, char op) {
	switch (op) {
	case '+':
		return a + b;
	case '-':
		return a - b;
	case '*':
		return a * b;
	case '/':
		if (b != 0) {
			return a / b;
		}
		else {
			cout << "Ошибка: на 0 делить нельзя\n";
			return 0;
		}

	default:
		cout << "Ошибка: неизвестная операция\n";
		return 0;
	}
}


void showHistory(const vector<Calculation>& history) {
	if (history.empty()) {
		cout << "История операций пуста\n";
		return;
	}

	cout << "\n=== История операций ===\n";
	for (size_t i = 0; i < history.size(); i++) {
		const Calculation& calc = history[i];
		cout << i + 1 << ". " << calc.num1 << calc.operation << calc.num2 << "=" << calc.result << "\n";
	}
	cout << "============================\n";
}

void showMenu() {
	cout << "\n==== Калькулятор ====\n";
	cout << "1 - Новая операция\n";
	cout << "2 - Показать историю операций\n";
	cout << "3- Очистить историю операций\n";
	cout << "4 - ВЫХОД\n";
	cout << "Выберите действие: ";
}

int main() {
	vector <Calculation> history;
	int choice;


	setlocale(LC_ALL, "RU");

	cout << "Добро пожаловать в калькулятор!\n";

	do {
		showMenu();
		cin >> choice;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "Ошибка: введите число от 1 до 4!\n";
			continue;
		}

		switch (choice) {
		case 1: {
			double num1, num2;
			char operation;

			cout << "Введите первое число: ";
			cin >> num1;

			cout << "Введите операцию (+,-,*,/): ";
			cin >> operation;

			cout << "Введите второе число: ";
			cin >> num2;


			double result = performCalculation(num1, num2, operation);

			Calculation calc = { num1, num2, operation, result };
			history.push_back(calc);


			cout << fixed << setprecision(2);
			cout << "Результат: " << num1 << " " << operation << num2 << " " << operation << "=" << result << "\n";
			break;
		}

		case 2:
			showHistory(history);
			break;

		case 3:
			history.clear();
			break;

		case 4:
			cout << "До свидания!";
			break;

		default:
			cout << "Неверный выбор! Попробуйте еще раз.\n";
			break;

		}
	} while (choice != 4);

	return 0;
}