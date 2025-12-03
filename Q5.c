#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define INITIAL_CAP 2
char *readLine(FILE *stream) {
    size_t capacity = 128, length = 0;
    char *buffer = malloc(capacity);
    if (!buffer) {
        perror("Memory allocation failed");
        exit(1);
    }
    int ch;
    while ((ch = fgetc(stream)) != EOF && ch != '\n') {
        if (ch == '\r') continue;

        if (length + 1 >= capacity) {
            capacity *= 2;
            char *tmp = realloc(buffer, capacity);
            if (!tmp) {
                free(buffer);
                perror("Memory allocation failed");
                exit(1);
            }
            buffer = tmp;
        }
        buffer[length++] = (char)ch;
    }
    if (ch == EOF && length == 0) {
        free(buffer);
        return NULL;
    }
    buffer[length] = '\0';
    char *line = malloc(length + 1);
    if (!line) {
        free(buffer);
        perror("Memory allocation failed");
        exit(1);
    }
    strcpy(line, buffer);
    free(buffer);
    return line;
}
char **insertLine(char **lines, int *numLines, int *capacity, int index, const char *text) {
    int i;
	if (index < 0 || index > *numLines) {
        printf("Invalid index\n");
        return lines;
    }
    if (*numLines >= *capacity) {
        int newCap = (*capacity == 0) ? INITIAL_CAP : (*capacity * 2);
        char **tmp = realloc(lines, newCap * sizeof(char *));
        if (!tmp) {
            perror("Memory allocation failed");
            exit(1);
        }
        lines = tmp;
        *capacity = newCap;
    }
    for (i = *numLines; i > index; i--) {
        lines[i] = lines[i - 1];
    }
    size_t len = strlen(text);
    lines[index] = malloc(len + 1);
    if (!lines[index]) {
        perror("Memory allocation failed");
        exit(1);
    }
    strcpy(lines[index], text);
    (*numLines)++;
    return lines;
}
char **deleteLine(char **lines, int *numLines, int index) {
    int i;
	if (index < 0 || index >= *numLines) {
        printf("Invalid index\n");
        return lines;
    }
    free(lines[index]);
    for (i = index; i < *numLines - 1; i++) {
        lines[i] = lines[i + 1];
    }
    (*numLines)--;
    return lines;
}
void printAllLines(char **lines, int numLines) {
    int i;
	if (numLines == 0) {
        printf("(no lines)\n");
        return;
    }
    for ( i = 0; i < numLines; i++) {
        printf("%d: %s\n", i, lines[i]);
    }
}
void freeAll(char **lines, int numLines) {
    int i;
	for ( i = 0; i < numLines; i++) {
        free(lines[i]);
    }
    free(lines);
}

char **shrinkToFit(char **lines, int numLines, int *capacity) {
    if (numLines == 0) {
        free(lines);
        *capacity = 0;
        return NULL;
    }
    char **tmp = realloc(lines, numLines * sizeof(char *));
    if (!tmp) {
        perror("Memory allocation failed");
        exit(1);
    }
    *capacity = numLines;
    return tmp;
}
void saveToFile(char **lines, int numLines, const char *filename) {
    int i;
	FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Cannot open file for writing");
        return;
    }
    for ( i = 0; i < numLines; i++) {
        fprintf(fp, "%s\n", lines[i]);
    }
    fclose(fp);
    printf("Saved %d lines to '%s'\n", numLines, filename);
}
char **loadFromFile(char **lines, int *numLines, int *capacity, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Cannot open file for reading");
        return lines;
    }
    freeAll(lines, *numLines);
    *numLines = 0;
    *capacity = INITIAL_CAP;
    lines = malloc(*capacity * sizeof(char *));
    if (!lines) {
        perror("Memory allocation failed");
        exit(1);
    }
    char *line;
    while ((line = readLine(fp)) != NULL) {
        lines = insertLine(lines, numLines, capacity, *numLines, line);
        free(line);
    }
    fclose(fp);
    printf("Loaded %d lines from '%s'\n", *numLines, filename);
    return lines;
}
int main(void) {
    int numLines = 0, capacity = INITIAL_CAP, choice, index;
    char **lines = malloc(capacity * sizeof(char *));
    if (!lines) {
        perror("Memory allocation failed");
        exit(1);
    }
    while (1) {
        printf("\nMenu:\n1.Insert 2.Delete 3.Print 4.Save 5.Load 6.Shrink 7.Exit\nChoice: ");
        char *choiceStr = readLine(stdin);
        if (!choiceStr) {
            freeAll(lines, numLines);
            break;
        }

        choice = atoi(choiceStr);
        free(choiceStr);

        if (choice == 1) {
            printf("Index: ");
            scanf("%d", &index);
            getchar();

            printf("Text: ");
            char *text = readLine(stdin);
            if (!text) { text = malloc(1); text[0] = '\0'; }

            lines = insertLine(lines, &numLines, &capacity, index, text);
            free(text);
        }
        else if (choice == 2) {
            if (numLines == 0) {
                printf("No lines to delete\n");
                continue;
            }
            printf("Index: ");
            scanf("%d", &index);
            getchar();
            lines = deleteLine(lines, &numLines, index);
        }
        else if (choice == 3) {
            printAllLines(lines, numLines);
        }
        else if (choice == 4) {
            printf("Filename: ");
            char fname[256];
            scanf("%s", fname);
            getchar();
            saveToFile(lines, numLines, fname);
        }
        else if (choice == 5) {
            printf("Filename: ");
            char fname[256];
            scanf("%s", fname);
            getchar();
            lines = loadFromFile(lines, &numLines, &capacity, fname);
        }
        else if (choice == 6) {
            lines = shrinkToFit(lines, numLines, &capacity);
        }
        else if (choice == 7) {
            freeAll(lines, numLines);
            break;
        }
        else {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
