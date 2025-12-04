#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errors.h>
char* readLine() {
    char temp[2000];
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = '\0';
    char *line = malloc(strlen(temp) + 1);
    if (!line) {
        error(1, 0, "Memory allocation failed");
    }
    strcpy(line, temp);
    return line;
}

void initEditor(char ***lines, int *capacity) {
    *capacity = 5;
    *lines = malloc((*capacity) * sizeof(char*));
    if (!(*lines)) {
        error(1, 0, "Initial allocation failed");
    }
}

void insertLine(char ***lines, int *numLines, int *capacity, int index, char *text) {
    if (*numLines == *capacity) {
        *capacity *= 2;
        *lines = realloc(*lines, (*capacity) * sizeof(char*));
        if (!(*lines)) {
            error(1, 0, "Reallocation failed");
        }
    }

    for (int i = *numLines; i > index; i--)
        (*lines)[i] = (*lines)[i - 1];

    (*lines)[index] = text;
    (*numLines)++;
}

void deleteLine(char **lines, int *numLines, int index) {
    free(lines[index]);
    for (int i = index; i < *numLines - 1; i++)
        lines[i] = lines[i + 1];
    (*numLines)--;
}

void printAll(char **lines, int numLines) {
    if (numLines == 0) {
        printf("Buffer is empty.\n");
        return;
    }
    for (int i = 0; i < numLines; i++)
        printf("%d: %s\n", i + 1, lines[i]);
}

void saveToFile(char **lines, int numLines) {
    char fname[100];
    printf("Enter filename to save: ");
    scanf("%s", fname);
    getchar();

    FILE *fp = fopen(fname, "w");
    if (!fp) {
        printf("Error: Cannot open file.\n");
        return;
    }

    for (int i = 0; i < numLines; i++)
        fprintf(fp, "%s\n", lines[i]);

    fclose(fp);
    printf("File saved successfully.\n");
}

void loadFromFile(char ***lines, int *numLines, int *capacity) {
    char fname[100];
    printf("Enter filename to load: ");
    scanf("%s", fname);
    getchar();

    FILE *fp = fopen(fname, "r");
    if (!fp) {
        printf("Error: Cannot open file.\n");
        return;
    }

    for (int i = 0; i < *numLines; i++)
        free((*lines)[i]);
    free(*lines);

    *numLines = 0;
    *capacity = 5;
    *lines = malloc((*capacity) * sizeof(char*));

    char temp[2000];
    while (fgets(temp, sizeof(temp), fp)) {
        temp[strcspn(temp, "\n")] = '\0';
        if (*numLines == *capacity) {
            *capacity *= 2;
            *lines = realloc(*lines, (*capacity) * sizeof(char*));
        }
        (*lines)[*numLines] = malloc(strlen(temp) + 1);
        strcpy((*lines)[*numLines], temp);
        (*numLines)++;
    }

    fclose(fp);
    printf("File loaded successfully.\n");
}

void shrinkToFit(char ***lines, int numLines) {
    *lines = realloc(*lines, numLines * sizeof(char*));
    printf("Memory shrunk to %d pointers.\n", numLines);
}

void freeAll(char **lines, int numLines) {
    for (int i = 0; i < numLines; i++)
        free(lines[i]);
    free(lines);
}

int main() {
    char **lines = NULL;
    int numLines = 0, capacity = 0, choice, index;

    initEditor(&lines, &capacity);

    while (1) {
        printf("\nMini Text Editor Menu\n");
        printf("1. Insert line at index\n");
        printf("2. Append a new line\n");
        printf("3. Delete a line\n");
        printf("4. Print all lines\n");
        printf("5. Save to file\n");
        printf("6. Load from file\n");
        printf("7. Shrink memory usage\n");
        printf("8. Exit editor\n");
        printf("Enter choice: ");

        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            printf("Enter index (0 to %d): ", numLines);
            scanf("%d", &index);
            getchar();

            if (index < 0 || index > numLines) {
                printf("Invalid index.\n");
                continue;
            }

            printf("Type the line: ");
            char *newLine = readLine();
            insertLine(&lines, &numLines, &capacity, index, newLine);
            printf("Line inserted.\n");
        }

        else if (choice == 2) {
            printf("Type the line: ");
            char *txt = readLine();
            insertLine(&lines, &numLines, &capacity, numLines, txt);
            printf("Line appended.\n");
        }

        else if (choice == 3) {
            if (numLines == 0) {
                printf("Nothing to delete.\n");
                continue;
            }
            printf("Delete index (0 to %d): ", numLines - 1);
            scanf("%d", &index);
            getchar();

            if (index < 0 || index >= numLines) {
                printf("Invalid index.\n");
                continue;
            }

            deleteLine(lines, &numLines, index);
            printf("Line deleted.\n");
        }

        else if (choice == 4) {
            printAll(lines, numLines);
        }

        else if (choice == 5) {
            saveToFile(lines, numLines);
        }

        else if (choice == 6) {
            loadFromFile(&lines, &numLines, &capacity);
        }

        else if (choice == 7) {
            shrinkToFit(&lines, numLines);
        }

        else if (choice == 8) {
            freeAll(lines, numLines);
            printf("Exiting editor...\n");
            break;
        }
    }

    return 0;
}
