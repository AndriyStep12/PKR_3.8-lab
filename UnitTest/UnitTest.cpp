#include "pch.h"
#include "CppUnitTest.h"
#include "../main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
	TEST_CLASS(DequeTests)
	{
	public:

		TEST_METHOD(TestPushBackAndCount)
		{
			Node* head = nullptr;
			Node* tail = nullptr;

			pushBack(head, tail, 5.0);
			pushBack(head, tail, 10.0);
			pushBack(head, tail, 15.0);
			int count = countElements(head);

			Assert::AreEqual(3, count);
			Assert::IsNotNull(head);
			Assert::IsNotNull(tail);
			Assert::AreEqual(5.0, head->data);
			Assert::AreEqual(15.0, tail->data);

			clearDeque(head, tail);
		}

		TEST_METHOD(TestCalculateOddSum)
		{
			Node* head = nullptr;
			Node* tail = nullptr;

			pushBack(head, tail, 3.0);
			pushBack(head, tail, 7.0);
			pushBack(head, tail, 2.0);
			pushBack(head, tail, 5.0);
			pushBack(head, tail, 1.0);

			double sum = calculateOddSum(head);

			Assert::AreEqual(18.0, sum);

			clearDeque(head, tail);
		}

		TEST_METHOD(TestCalculateEvenExpression)
		{
			Node* head = nullptr;
			Node* tail = nullptr;

			pushBack(head, tail, 10.0);
			pushBack(head, tail, 5.0);
			pushBack(head, tail, 8.0);
			pushBack(head, tail, 2.0);
			pushBack(head, tail, 4.0);
			pushBack(head, tail, 1.0);

			int n = countElements(head);
			double result = calculateEvenExpression(head, tail, n);

			Assert::AreEqual(16.0, result);

			clearDeque(head, tail);
		}

		TEST_METHOD(TestClearDeque)
		{
			Node* head = nullptr;
			Node* tail = nullptr;
			pushBack(head, tail, 100.0);
			pushBack(head, tail, 200.0);

			clearDeque(head, tail);

			Assert::IsNull(head);
			Assert::IsNull(tail);
			Assert::AreEqual(0, countElements(head));
		}
	};
}