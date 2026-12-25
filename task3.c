#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Folder {
    char name[256];
    struct Folder *parent;
    struct Folder *children[100];
    int count;
} Folder;

Folder *new_folder(char *name, Folder *parent) {
    Folder *f = malloc(sizeof(Folder));
    if (f == NULL) {
        return NULL;
    }
    strcpy(f->name, name);
    f->parent = parent;
    f->count = 0;
    return f;
}

void free_folder(Folder *f) {
    if (f == NULL) {
        return;
    }
    for (int i = 0; i < f->count; i++) {
        free_folder(f->children[i]);
    }
    free(f);
}

int valid_name(char *s) {
    int len = strlen(s);
    if (len == 0) {
        return 0;
    }
    if (strcmp(s, ".") == 0 || strcmp(s, "..") == 0) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        if (s[i] == '/' || s[i] == ' ') {
            return 0;
        }
    }
    return 1;
}

int find_child(Folder *dir, char *name) {
    for (int i = 0; i < dir->count; i++) {
        Folder *child = dir->children[i];
        if (strcmp(child->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void print_path(Folder *dir) {
    if (dir->parent == NULL) {
        printf("/");
        return;
    }
    Folder *p = dir->parent;
    if (p->parent != NULL) {
        print_path(p);
    }
    printf("/%s", dir->name);
}

void fs_ls(Folder *dir) {
    for (int i = 0; i < dir->count; i++) {
        Folder *child = dir->children[i];
        printf("%s\n", child->name);
    }
}

void fs_mkdir(Folder *dir, char *name) {
    if (valid_name(name) == 0) {
        printf("Invalid name\n");
        return;
    }
    if (find_child(dir, name) != -1) {
        printf("Folder already exists\n");
        return;
    }
    if (dir->count >= 100) {
        printf("Folder is full\n");
        return;
    }
    Folder *f = new_folder(name, dir);
    if (f == NULL) {
        printf("Memory error\n");
        return;
    }
    dir->children[dir->count] = f;
    dir->count++;
}

Folder *fs_cd(Folder *cwd, Folder *root, char *name) {
    if (strcmp(name, "/") == 0) {
        return root;
    }
    if (strcmp(name, "..") == 0) {
        if (cwd->parent != NULL) {
            return cwd->parent;
        }
        return cwd;
    }
    int i = find_child(cwd, name);
    if (i == -1) {
        printf("Folder not found\n");
        return cwd;
    }
    return cwd->children[i];
}

void fs_rmdir(Folder *dir, char *name) {
    int i = find_child(dir, name);
    if (i == -1) {
        printf("Folder not found\n");
        return;
    }
    free_folder(dir->children[i]);
    for (int j = i; j < dir->count - 1; j++) {
        dir->children[j] = dir->children[j + 1];
    }
    dir->count--;
}

void fs_rename(Folder *dir, char *old_name, char *new_name) {
    int i = find_child(dir, old_name);
    if (i == -1) {
        printf("Folder not found\n");
        return;
    }
    if (valid_name(new_name) == 0) {
        printf("Invalid name\n");
        return;
    }
    if (find_child(dir, new_name) != -1) {
        printf("Folder already exists\n");
        return;
    }
    Folder *child = dir->children[i];
    strcpy(child->name, new_name);
}

Folder *run_command(char *line, Folder *root, Folder *cwd) {
    char cmd[256];
    char arg1[256];
    char arg2[256];
    char extra[256];
    int n = sscanf(line, "%s %s %s %s", cmd, arg1, arg2, extra);

    if (n <= 0) {
        return cwd;
    }

    if (strcmp(cmd, "exit") == 0 && n == 1) {
        return NULL;
    } else if (strcmp(cmd, "pwd") == 0 && n == 1) {
        print_path(cwd);
        printf("\n");
    } else if (strcmp(cmd, "ls") == 0 && n == 1) {
        fs_ls(cwd);
    } else if (strcmp(cmd, "mkdir") == 0 && n == 2) {
        fs_mkdir(cwd, arg1);
    } else if (strcmp(cmd, "cd") == 0 && n == 2) {
        return fs_cd(cwd, root, arg1);
    } else if (strcmp(cmd, "rmdir") == 0 && n == 2) {
        fs_rmdir(cwd, arg1);
    } else if (strcmp(cmd, "rename") == 0 && n == 3) {
        fs_rename(cwd, arg1, arg2);
    } else {
        printf("Invalid command\n");
    }

    return cwd;
}

int main() {
    Folder *root = new_folder("", NULL);
    if (root == NULL) {
        return 1;
    }
    Folder *cwd = root;
    char line[256];

    while (cwd != NULL) {
        print_path(cwd);
        printf("> ");
        if (fgets(line, 256, stdin) == NULL) {
            break;
        }
        cwd = run_command(line, root, cwd);
    }

    free_folder(root);
    return 0;
}
