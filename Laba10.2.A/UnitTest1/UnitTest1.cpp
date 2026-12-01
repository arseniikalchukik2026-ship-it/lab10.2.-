// Unit-тест до лабораторної роботи № 10.2 (рівень А, варіант 6)
// Тестується функція PhysicalSort (фізичне впорядкування масиву структур):
// курс (зростання) -> оцінка з математики (зростання) -> прізвище (спадання)
#include "pch.h"
#include "CppUnitTest.h"
#include "C:\Users\Arseniy\Desktop\Project6\Laba10.2.A\Laba10.2.A\Laba10.2.A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest10_2_A
{
    TEST_CLASS(UnitTest10_2_A)
    {
    public:

        // створює студента (оцінки з фізики та інформатики для тесту не важливі)
        static Student Make(const string prizv, const int kurs, const int m)
        {
            Student st;
            st.prizv = prizv;
            st.kurs = kurs;
            st.spec = INFORMATYKA;
            st.fizyka = 4;
            st.matematyka = m;
            st.informatyka = 4;
            return st;
        }

        // перевірка всіх трьох критеріїв впорядкування
        TEST_METHOD(TestPhysicalSortAllCriteria)
        {
            const int N = 4;
            Student s[N];
            s[0] = Make("Ivanenko", 2, 4);
            s[1] = Make("Petrenko", 1, 5);
            s[2] = Make("Andriienko", 2, 4);
            s[3] = Make("Shevchenko", 1, 3);

            PhysicalSort(s, N);

            // 1 курс: спочатку математика 3, потім 5;
            // 2 курс, математика 4: прізвища за спаданням (Ivanenko, потім Andriienko)
            Assert::AreEqual(string("Shevchenko"), s[0].prizv);
            Assert::AreEqual(string("Petrenko"), s[1].prizv);
            Assert::AreEqual(string("Ivanenko"), s[2].prizv);
            Assert::AreEqual(string("Andriienko"), s[3].prizv);
        }

        // однакові курси та оцінки з математики – лише прізвища за спаданням
        TEST_METHOD(TestPhysicalSortSurnameDescending)
        {
            const int N = 3;
            Student s[N];
            s[0] = Make("Bondar", 3, 5);
            s[1] = Make("Zinchenko", 3, 5);
            s[2] = Make("Melnyk", 3, 5);

            PhysicalSort(s, N);

            Assert::AreEqual(string("Zinchenko"), s[0].prizv);
            Assert::AreEqual(string("Melnyk"), s[1].prizv);
            Assert::AreEqual(string("Bondar"), s[2].prizv);
        }

        // масив з одного елемента не змінюється
        TEST_METHOD(TestPhysicalSortOneElement)
        {
            Student s[1];
            s[0] = Make("Ivanenko", 2, 4);

            PhysicalSort(s, 1);

            Assert::AreEqual(string("Ivanenko"), s[0].prizv);
        }
    };
}