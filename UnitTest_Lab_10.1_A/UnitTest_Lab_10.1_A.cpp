#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_10.1_A/student.h"
#include "../Lab_10.1_A/functions.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestStudents
{
    TEST_CLASS(UnitTestStudents)
    {
    public:

        TEST_METHOD(TestCountLowerThan4)
        {
            Student s[3] = {
                {"Лука", 2, IK, 3, 4, 5},
                {"Гуль", 3, RI, 2, 3, 2},
                {"Микуляк", 1, IK, 5, 5, 5}
            };

            int result = CountLowerThan4(s, 3);
            Assert::AreEqual(1, result);
        }

        TEST_METHOD(TestFindWorstSubject)
        {
            Student s[3] = {
                {"Лука", 2, IK, 5, 4, 3},
                {"Гуль", 3, RI, 4, 5, 4},
                {"Микуляк", 1, IK, 3, 4, 5}
            };

            int worst = FindWorstSubject(s, 3);
            Assert::AreEqual(0, worst);
        }

        TEST_METHOD(TestCreateData)
        {
            Student s[3];

            s[0] = { "Лука", 2, IK, 4, 5, 3 };
            s[1] = { "Гуль", 3, RI, 2, 3, 2 };
            s[2] = { "Микуляк", 1, IK, 5, 5, 5 };

            Assert::AreEqual(std::string("Лука"), s[0].prizv);
            Assert::AreEqual(static_cast<int>(IK), static_cast<int>(s[0].spec));
            Assert::AreEqual(2, s[0].kurs);
            Assert::AreEqual(4, s[0].fiz);
        }
    };
}