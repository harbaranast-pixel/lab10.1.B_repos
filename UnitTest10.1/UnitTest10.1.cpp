
#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_10.1.B/lab_10_1.cpp"

			using namespace Microsoft::VisualStudio::CppUnitTestFramework;

			namespace UnitTest101
			{
				TEST_CLASS(UnitTest101)
				{
				public:

					TEST_METHOD(TestMethod1)
					{
						const int N = 2;
						Student* s = new Student[N];

						s[0].physics = 3;
						s[1].physics = 5;

						int count = SearchFive(s, 2);
						int expectedC = 1;

						s[0].prizv = "Ivanov";
						s[0].speciality = ComputeSciense;
						s[0].maths = 5;
						s[0].physics = 5;
						s[0].prog = 5;

						s[1].prizv = "Petrov";
						s[1].speciality = ComputeSciense;
						s[1].maths = 3;
						s[1].physics = 5;
						s[1].prog = 5;


						streambuf* originalCout = cout.rdbuf(); // Зберегли старий вихід
						stringstream capture;                   // Підготували "диктофон"
						cout.rdbuf(capture.rdbuf());            // Включили запис

						LineSearch(s, N);            // Викликали функцію

						cout.rdbuf(originalCout);               // Виключили запис (повернули як було)

						string result = capture.str();

						bool foundIvanov = result.find("Ivanov") != string::npos;
						Assert::IsTrue(foundIvanov);
						bool foundPetrov = result.find("Petrov") != string::npos;
						Assert::IsFalse(foundPetrov);
						Assert::AreEqual(expectedC, count);

						delete[] s;

					}
				};
			}