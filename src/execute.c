/*******************************************************************************
 * execute.c
 *
 * Description:
 *   Provides execute_command() which forks a child process to run the
 *   requested program via execvp and waits for its completion.
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int execute_command(char **args) {
    pid_t pid, wpid;
    int status;

    if (args[0] == NULL) {
        // empty command
        return 1;
    }

    // create a new process (get id)
    pid = fork();

    if (pid == 0) {
        // child process
        if (execvp(args[0], args) == -1) {
            perror("myshell");
        }
        // execvp(args[0], args) replaces the child with the command
        // (args[0] is the program name, args is the argument list).
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // fork error
        perror("myshell");
    } else {
        // parent process waits
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
        // The loop continues until the child either exits normally
        // (WIFEXITED) or is killed by a signal (WIFSIGNALED).

    }

    /*
    Example usage:
        myshell> ls -l
        Parsed arguments:
        args[0]: 'ls'
        args[1]: '-l'
        total 52
        -rw-rw-r-- 1 skz skz 12621 Mei 23 12:35 CMakeCache.txt
        drwxrwxr-x 5 skz skz  4096 Mei 25 22:53 CMakeFiles
        -rw-rw-r-- 1 skz skz  1670 Mei 23 12:35 cmake_install.cmake
        -rw-rw-r-- 1 skz skz  6758 Mei 25 22:53 Makefile
        -rwxrwxr-x 1 skz skz 16872 Mei 25 22:53 myshell
        myshell>
    */

    return 1;
}