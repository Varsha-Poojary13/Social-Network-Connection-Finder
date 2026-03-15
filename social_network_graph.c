#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 20

int graph[MAX][MAX];
char names[MAX][50];
int visited[MAX];
int n = 0;

// Add new person
void addPerson() {
    printf("Enter Person Name: ");
    scanf("%s", names[n]);
    n++;
    printf("Person added successfully!\n");
}

// Find index of person
int findPerson(char name[]) {
    for(int i = 0; i < n; i++) {
        if(strcmp(names[i], name) == 0)
            return i;
    }
    return -1;
}

// Add friendship
void addFriendship() {
    char p1[50], p2[50];

    printf("Enter first person name: ");
    scanf("%s", p1);

    printf("Enter second person name: ");
    scanf("%s", p2);

    int i = findPerson(p1);
    int j = findPerson(p2);

    if(i == -1 || j == -1) {
        printf("Person not found!\n");
        return;
    }

    graph[i][j] = 1;
    graph[j][i] = 1;

    printf("Friendship added!\n");
}

// Display connections
void displayConnections() {
    char name[50];
    printf("Enter person name: ");
    scanf("%s", name);

    int index = findPerson(name);

    if(index == -1) {
        printf("Person not found!\n");
        return;
    }

    printf("Friends of %s:\n", name);

    for(int i = 0; i < n; i++) {
        if(graph[index][i] == 1)
            printf("%s\n", names[i]);
    }
}

// BFS
void BFS(int start) {
    int queue[MAX], front = 0, rear = 0;

    for(int i = 0; i < n; i++)
        visited[i] = 0;

    queue[rear++] = start;
    visited[start] = 1;

    printf("BFS Traversal:\n");

    while(front < rear) {
        int v = queue[front++];
        printf("%s ", names[v]);

        for(int i = 0; i < n; i++) {
            if(graph[v][i] == 1 && !visited[i]) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }
    printf("\n");
}

// DFS
void DFS(int v) {
    visited[v] = 1;
    printf("%s ", names[v]);

    for(int i = 0; i < n; i++) {
        if(graph[v][i] == 1 && !visited[i])
            DFS(i);
    }
}

void startDFS() {
    char name[50];

    for(int i = 0; i < n; i++)
        visited[i] = 0;

    printf("Enter starting person: ");
    scanf("%s", name);

    int index = findPerson(name);

    if(index == -1) {
        printf("Person not found!\n");
        return;
    }

    printf("DFS Traversal:\n");
    DFS(index);
    printf("\n");
}

int main() {
    int choice;
    char name[50];

    while(1) {
        printf("\n--- Social Network Connection Finder ---\n");
        printf("1. Add Person\n");
        printf("2. Add Friendship\n");
        printf("3. BFS Connections\n");
        printf("4. DFS Connections\n");
        printf("5. Display Friends\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                addPerson();
                break;

            case 2:
                addFriendship();
                break;

            case 3:
                printf("Enter starting person: ");
                scanf("%s", name);

                int index;
                index = findPerson(name);

                if(index == -1)
                    printf("Person not found!\n");
                else
                    BFS(index);

                break;

            case 4:
                startDFS();
                break;

            case 5:
                displayConnections();
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
