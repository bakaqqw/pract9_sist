#include <iostream>
#include <Windows.h>
#include <conio.h>

PROCESS_INFORMATION CreateNewProcess(wchar_t lpszAppName[]) {
	STARTUPINFO si;
	PROCESS_INFORMATION piApp;

	ZeroMemory(&si, sizeof(STARTUPINFO));
	si.cb = sizeof(STARTUPINFO);

	if (!CreateProcess(NULL, lpszAppName, NULL, NULL, TRUE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &piApp)) {
		std::cout << "Дочерний процесс не создан\n";
		_getch();
	}

	return piApp;
}

volatile int n = 0;
DWORD WINAPI Counter() {
	while (true) {
		std::cout << n << std::endl;
		n++;
		Sleep(1000);
	}
	return 0;
}

int main()
{
	setlocale(LC_ALL, "RUS");

	HANDLE hThread;
	DWORD IDThread;
	wchar_t lpszNewProc[256] = L"C:\\Users\\st310-02\\Desktop\\pr9_SistBatuhtin\\x64\\Debug\\pr9_SistBatuhtin2.exe ";
	wchar_t lpz[256] = L"";

	hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Counter, NULL, HANDLE_FLAG_INHERIT, &IDThread);
	if (hThread == NULL)
		return GetLastError();

	if (!SetHandleInformation(hThread, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT))
		return GetLastError();

	_itow_s((int)hThread, lpz, 10);
	wcscat_s(lpszNewProc, lpz);

	PROCESS_INFORMATION piCounter = CreateNewProcess(lpszNewProc);

	wchar_t lpszWordName[] = L"C:\\Program Files\\Microsoft Office\\root\\Office16\\WINWORD.EXE ";
	wchar_t lpszExcelName[] = L"C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.EXE ";
	wchar_t lpszPaintName[] = L"C:\\Windows\\system32\\mspaint.exe ";
	wchar_t lpszNotepadName[] = L"C:\\Windows\\system32\\notepad.exe";

	PROCESS_INFORMATION piApps[100] = { 0 };

	int i = 0;
	while (i < 100) {
		std::cout << "1 - Word\n" << "2 - Excel\n" << "3 - Paint\n" << "4 - Notepad\n" << "5 - Закрыть последнее\n" << "0 - Выход\n";
		char answer = _getch();
		switch (answer) {
		case '1':
			piApps[i] = CreateNewProcess(lpszWordName);
			i++;
			break;
		case '2':
			piApps[i] = CreateNewProcess(lpszExcelName);
			i++;
			break;
		case '3':
			piApps[i] = CreateNewProcess(lpszPaintName);
			i++;
			break;
		case '4':
			piApps[i] = CreateNewProcess(lpszNotepadName);
			i++;
			break;
		case '5':
			i--;
			if (piApps[i].hProcess != NULL) {
				TerminateProcess(piApps[i].hProcess, 0);
				CloseHandle(piApps[i].hProcess);
				CloseHandle(piApps[i].hThread);
				break;
			}
			else {
				std::cout << "Нет запущенных процессов\n";
				break;
			}
		case '0':
			ExitProcess(0);
			break;
		}

		system("cls");
	}

	WaitForSingleObject(hThread, INFINITE);

	return 0;
}