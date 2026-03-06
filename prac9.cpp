#include <iostream>
#include <Windows.h>
#include <conio.h>


bool counterRunning = false;
int counterValue = 0;
HANDLE hCounterThread = NULL;
DWORD counterThreadId = 0;


DWORD WINAPI CounterThread(LPVOID lpParam) {
    while (counterRunning) {
        counterValue++;
        std::cout << "Счетчик: " << counterValue << std::endl;
        Sleep(1000);
    }
    return 0;
}

int main()
{
    HANDLE wordProcesses[100];
    DWORD wordId[100];
    int i1 = 0;

    HANDLE excelProcesses[100];
    DWORD excelId[100];
    int i2 = 0;

    HANDLE paintProcesses[100];
    DWORD paintId[100];
    int i3 = 0;

    HANDLE notepadProcesses[100];
    DWORD notepadId[100];
    int i4 = 0;

    setlocale(LC_ALL, "RU");
    std::string Path1 = "C:\\Program Files\\Microsoft Office\\root\\Office16\\WINWORD.EXE";
    std::string Path2 = "C:\\Program Files\\Microsoft Office\\root\\Office16\\EXCEL.EXE";
    std::string Path3 = "C:\\Windows\\system32\\mspaint.exe";
    std::string Path4 = "C:\\Windows\\system32\\notepad.exe";

    int choose = 10;

    while (choose != 0) {
        std::cout << "\nВыберите что хотите сделать\n";
        std::cout << "1. Запустить Word\n";
        std::cout << "2. Запустить Excel\n";
        std::cout << "3. Запустить Paint\n";
        std::cout << "4. Запустить Notepad\n";

        std::cout << "5. Закрыть Word\n";
        std::cout << "6. Закрыть Excel\n";
        std::cout << "7. Закрыть Paint\n";
        std::cout << "8. Закрыть Notepad\n";

        std::cout << "9. Управление счетчиком\n";

        std::cout << "0. Выйти\n";

        std::cin >> choose;

        if (choose == 1) {
            STARTUPINFOA si;
            PROCESS_INFORMATION pi;

            ZeroMemory(&si, sizeof(si));
            si.cb = sizeof(si);
            ZeroMemory(&pi, sizeof(pi));

            if (CreateProcessA(Path1.c_str(), NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
                std::cout << "Word запущен\n";

                wordId[i1] = pi.dwProcessId;
                wordProcesses[i1] = pi.hProcess;
                i1++;
                CloseHandle(pi.hThread);
            }
        }
        else if (choose == 2) {
            STARTUPINFOA si;
            PROCESS_INFORMATION pi;

            ZeroMemory(&si, sizeof(si));
            si.cb = sizeof(si);
            ZeroMemory(&pi, sizeof(pi));

            if (CreateProcessA(Path2.c_str(), NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
                std::cout << "Excel запущен\n";

                excelId[i2] = pi.dwProcessId;
                excelProcesses[i2] = pi.hProcess;
                i2++;
                CloseHandle(pi.hThread);
            }
        }
        else if (choose == 3) {
            STARTUPINFOA si;
            PROCESS_INFORMATION pi;

            ZeroMemory(&si, sizeof(si));
            si.cb = sizeof(si);
            ZeroMemory(&pi, sizeof(pi));

            if (CreateProcessA(Path3.c_str(), NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
                std::cout << "Paint запущен\n";

                paintId[i3] = pi.dwProcessId;
                paintProcesses[i3] = pi.hProcess;
                i3++;
                CloseHandle(pi.hThread);
            }
        }
        else if (choose == 4) {
            STARTUPINFOA si;
            PROCESS_INFORMATION pi;

            ZeroMemory(&si, sizeof(si));
            si.cb = sizeof(si);
            ZeroMemory(&pi, sizeof(pi));

            if (CreateProcessA(Path4.c_str(), NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
                std::cout << "Notepad запущен\n";

                notepadId[i4] = pi.dwProcessId;
                notepadProcesses[i4] = pi.hProcess;
                i4++;
                CloseHandle(pi.hThread);
            }
        }
        else if (choose == 5) {
           
            if (i1 == 0) {
                std::cout << "Нет запущенных Word процессов\n";
            }
            else {
                int lastIndex = i1 - 1; 

                if (wordProcesses[lastIndex] != NULL) {
                    TerminateProcess(wordProcesses[lastIndex], 0);
                    WaitForSingleObject(wordProcesses[lastIndex], 5000);
                    CloseHandle(wordProcesses[lastIndex]);
                    wordProcesses[lastIndex] = NULL;
                }

                i1--; 
               
            }
        }
        else if (choose == 6) {
            
            if (i2 == 0) {
                std::cout << "Нет запущенных Excel процессов\n";
            }
            else {
                int lastIndex = i2 - 1;
               

                if (excelProcesses[lastIndex] != NULL) {
                    TerminateProcess(excelProcesses[lastIndex], 0);
                    WaitForSingleObject(excelProcesses[lastIndex], 5000);
                    CloseHandle(excelProcesses[lastIndex]);
                    excelProcesses[lastIndex] = NULL;
                }

                i2--;
               
            }
        }
        else if (choose == 7) {
           
            if (i3 == 0) {
                std::cout << "Нет запущенных Paint процессов\n";
            }
            else {
                int lastIndex = i3 - 1;
                

                if (paintProcesses[lastIndex] != NULL) {
                    TerminateProcess(paintProcesses[lastIndex], 0);
                    WaitForSingleObject(paintProcesses[lastIndex], 5000);
                    CloseHandle(paintProcesses[lastIndex]);
                    paintProcesses[lastIndex] = NULL;
                }

                i3--;
                
            }
        }
        else if (choose == 8) {
            
            if (i4 == 0) {
                std::cout << "Нет запущенных Notepad процессов\n";
            }
            else {
                int lastIndex = i4 - 1;
              

                if (notepadProcesses[lastIndex] != NULL) {
                    TerminateProcess(notepadProcesses[lastIndex], 0);
                    WaitForSingleObject(notepadProcesses[lastIndex], 5000);
                    CloseHandle(notepadProcesses[lastIndex]);
                    notepadProcesses[lastIndex] = NULL;
                }

                i4--;
               
            }
        }
        else if (choose == 9) {
           
            int countChoice = -1;
            while (countChoice != 0) {
                std::cout << "1. Запустить счетчик\n";
                std::cout << "2. Остановить счетчик\n";
                std::cout << "3. Приостановить счетчик\n";
                std::cout << "4. Возобновить счетчик\n";
                std::cout << "0. Вернуться в главное меню\n";
                std::cout << "Выберите действие: ";

                std::cin >> countChoice;

                if (countChoice == 1) {
                    if (!counterRunning) {
                        counterRunning = true;
                        counterValue = 0;
                        hCounterThread = CreateThread(NULL, 0, CounterThread, NULL, 0, &counterThreadId);
                        std::cout << "Счетчик запущен\n";
                    }
                    else {
                        std::cout << "Счетчик уже запущен\n";
                    }
                }
                else if (countChoice == 2) {
                    if (counterRunning) {
                        counterRunning = false;
                        WaitForSingleObject(hCounterThread, 5000);
                        CloseHandle(hCounterThread);
                        hCounterThread = NULL;
                        std::cout << "Счетчик остановлен\n";
                    }
                    else {
                        std::cout << "Счетчик не запущен\n";
                    }
                }
                else if (countChoice == 3) {
                    if (counterRunning && hCounterThread != NULL) {
                        SuspendThread(hCounterThread);
                        std::cout << "Счетчик приостановлен\n";
                    }
                    else {
                        std::cout << "Счетчик не запущен или уже приостановлен\n";
                    }
                }
                else if (countChoice == 4) {
                    if (counterRunning && hCounterThread != NULL) {
                        ResumeThread(hCounterThread);
                        std::cout << "Счетчик возобновлен\n";
                    }
                    else {
                        std::cout << "Счетчик не запущен или не приостановлен\n";
                    }
                }
                else if (countChoice == 0) {
                    std::cout << "Возврат в главное меню\n";
                }
                else {
                    std::cout << "Неверный выбор\n";
                }
            }
        }
    }

}