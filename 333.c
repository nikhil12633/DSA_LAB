/*A transportation department wants to analyse connectivity between cities. Each city has a City Name and
cities are interconnected (not necessarily all) with roads. Develop a menu-driven C program with the
following operations:
a. Create a graph representing N cities with interconnecting roads.
b. Display the graph representation.
c. Print all cities reachable by road from a given city..
d. Check whether any two given cities are connected via road. */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 50
#define NAME_LEN 50

// Node representing a neighboring city in the adjacency list
typedef struct AdjNode {
    int cityIndex;
    struct AdjNode *next;
} AdjNode;

// Graph structure storing city names and adjacency lists
typedef struct Graph {
    int numCities;
    char cities[MAX_CITIES][NAME_LEN];
    AdjNode *adjList[MAX_CITIES];
} Graph;

// Helper: Find index of a city by its name (case-sensitive)
int getCityIndex(Graph *g, const char *name) {
    for (int i = 0; i < g->numCities; i++) {
        if (strcmp(g->cities[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

// Helper: Add an undirected road between two city indices
void addRoad(Graph *g, int src, int dest) {
    // Check if road already exists to avoid duplicates
    AdjNode *check = g->adjList[src];
    while (check != NULL) {
        if (check->cityIndex == dest) return;
        check = check->next;
    }

    // Add edge src -> dest
    AdjNode *newNode1 = (AdjNode *)malloc(sizeof(AdjNode));
    newNode1->cityIndex = dest;
    newNode1->next = g->adjList[src];
    g->adjList[src] = newNode1;

    // Add edge dest -> src (two-way road)
    AdjNode *newNode2 = (AdjNode *)malloc(sizeof(AdjNode));
    newNode2->cityIndex = src;
    newNode2->next = g->adjList[dest];
    g->adjList[dest] = newNode2;
}

// Helper: Free existing graph memory before recreating or exiting
void freeGraph(Graph *g) {
    for (int i = 0; i < g->numCities; i++) {
        AdjNode *curr = g->adjList[i];
        while (curr != NULL) {
            AdjNode *temp = curr;
            curr = curr->next;
            free(temp);
        }
        g->adjList[i] = NULL;
    }
    g->numCities = 0;
}

// (a) Create a graph representing N cities with interconnecting roads
void createGraph(Graph *g) {
    freeGraph(g);

    int n, roads;
    printf("Enter number of cities (1 to %d): ", MAX_CITIES);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_CITIES) {
        printf("Invalid number of cities.\n");
        while (getchar() != '\n');
        return;
    }
    getchar(); // Consume newline

    g->numCities = n;
    for (int i = 0; i < n; i++) {
        g->adjList[i] = NULL;
        printf("Enter name of City %d: ", i + 1);
        fgets(g->cities[i], NAME_LEN, stdin);
        g->cities[i][strcspn(g->cities[i], "\n")] = '\0';
    }

    printf("Enter number of interconnecting roads: ");
    if (scanf("%d", &roads) != 1 || roads < 0) {
        printf("Invalid number of roads.\n");
        while (getchar() != '\n');
        return;
    }
    getchar(); // Consume newline

    char cityA[NAME_LEN], cityB[NAME_LEN];
    for (int i = 0; i < roads; i++) {
        printf("\nRoad %d:\n", i + 1);
        printf("  From City: ");
        fgets(cityA, NAME_LEN, stdin);
        cityA[strcspn(cityA, "\n")] = '\0';

        printf("  To City  : ");
        fgets(cityB, NAME_LEN, stdin);
        cityB[strcspn(cityB, "\n")] = '\0';

        int idxA = getCityIndex(g, cityA);
        int idxB = getCityIndex(g, cityB);

        if (idxA == -1 || idxB == -1) {
            printf("  [ERROR] One or both city names not found. Try again.\n");
            i--; // Retry this road
        } else if (idxA == idxB) {
            printf("  [ERROR] Self-loop road ignored.\n");
            i--;
        } else {
            addRoad(g, idxA, idxB);
            printf("  [OK] Road added between %s and %s.\n", cityA, cityB);
        }
    }
}

// (b) Display the graph representation (Adjacency List)
void displayGraph(Graph *g) {
    if (g->numCities == 0) {
        printf("Graph is empty. Create a graph first.\n");
        return;
    }

    printf("\n--- City Road Network (Adjacency List) ---\n");
    for (int i = 0; i < g->numCities; i++) {
        printf("%-15s -> ", g->cities[i]);
        AdjNode *curr = g->adjList[i];
        if (curr == NULL) {
            printf("(No connecting roads)");
        }
        while (curr != NULL) {
            printf("%s", g->cities[curr->cityIndex]);
            if (curr->next != NULL) printf(" <-> ");
            curr = curr->next;
        }
        printf("\n");
    }
    printf("------------------------------------------\n");
}

// BFS Helper: Populates visited[] array starting from startIdx
void bfs(Graph *g, int startIdx, int visited[]) {
    int queue[MAX_CITIES];
    int front = 0, rear = 0;

    for (int i = 0; i < g->numCities; i++) visited[i] = 0;

    visited[startIdx] = 1;
    queue[rear++] = startIdx;

    while (front < rear) {
        int curr = queue[front++];
        AdjNode *neighbor = g->adjList[curr];
        while (neighbor != NULL) {
            int nextCity = neighbor->cityIndex;
            if (!visited[nextCity]) {
                visited[nextCity] = 1;
                queue[rear++] = nextCity;
            }
            neighbor = neighbor->next;
        }
    }
}

// (c) Print all cities reachable by road from a given city
void printReachableCities(Graph *g) {
    if (g->numCities == 0) {
        printf("Graph is empty. Create a graph first.\n");
        return;
    }

    char startCity[NAME_LEN];
    printf("Enter starting City Name: ");
    fgets(startCity, NAME_LEN, stdin);
    startCity[strcspn(startCity, "\n")] = '\0';

    int startIdx = getCityIndex(g, startCity);
    if (startIdx == -1) {
        printf("[ERROR] City '%s' does not exist in the network.\n", startCity);
        return;
    }

    int visited[MAX_CITIES];
    bfs(g, startIdx, visited);

    printf("\nCities reachable from %s:\n", startCity);
    int count = 0;
    for (int i = 0; i < g->numCities; i++) {
        if (i != startIdx && visited[i]) {
            printf("  - %s\n", g->cities[i]);
            count++;
        }
    }

    if (count == 0) {
        printf("  (No other cities are reachable from %s)\n", startCity);
    }
}

// (d) Check whether any two given cities are connected via road
void checkConnectivity(Graph *g) {
    if (g->numCities == 0) {
        printf("Graph is empty. Create a graph first.\n");
        return;
    }

    char cityA[NAME_LEN], cityB[NAME_LEN];
    printf("Enter first City Name : ");
    fgets(cityA, NAME_LEN, stdin);
    cityA[strcspn(cityA, "\n")] = '\0';

    printf("Enter second City Name: ");
    fgets(cityB, NAME_LEN, stdin);
    cityB[strcspn(cityB, "\n")] = '\0';

    int idxA = getCityIndex(g, cityA);
    int idxB = getCityIndex(g, cityB);

    if (idxA == -1 || idxB == -1) {
        printf("[ERROR] One or both cities do not exist in the network.\n");
        return;
    }

    if (idxA == idxB) {
        printf("[YES] Both inputs refer to the same city (%s).\n", cityA);
        return;
    }

    int visited[MAX_CITIES];
    bfs(g, idxA, visited);

    if (visited[idxB]) {
        printf("[YES] %s and %s ARE connected via road.\n", cityA, cityB);
    } else {
        printf("[NO] %s and %s are NOT connected via road.\n", cityA, cityB);
    }
}

int main() {
    Graph g;
    g.numCities = 0;
    for (int i = 0; i < MAX_CITIES; i++) g.adjList[i] = NULL;

    int choice;
    while (1) {
        printf("\n=== Transportation Department: City Connectivity ===\n");
        printf("1. Create Graph (Cities & Interconnecting Roads)\n");
        printf("2. Display Graph Representation\n");
        printf("3. Print All Cities Reachable from a Given City\n");
        printf("4. Check If Two Cities Are Connected\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }
        getchar(); // Consume trailing newline

        switch (choice) {
            case 1: createGraph(&g); break;
            case 2: displayGraph(&g); break;
            case 3: printReachableCities(&g); break;
            case 4: checkConnectivity(&g); break;
            case 5:
                freeGraph(&g);
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice. Please select 1-5.\n");
        }
    }
    return 0;
}
