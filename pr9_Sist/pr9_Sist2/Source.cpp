#include <iostream>
#include <Windows.h>
#include <conio.h>



int main(int argc, char* argv[])
{
	setlocale(LC_ALL, "RU");
	HANDLE hThread;
	hThread = (HANDLE)atoi(argv[1]);

	while (true) {
		std::cout << "1 - Стоп\n" << "2 - Старт\n" << "0 - Выйти\n";
		char answer = _getch();

		if (answer == '1') SuspendThread(hThread);
		else if (answer == '2') ResumeThread(hThread);
		else if (answer == '0') ExitProcess(0);

		system("cls");
	}
}