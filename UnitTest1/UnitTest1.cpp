#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_07.1.rec/Lab_07.1.rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        TEST_METHOD(TestSumFunction)
        {
            const int rowCount = 2, colCount = 3;
            int S = 0; 

            int** testArray = new int* [rowCount];
            testArray[0] = new int[colCount] { 11, 13, 14 };
            testArray[1] = new int[colCount] { 15, 26, 27 };

            Sum(testArray, rowCount, colCount, 0, 0, S);

            Assert::AreEqual(53, S);

            delete[] testArray[0];
            delete[] testArray[1];
            delete[] testArray;
        }

        TEST_METHOD(TestCountFunction)
        {
            const int rowCount = 2, colCount = 3;
            int N = 0;

            int** testArray = new int* [rowCount];
            testArray[0] = new int[colCount] { 11, 13, 14 };
            testArray[1] = new int[colCount] { 15, 26, 27 };

            Count(testArray, rowCount, colCount, N, 0, 0);

            Assert::AreEqual(3, N);

            delete[] testArray[0];
            delete[] testArray[1];
            delete[] testArray;
        }
	};
}
