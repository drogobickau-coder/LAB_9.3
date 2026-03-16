#include "pch.h"
#include "CppUnitTest.h"
#include "../LAB_9.3/lab.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace LabTest
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestSort)
		{
			const int n = 3;

			Zodiac arr[n];

			arr[0].name = "Ivan";
			arr[0].sign = Pisces;

			arr[1].name = "Oleg";
			arr[1].sign = Aries;

			arr[2].name = "Anna";
			arr[2].sign = Cancer;

			Sort(arr, n);

			Assert::AreEqual((int)Aries, (int)arr[0].sign);
			Assert::AreEqual((int)Cancer, (int)arr[1].sign);
			Assert::AreEqual((int)Pisces, (int)arr[2].sign);
		}

		TEST_METHOD(TestSearchMonth)
		{
			const int n = 2;

			Zodiac arr[n];

			arr[0].name = "Ivan";
			arr[0].birth[0] = 10;
			arr[0].birth[1] = 3;
			arr[0].birth[2] = 2000;

			arr[1].name = "Anna";
			arr[1].birth[0] = 5;
			arr[1].birth[1] = 7;
			arr[1].birth[2] = 2001;

			int month = 3;

			bool found = false;

			for (int i = 0; i < n; i++)
			{
				if (arr[i].birth[1] == month)
					found = true;
			}

			Assert::IsTrue(found);
		}

	};
}