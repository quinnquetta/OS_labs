#include "myshell.h"

void setup_environment(char *argv0) {
    char shell_path[PATH_MAX];
    if (realpath(argv0, shell_path) != NULL) {
        setenv("shell", shell_path, 1);
    }
    signal(SIGCHLD, SIG_IGN);
}

void parse_and_execute(char *input) {
    char *args[MAX_ARGS];
    char *token;
    int i = 0;

    token = strtok(input, " \t\n");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;

    if (args[0] == NULL) return;

    char *infile = NULL, *outfile = NULL;
    int append = 0, bg = 0;

    for (int j = 0; j < i; j++) {
        if (strcmp(args[j], "<") == 0) {
            infile = args[j + 1];
            args[j] = NULL;
        } else if (strcmp(args[j], ">") == 0) {
            outfile = args[j + 1];
            append = 0;
            args[j] = NULL;
        } else if (strcmp(args[j], ">>") == 0) {
            outfile = args[j + 1];
            append = 1;
            args[j] = NULL;
        } else if (strcmp(args[j], "&") == 0) {
            bg = 1;
            args[j] = NULL;
        }
    }

    int saved_stdin = dup(STDIN_FILENO);
    int saved_stdout = dup(STDOUT_FILENO);

    if (infile != NULL) {
        int fd_in = open(infile, O_RDONLY);
        if (fd_in < 0) { perror("Ошибка открытия входного файла"); return; }
        dup2(fd_in, STDIN_FILENO);
        close(fd_in);
    }

    if (outfile != NULL) {
        int flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
        int fd_out = open(outfile, flags, 0644);
        if (fd_out < 0) { perror("Ошибка открытия выходного файла"); return; }
        dup2(fd_out, STDOUT_FILENO);
        close(fd_out);
    }

    if (!execute_internal(args)) {
        pid_t pid = fork();
        
        if (pid < 0) {
            perror("Ошибка fork");
        } else if (pid == 0) {
            char *shell_path = getenv("shell");
            if (shell_path) {
                setenv("parent", shell_path, 1);
            }
            
            if (execvp(args[0], args) < 0) {
                perror("myshell: ошибка выполнения команды");
            }
            exit(EXIT_FAILURE);
        } else {
            if (!bg) {
                waitpid(pid, NULL, 0);
            }
        }
    }

    dup2(saved_stdin, STDIN_FILENO);
    dup2(saved_stdout, STDOUT_FILENO);
    close(saved_stdin);
    close(saved_stdout);
}

int main(int argc, char *argv[]) {
    char buffer[MAX_BUFFER];
    FILE *input_stream = stdin;
    int interactive = 1;

    setup_environment(argv[0]);

    if (argc > 1) {
        input_stream = fopen(argv[1], "r");
        if (input_stream == NULL) {
            perror("Ошибка открытия пакетного файла");
            exit(EXIT_FAILURE);
        }
        interactive = 0;
    }

    while (1) {
        if (interactive) {
            char cwd[PATH_MAX];
            if (getcwd(cwd, sizeof(cwd)) != NULL) {
                printf("%s> ", cwd);
            } else {
                printf("myshell> ");
            }
            fflush(stdout);
        }
        if (fgets(buffer, MAX_BUFFER, input_stream) == NULL) {
            break;
        }
        parse_and_execute(buffer);
    }

    if (!interactive) {
        fclose(input_stream);
    }

    return 0;
}
