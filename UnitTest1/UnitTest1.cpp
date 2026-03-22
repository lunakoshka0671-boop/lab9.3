#include "pch.h"
#include "CppUnitTest.h"
#include "../lab9.3/Source.cpp"

// Підключи сюди свій cpp файл зі структурою та функціями, наприклад:
// #include "../ТвійПроект/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace EmployeeTests
{
	TEST_CLASS(EmployeeTests)
	{
	public:

		// Тест 1: Перевірка пошуку службовця за прізвищем
		TEST_METHOD(TestFindEmployeeBySurname)
		{
			// Arrange: Створюємо тестовий масив службовців
			int size = 3;
			Employee* arr = new Employee[size];
			arr[0] = { "Шевченко Т.Г.", "Директор", 2010, 50000.0 };
			arr[1] = { "Франко І.Я.", "Менеджер", 2015, 30000.0 };
			arr[2] = { "Українка Л.", "Програміст", 2020, 45000.0 };

			// Act: Шукаємо існуючого та неіснуючого співробітників
			int foundIndex = findEmployeeBySurname(arr, size, "Франко І.Я.");
			int notFoundIndex = findEmployeeBySurname(arr, size, "Коцюбинський М.М.");

			// Assert: Перевіряємо, чи правильні індекси повернула функція
			Assert::AreEqual(1, foundIndex);   // Франко знаходиться під індексом 1
			Assert::AreEqual(-1, notFoundIndex); // Неіснуючий має повернути -1

			// Прибираємо за собою пам'ять
			delete[] arr;
		}

		// Тест 2: Перевірка сортування масиву за окладом (зростання)
		TEST_METHOD(TestSortBySalary)
		{
			// Arrange: Створюємо тестовий масив з переплутаними зарплатами
			int size = 3;
			Employee* arr = new Employee[size];
			arr[0] = { "Шевченко", "Директор", 2010, 50000.0 }; // Найбільша
			arr[1] = { "Франко", "Менеджер", 2015, 30000.0 };   // Найменша
			arr[2] = { "Українка", "Програміст", 2020, 45000.0 };// Середня

			// Act: Викликаємо функцію сортування
			sortBySalary(arr, size);

			// Assert: Перевіряємо порядок після сортування (має бути від найменшого до найбільшого)
			// 1. Франко (30000), 2. Українка (45000), 3. Шевченко (50000)

			// Використовуємо IsTrue для порівняння рядків (std::string), щоб уникнути помилок компіляції тестів
			Assert::IsTrue(arr[0].surnameInitials == "Франко");
			Assert::IsTrue(arr[1].surnameInitials == "Українка");
			Assert::IsTrue(arr[2].surnameInitials == "Шевченко");

			// Також можна перевірити самі суми окладів
			Assert::AreEqual(30000.0, arr[0].salary, 0.01);
			Assert::AreEqual(50000.0, arr[2].salary, 0.01);

			// Прибираємо за собою
			delete[] arr;
		}
	};
}
