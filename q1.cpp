#include <iostream>
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;
int main() {
    int choice;
    cout << "enter 1 for ls -l, 2 for date::::// ";
    if (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cerr << "invalid choice" << endl;
        return 1;
    }
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        if (choice == 1)
            execlp("ls", "ls", "-l", (char*)NULL);
        else
            execlp("date", "date", (char*)NULL);
        perror("exec");
        _exit(127);
    }
    int status;
    if (wait(&status) == -1) {
        perror("wait");
        return 1;
    }
    if (WIFEXITED(status))
        cout << "Child exit status: " << WEXITSTATUS(status) << endl;
    else
        cout << "Child did not exit normally" << endl;
    return 0;
}
