#pragma once

// 템플릿으로 만들어서 여러 곳에서 사이즈 조절가능 및 사용.
// 초기 명령어들을 저장.
template<typename T, size_t Size = 100>
class Queue
{
public:
	//QueueCreateQueue(MaxQueueSize);
	
	Queue()
		:rear(0), front(0)
	{
	}

	bool Enqueue(const T& cmd) 
	{
		if (IsFull())
		{
			return false;
		}

		queue[rear] = cmd;
		rear = (rear + 1) % (Size + 1);

		return true;
	}

	bool Dequeue()
	{
		if (IsEmpty())
		{
			return false;
		}

		front = (front + 1) % (Size + 1);
		return true;
	}

	bool IsEmpty() const
	{
		return front == rear;
	}

	const T Peek() const
	{
		if (IsEmpty()) { return T{}; }
		return queue[front];
	}


	bool IsFull() const
	{
		return (rear + 1) % (Size + 1 ) == front;
	}


private:
	T queue[Size + 1];

	int front;
	int rear;

};