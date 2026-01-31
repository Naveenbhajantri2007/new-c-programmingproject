#include <stdio.h>
#include <stdlib.h>

struct Task {
    int id;
    char description[100];
};

void addTask() {
    struct Task t;
    FILE *fp = fopen("tasks.dat", "ab");

    if (fp == NULL) {
        printf("File cannot be opened.\n");
        return;
    }

    printf("Enter Task ID: ");
    scanf("%d", &t.id);
    getchar();

    printf("Enter Task Description: ");
    fgets(t.description, 100, stdin);

    fwrite(&t, sizeof(t), 1, fp);
    fclose(fp);

    printf("Task added successfully.\n");
}

void viewTasks() {
    struct Task t;
    FILE *fp = fopen("tasks.dat", "rb");

    if (fp == NULL) {
        printf("No tasks found.\n");
        return;
    }

    printf("\n--- Task List ---\n");
    while (fread(&t, sizeof(t), 1, fp)) {
        printf("ID: %d | Task: %s", t.id, t.description);
    }

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n1. Add Task\n2. View Tasks\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: exit(0);
            default: printf("Invalid choice.\n");
        }
    } while (choice != 3);

    return 0;
}

