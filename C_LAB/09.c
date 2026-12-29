#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 101
typedef struct Part {
    char id[32], name[64], model[32], desc[128];
    struct Part *nextId, *nextModel;
} Part;
Part *idTable[SIZE], *modelTable[SIZE];
unsigned hash(const char *s) {
    unsigned h = 5381;
    while (*s) h = ((h << 5) + h) + (unsigned char)*s++;
    return h % SIZE;
}
void readLine(char *s, size_t n) {
    if (fgets(s, (int)n, stdin)) s[strcspn(s, "\n")] = '\0';
}
Part *find(Part *table[], const char *key, int byModel) {
    for (Part *p = table[hash(key)]; p; p = byModel ? p->nextModel : p->nextId)
        if (strcmp(byModel ? p->model : p->id, key) == 0) return p;
    return NULL;
}
void add(void) {
    Part *p = calloc(1, sizeof *p);
    if (!p) { perror("calloc"); return; }
    printf("Part number: "); readLine(p->id, sizeof p->id);
    printf("Part name: "); readLine(p->name, sizeof p->name);
    printf("Model number: "); readLine(p->model, sizeof p->model);
    printf("Description: "); readLine(p->desc, sizeof p->desc);
    if (find(idTable, p->id, 0)) { puts("Part number already exists."); free(p); return; }
    p->nextId = idTable[hash(p->id)]; idTable[hash(p->id)] = p;
    p->nextModel = modelTable[hash(p->model)]; modelTable[hash(p->model)] = p;
    puts("Part added.");
}
void searchPart(void) {
    int type; char key[128];
    printf("Search by 1.Part number 2.Model number: ");
    if (scanf("%d", &type) != 1) return;
    while (getchar() != '\n') {}
    if (type != 1 && type != 2) { puts("Invalid option."); return; }
    printf("Enter key: "); readLine(key, sizeof key);
    Part *p = find(type == 1 ? idTable : modelTable, key, type == 2);
    if (!p) { puts("Part not found."); return; }
    do {
        printf("Part number: %s\nName: %s\nModel number: %s\nDescription: %s\n\n",
               p->id, p->name, p->model, p->desc);
        if (type == 1) break;
        p = p->nextModel;
        while (p && strcmp(p->model, key) != 0) p = p->nextModel;
    } while (p);
}
void removePart(void) {
    int type; char key[128];
    printf("Remove by 1.Part number 2.Model number: ");
    if (scanf("%d", &type) != 1) return;
    while (getchar() != '\n') {}
    if (type != 1 && type != 2) { puts("Invalid option."); return; }
    printf("Enter key: "); readLine(key, sizeof key);
    Part *p = find(type == 1 ? idTable : modelTable, key, type == 2);
    if (!p) { puts("Part not found."); return; }
    int removed = 0;
    while (p) {
        Part *next = type == 2 ? p->nextModel : NULL;
        if (type == 1 || strcmp(p->model, key) == 0) {
            Part **a = &idTable[hash(p->id)];
            while (*a && *a != p) a = &(*a)->nextId;
            if (*a) *a = p->nextId;
            Part **b = &modelTable[hash(p->model)];
            while (*b && *b != p) b = &(*b)->nextModel;
            if (*b) *b = p->nextModel;
            free(p); ++removed;
        }
        if (type == 1) break;
        p = next;
        while (p && strcmp(p->model, key) != 0) p = p->nextModel;
    }
    printf("%d part record(s) removed.\n", removed);
}
void cleanup(void) {
    for (int i = 0; i < SIZE; ++i) {
        Part *p = idTable[i];
        while (p) { Part *next = p->nextId; free(p); p = next; }
        idTable[i] = NULL; modelTable[i] = NULL;
    }
}
int main(void) {
    int ch;
    do {
        puts("\n1.Add part 2.Search part 3.Remove part 4.Exit");
        printf("Choice: ");
        if (scanf("%d", &ch) != 1) break;
        while (getchar() != '\n') {}
        switch (ch) {
            case 1: add(); break;
            case 2: searchPart(); break;
            case 3: removePart(); break;
            case 4: break;
            default: puts("Invalid choice.");
        }
    } while (ch != 4);
    cleanup(); return 0;
}

