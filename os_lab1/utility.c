#include "myshell.h"

void cmd_cd(char **args) {
    if (args[1] == NULL) {
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s\n", cwd);
        }
    } else {
        if (chdir(args[1]) != 0) {
            perror("myshell: cd");
        } else {
            char cwd[PATH_MAX];
            if (getcwd(cwd, sizeof(cwd)) != NULL) {
                setenv("PWD", cwd, 1);
            }
        }
    }
}

void cmd_clr() {
    printf("\033[H\033[J");
}

void cmd_dir(char **args) {
    DIR *dir;
    struct dirent *ent;
    char *path = args[1] != NULL ? args[1] : ".";

    if ((dir = opendir(path)) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            printf("%s\n", ent->d_name);
        }
        closedir(dir);
    } else {
        perror("myshell: dir");
    }
}

void cmd_environ() {
    char **env = environ;
    while (*env) {
        printf("%s\n", *env);
        env++;
    }
}

void cmd_echo(char **args) {
    int i = 1;
    while (args[i] != NULL) {
        printf("%s ", args[i]);
        i++;
    }
    printf("\n");
}

void cmd_help() {
    char *shell_path = getenv("shell");
    char readme_path[PATH_MAX];
    
    if (shell_path != NULL) {
        strncpy(readme_path, shell_path, PATH_MAX - 1);
		readme_path[PATH_MAX - 1] = '\0';
        char *last_slash = strrchr(readme_path, '/');
        if (last_slash != NULL) {
            *last_slash = '\0';
            strncat(readme_path, "/readme", PATH_MAX - strlen(readme_path) - 1);
        } else {
            strcpy(readme_path, "readme");
        }
    } else {
        strcpy(readme_path, "readme");
    }

    FILE *file = fopen(readme_path, "r");
    if (file == NULL) {
        perror("myshell: Не удалось открыть файл readme");
        return;
    }

    char line[MAX_BUFFER];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

void cmd_pause() {
    printf("Нажмите <Enter> для продолжения...\n");
    while (getchar() != '\n');
}

int execute_internal(char **args) {
    if (args[0] == NULL) return 1;

    if (strcmp(args[0], "cd") == 0) {
        cmd_cd(args);
        return 1;
    } else if (strcmp(args[0], "clr") == 0) {
        cmd_clr();
        return 1;
    } else if (strcmp(args[0], "dir") == 0) {
        cmd_dir(args);
        return 1;
    } else if (strcmp(args[0], "environ") == 0) {
        cmd_environ();
        return 1;
    } else if (strcmp(args[0], "echo") == 0) {
        cmd_echo(args);
        return 1;
    } else if (strcmp(args[0], "help") == 0) {
        cmd_help();
        return 1;
    } else if (strcmp(args[0], "pause") == 0) {
        cmd_pause();
        return 1;
    } else if (strcmp(args[0], "quit") == 0) {
        exit(0);
    }

    return 0;
}
