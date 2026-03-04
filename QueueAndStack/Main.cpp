#include <iostream>
#include "DataStructures/Queue.h"
#include "DataStructures/Stack.h"

// 명령어 종류 enum 처리. (문자열보다 숫자로 처리하는게 성능이 더 좋기 때문)
enum class CommandType {
	Normal,
	Undo,
	Redo,
	Show,
	Quit
};

// 명령어 분류 및 매칭 함수.
CommandType ParseCmd(const std::string& cmd)
{
	if (cmd == "undo") { return CommandType::Undo; }
	if (cmd == "redo") { return CommandType::Redo; }
	if (cmd == "show") { return CommandType::Show; }
	if (cmd == "q") { return CommandType::Quit; }
	return CommandType::Normal;
}

int main()
{
	// Todo: 구현한 스택과 큐를 선언 해야 함.
	Queue<std::string, 50> cmdQ;

	Stack<std::string, 50> undoS;
	Stack<std::string, 50> redoS;

	
	
	while (true) // 실무에서는 true 무한루프를 선호함.(여러 조건 체크를 위해)
	{
		std::string command;

		// ‘A’, ‘B’, ‘C’, ‘D’, ‘E’ 키를 입력 받기
		std::cin >> command;
		
		// 받은 명령어 확인.
		CommandType cmd = ParseCmd(command);

		switch (cmd)
		{
		case CommandType::Normal:
			// 명령어 큐에 넣기: 큐는 현재 방식보다는 명령어를 한번에 여러 개 받을 때 활용성이 좋아 보인다.
			cmdQ.Enqueue(command);
			// 입력 Queue에 들어온 순서대로 Undo 스택에 기록
			undoS.Push(cmdQ.Peek());
			cmdQ.Dequeue();
			break;

		case CommandType::Undo: //“undo” 명령어를 입력하면 undo 실행
			if (undoS.IsEmpty()) { std::cout << "명령어를 수행할 수 없음." << "\n";  break; };
			std::cout<< "이전 명령어: " << undoS.Top() << "\n";
			redoS.Push(undoS.Top());
			undoS.Pop();
			break;

		case CommandType::Redo: //“redo” 명령어를 입력하면 redo 실행
			if (redoS.IsEmpty()) { std::cout << "명령어를 수행할 수 없음."<< "\n";  break; };
			std::cout<< "최근 명령어: " << redoS.Top() << "\n";
			undoS.Push(redoS.Top());
			redoS.Pop();
			break;

		//"show" 명령어를 입력하면 undo 스택과 redo 스택에 저장된 명령 내용 출력
		case CommandType::Show: 
			std::cout << "undo 스택: ";
			undoS.Show();
			std::cout << "redo 스택: ";
			redoS.Show();
			break;

		default: // CommandType::Quit인 경우.
			// 종료 처리.
			return 0;
		}
		
	}

	// 종료 처리.
	return 0;
}