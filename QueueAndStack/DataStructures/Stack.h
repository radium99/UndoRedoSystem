#pragma once

template <typename T, size_t Size = 100>
class Stack
{
public:
	Stack()
		:topI(0)
	{
	}

	bool Push(const T&  cmd)
	{
		if (IsFull())
		{
			return false;
		}

		stack[topI++] = cmd;

		return true;
	}

	bool Pop()
	{
		if (IsEmpty())
		{
			return false;
		}

		--topI;
		return true;
	}

	bool IsFull() const
	{
		return topI >= Size;
	}

	bool IsEmpty() const
	{
		return topI == 0;
	}

	T Top() const
	{
		if (IsEmpty())
		{
			return T();
		}

		return stack[topI - 1];
	}

	void Show() const
	{
		for (std::string cmd : stack)
		{
			std::cout << cmd<<" ";
		}
		std::cout << "\n";
	}

private:

	T stack[Size];

	int topI;
};