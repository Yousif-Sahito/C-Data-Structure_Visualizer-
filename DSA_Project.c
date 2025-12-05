/*
 * ===================================================================
 * C Data Structure "Game" Visualizer (Concise Version)
 *
 * This version refactors the display logic into helper functions
 * (e.g., drawStackState) to reduce code duplication and
 * make the main logic cleaner.
 * ===================================================================
 */

#include <stdio.h>
#include <stdlib.h> // For malloc(), free(), system()
#include <string.h> // For memset()
#include <stdbool.h> // For bool type in Graph

// --- [ Animation & System Helpers ] ---

// Animation speed is now 1200ms (1.2 seconds) for a slower, clearer view
#define ANIM_SPEED 2000

// ANSI Color Codes
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define RESET   "\x1b[0m"

// Cross-platform delay/clear headers
#ifdef _WIN32
    #include <windows.h>
    void visualDelay(int ms) { Sleep(ms); }
    void clearScreen() { system("cls"); }
#else
    #include <unistd.h>
    void visualDelay(int ms) { usleep(ms * 1000); }
    void clearScreen() { system("clear"); }
#endif

// Global message buffer
char msg_buffer[256];

/**
 * @brief Pauses execution and waits for the user to press Enter.
 */
void pressEnterToContinue() {
    printf("\n\n>> Press Enter to continue... <<");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}

// --- [ 1. Array Sorting ] ---

void printArrayVisual(int arr[], int size, int h1, int h2) {
    printf("\t[ ");
    for (int k = 0; k < size; k++) {
        if (k == h1 || k == h2) printf(RED "%d" RESET " ", arr[k]);
        else printf("%d ", arr[k]);
    }
    printf("]\n");
}

/**
 * @brief NEW: Helper to draw the array animation frame.
 */
void drawArrayState(int arr[], int size, int h1, int h2, int pass, const char* message) {
    clearScreen();
    printf("--- Bubble Sort Animation (Pass %d) ---\n", pass);
    if(message) printf("\n%s\n\n", message);
    printArrayVisual(arr, size, h1, h2);
}

void visualBubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            // 1. Comparison step
            snprintf(msg_buffer, sizeof(msg_buffer), "Comparing index %d (" YELLOW "%d" RESET ") and %d (" YELLOW "%d" RESET "):", j, arr[j], j + 1, arr[j + 1]);
            drawArrayState(arr, n, j, j + 1, i + 1, msg_buffer);
            visualDelay(ANIM_SPEED);

            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                // 2. SWAP result
                snprintf(msg_buffer, sizeof(msg_buffer), GREEN "SWAP!" RESET " %d was > %d. New state:", arr[j+1], arr[j]);
                drawArrayState(arr, n, j, j + 1, i + 1, msg_buffer);
                visualDelay(ANIM_SPEED);
            } else {
                // 3. NO swap
                snprintf(msg_buffer, sizeof(msg_buffer), "No swap. %d <= %d.", arr[j], arr[j + 1]);
                drawArrayState(arr, n, j, j + 1, i + 1, msg_buffer);
                visualDelay(ANIM_SPEED / 2); // Faster
            }
        }
        snprintf(msg_buffer, sizeof(msg_buffer), "--- End of Pass %d ---\nElement " GREEN "%d" RESET " is now in its final position.", i + 1, arr[n-i-1]);
        drawArrayState(arr, n, -1, n-i-1, i+1, msg_buffer);
        pressEnterToContinue(); 
    }
    printf("\n" GREEN "Sorting Complete!" RESET "\n");
    printArrayVisual(arr, n, -1, -1);
    pressEnterToContinue();
}

void arrayMenu() {
    clearScreen();
    printf("--- Array Sorting Visualizer ---\n");
    int n;
    printf("How many elements? (e.g., 5): ");
    scanf(" %d", &n);
    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) scanf(" %d", &arr[i]);
    visualBubbleSort(arr, n);
}

// --- [ 2. Stack ] ---

#define MAX_STACK 5
struct Stack { int items[MAX_STACK]; int top; };

void printStackVisual(struct Stack* s, int highlightIndex) {
    printf("\n--- STACK VISUAL ---\n  (Top ->) %d\n  +------+\n", s->top);
    for (int i = MAX_STACK - 1; i >= 0; i--) {
        if (i > s->top) printf("  |      | \n");
        else {
            printf("  | ");
            if (i == highlightIndex) printf(GREEN "%4d" RESET, s->items[i]);
            else if (i == s->top && highlightIndex == -2) printf(RED "%4d" RESET, s->items[i]);
            else printf("%4d", s->items[i]);
            printf(" |");
            if (i == s->top) printf(" <-- TOP\n");
            else printf("\n");
        }
    }
    printf("  +------+\n");
    if (s->top == -1) printf("  (Stack is Empty)\n");
}

/**
 * @brief NEW: Helper to draw the stack animation frame.
 */
void drawStackState(struct Stack* s, int highlight, const char* message) {
    clearScreen();
    printf("--- Stack Visualizer (Max Size: %d) ---\n", MAX_STACK);
    if (message) printf("\n%s\n", message);
    printStackVisual(s, highlight);
}

void stackMenu() {
    struct Stack s; s.top = -1;
    int choice = -1, value;
    while (choice != 0) {
        snprintf(msg_buffer, sizeof(msg_buffer), "1. PUSH\n2. POP\n0. Back to Main Menu\nEnter choice: ");
        drawStackState(&s, -1, msg_buffer);
        scanf(" %d", &choice);

        switch (choice) {
            case 1: // PUSH
                printf("Enter value to PUSH: ");
                scanf(" %d", &value);
                snprintf(msg_buffer, sizeof(msg_buffer), "Attempting to PUSH " YELLOW "%d" RESET "...", value);
                drawStackState(&s, -1, msg_buffer);
                visualDelay(ANIM_SPEED);
                if (s.top == MAX_STACK - 1) {
                    snprintf(msg_buffer, sizeof(msg_buffer), "Attempting to PUSH " YELLOW "%d" RESET "...\n\n" RED "!! STACK OVERFLOW !!" RESET, value);
                    drawStackState(&s, -1, msg_buffer);
                } else {
                    s.top++; s.items[s.top] = value;
                    snprintf(msg_buffer, sizeof(msg_buffer), "SUCCESS: Pushed " GREEN "%d" RESET " to the top.", value);
                    drawStackState(&s, s.top, msg_buffer);
                }
                visualDelay(ANIM_SPEED);
                break;
            case 2: // POP
                drawStackState(&s, -2, "Attempting to POP...");
                visualDelay(ANIM_SPEED);
                if (s.top == -1) {
                    drawStackState(&s, -1, "Attempting to POP...\n\n" RED "!! STACK UNDERFLOW !!" RESET);
                } else {
                    value = s.items[s.top]; s.top--;
                    snprintf(msg_buffer, sizeof(msg_buffer), "SUCCESS: Popped " RED "%d" RESET " from the top.", value);
                    drawStackState(&s, -1, msg_buffer);
                }
                visualDelay(ANIM_SPEED);
                break;
        }
    }
}

// --- [ 3. Linked List ] ---

struct Node { int data; struct Node* next; };

void printListVisual(struct Node* head, struct Node* highlightNode) {
    printf("\n--- LINKED LIST VISUAL ---\nHEAD -> ");
    struct Node* temp = head;
    while (temp != NULL) {
        if (temp == highlightNode) printf(GREEN "[ %d | %p ]" RESET " -> ", temp->data, (void*)temp->next);
        else printf("[ %d | %p ] -> ", temp->data, (void*)temp->next);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeList(struct Node* head) {
    struct Node* temp;
    while (head != NULL) { temp = head; head = head->next; free(temp); }
}

/**
 * @brief NEW: Helper to draw the linked list animation frame.
 */
void drawListState(struct Node* head, struct Node* highlight, const char* message) {
    clearScreen();
    printf("--- Linked List Visualizer ---\n");
    if (message) printf("\n%s\n", message);
    printListVisual(head, highlight);
}

void linkedListMenu() {
    struct Node* head = NULL;
    int choice = -1, value;
    while (choice != 0) {
        snprintf(msg_buffer, sizeof(msg_buffer), "1. Insert at BEGINNING\n0. Back to Main Menu\nEnter choice: ");
        drawListState(head, NULL, msg_buffer);
        scanf(" %d", &choice);
        
        if (choice == 1) {
            printf("Enter value to insert: ");
            scanf(" %d", &value);
            snprintf(msg_buffer, sizeof(msg_buffer), "Attempting to insert " YELLOW "%d" RESET " at BEGINNING...", value);
            drawListState(head, NULL, msg_buffer);
            visualDelay(ANIM_SPEED);

            // Step 1: Create
            struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
            newNode->data = value; newNode->next = NULL;
            snprintf(msg_buffer, sizeof(msg_buffer), "1. Created new node: " GREEN "[ %d | NULL ]" RESET, value);
            drawListState(head, NULL, msg_buffer);
            visualDelay(ANIM_SPEED);

            // Step 2: Link
            newNode->next = head;
            snprintf(msg_buffer, sizeof(msg_buffer), "2. Set new node's 'next' to point to old HEAD (%p)", (void*)head);
            drawListState(head, NULL, msg_buffer);
            printf("   New Node is now: " GREEN "[ %d | %p ]" RESET "\n", newNode->data, (void*)newNode->next);
            visualDelay(ANIM_SPEED);

            // Step 3: Move Head
            head = newNode;
            snprintf(msg_buffer, sizeof(msg_buffer), "3. Set " YELLOW "HEAD" RESET " to point to new node.\n\n" GREEN "SUCCESS!" RESET);
            drawListState(head, newNode, msg_buffer);
            visualDelay(ANIM_SPEED);
        }
    }
    freeList(head); // Clean up memory
}

// --- [ 4. Queue ] ---

#define MAX_QUEUE 5
struct Queue { int items[MAX_QUEUE]; int front; int rear; };

void printQueueVisual(struct Queue* q) {
    printf("\n--- QUEUE VISUAL ---\n  +---+---+---+---+---+\n  | ");
    for (int i = 0; i < MAX_QUEUE; i++) {
        if (i >= q->front && i <= q->rear && q->front != -1) {
            if (i == q->front) printf(YELLOW "%d" RESET " | ", q->items[i]);
            else if (i == q->rear) printf(GREEN "%d" RESET " | ", q->items[i]);
            else printf("%d | ", q->items[i]);
        } else printf("  | ");
    }
    printf("\n  +---+---+---+---+---+\n");
    if (q->front != -1) {
        printf("    ");
        for (int i = 0; i < q->front; i++) printf("    ");
        printf(YELLOW "^ FRONT" RESET "\n");
    }
    if (q->rear != -1) {
        printf("    ");
        for (int i = 0; i < q->rear; i++) printf("    ");
        printf(GREEN "  ^ REAR" RESET "\n");
    }
    if (q->front == -1) printf("  (Queue is Empty)\n");
}

/**
 * @brief NEW: Helper to draw the queue animation frame.
 */
void drawQueueState(struct Queue* q, const char* message) {
    clearScreen();
    printf("--- Queue Visualizer (Linear Array) ---\n");
    if (message) printf("\n%s\n", message);
    printQueueVisual(q);
}

void queueMenu() {
    struct Queue q; q.front = -1; q.rear = -1;
    int choice = -1, value;
    while (choice != 0) {
        snprintf(msg_buffer, sizeof(msg_buffer), "1. ENQUEUE\n2. DEQUEUE\n0. Back to Main Menu\nEnter choice: ");
        drawQueueState(&q, msg_buffer);
        scanf(" %d", &choice);
        switch (choice) {
            case 1: // ENQUEUE
                printf("Enter value to ENQUEUE: ");
                scanf(" %d", &value);
                snprintf(msg_buffer, sizeof(msg_buffer), "Attempting to ENQUEUE " YELLOW "%d" RESET "...", value);
                drawQueueState(&q, msg_buffer);
                visualDelay(ANIM_SPEED);
                if (q.rear == MAX_QUEUE - 1) {
                    snprintf(msg_buffer, sizeof(msg_buffer), "Attempting to ENQUEUE " YELLOW "%d" RESET "...\n\n" RED "!! QUEUE OVERFLOW !!" RESET, value);
                } else {
                    if (q.front == -1) q.front = 0;
                    q.rear++; q.items[q.rear] = value;
                    snprintf(msg_buffer, sizeof(msg_buffer), "SUCCESS: Enqueued " GREEN "%d" RESET ". REAR moves.", value);
                }
                drawQueueState(&q, msg_buffer);
                visualDelay(ANIM_SPEED);
                break;
            case 2: // DEQUEUE
                drawQueueState(&q, "Attempting to DEQUEUE...");
                visualDelay(ANIM_SPEED);
                if (q.front == -1 || q.front > q.rear) {
                    snprintf(msg_buffer, sizeof(msg_buffer), "Attempting to DEQUEUE...\n\n" RED "!! QUEUE UNDERFLOW !!" RESET);
                    q.front = -1; q.rear = -1;
                } else {
                    value = q.items[q.front]; q.front++;
                    snprintf(msg_buffer, sizeof(msg_buffer), "SUCCESS: Dequeued " RED "%d" RESET ". FRONT moves.", value);
                }
                drawQueueState(&q, msg_buffer);
                visualDelay(ANIM_SPEED);
                break;
        }
    }
}

// --- [ 5. Tree (Binary Search Tree) ] ---

#define COUNT 10
struct TreeNode { int data; struct TreeNode *left, *right; };

struct TreeNode* newTreeNode(int data) {
    struct TreeNode* node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    node->data = data; node->left = NULL; node->right = NULL;
    return node;
}

void printTree2DUtil(struct TreeNode* root, int space) {
    if (root == NULL) return;
    space += COUNT;
    printTree2DUtil(root->right, space);
    printf("\n");
    for (int i = COUNT; i < space; i++) printf(" ");
    printf(YELLOW "%d" RESET "\n", root->data);
    printTree2DUtil(root->left, space);
}

void printTreeVisual(struct TreeNode* root) {
    printf("\n--- TREE VISUAL (Rotated 90 deg Left) ---\n");
    if (root == NULL) printf("\n(Tree is Empty)\n");
    else printTree2DUtil(root, 0);
    printf("\n-----------------------------------------------\n");
}

/**
 * @brief NEW: Helper to draw the tree animation frame.
 */
void drawTreeState(struct TreeNode* root, const char* message) {
    clearScreen();
    printf("--- Binary Search Tree Visualizer ---\n");
    if (message) printf("\n%s\n", message);
    printTreeVisual(root);
}

void visualInorder(struct TreeNode* node) {
    if (node == NULL) return;
    visualInorder(node->left);
    printf("Visiting: " GREEN "%d" RESET "\n", node->data);
    visualDelay(ANIM_SPEED);
    visualInorder(node->right);
}

struct TreeNode* visualInsert(struct TreeNode* root, int value) {
    if (root == NULL) {
        snprintf(msg_buffer, sizeof(msg_buffer), "Tree is empty. Inserting " GREEN "%d" RESET " as root.", value);
        drawTreeState(root, msg_buffer);
        visualDelay(ANIM_SPEED);
        return newTreeNode(value);
    }
    struct TreeNode* current = root, *parent = NULL;
    while (current != NULL) {
        parent = current;
        snprintf(msg_buffer, sizeof(msg_buffer), "Comparing " YELLOW "%d" RESET " with node " RED "%d" RESET, value, current->data);
        drawTreeState(root, msg_buffer);
        visualDelay(ANIM_SPEED);
        
        if (value < current->data) {
            snprintf(msg_buffer, sizeof(msg_buffer), "-> " YELLOW "%d" RESET " < " RED "%d" RESET ". Going " GREEN "LEFT" RESET ".", value, current->data);
            current = current->left;
        } else {
            snprintf(msg_buffer, sizeof(msg_buffer), "-> " YELLOW "%d" RESET " >= " RED "%d" RESET ". Going " GREEN "RIGHT" RESET ".", value, current->data);
            current = current->right;
        }
        drawTreeState(root, msg_buffer);
        visualDelay(ANIM_SPEED);
    }
    
    if (value < parent->data) {
        snprintf(msg_buffer, sizeof(msg_buffer), "Found NULL spot to the " GREEN "LEFT" RESET " of " RED "%d" RESET ". Inserting " GREEN "%d" RESET ".", parent->data, value);
        parent->left = newTreeNode(value);
    } else {
        snprintf(msg_buffer, sizeof(msg_buffer), "Found NULL spot to the " GREEN "RIGHT" RESET " of " RED "%d" RESET ". Inserting " GREEN "%d" RESET ".", parent->data, value);
        parent->right = newTreeNode(value);
    }
    drawTreeState(root, msg_buffer);
    visualDelay(ANIM_SPEED);
    return root;
}

void freeTree(struct TreeNode* node) {
    if (node == NULL) return;
    freeTree(node->left); freeTree(node->right); free(node);
}

void treeMenu() {
    struct TreeNode* root = NULL;
    int choice = -1, value;
    while(choice != 0) {
        snprintf(msg_buffer, sizeof(msg_buffer), "1. Insert a value\n2. Show Inorder Traversal (Animated)\n0. Back to Main Menu\nEnter choice: ");
        drawTreeState(root, msg_buffer);
        scanf(" %d", &choice);
        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf(" %d", &value);
                root = visualInsert(root, value);
                break;
            case 2:
                drawTreeState(root, "--- Animated Inorder Traversal ---");
                visualInorder(root);
                printf(GREEN "Traversal Complete." RESET "\n");
                pressEnterToContinue();
                break;
        }
    }
    freeTree(root);
}

// --- [ 6. Graph (BFS) ] ---

#define V 5 // 5 vertices (0 to 4)

void printGraphVisual(int graph[V][V]) {
    printf("\n--- GRAPH (Adjacency Matrix) ---\n    ");
    for (int i = 0; i < V; i++) printf(YELLOW "%d " RESET, i);
    printf("\n  +");
    for (int i = 0; i < V; i++) printf("--");
    printf("+\n");
    for (int i = 0; i < V; i++) {
        printf(YELLOW "%d" RESET " | ", i);
        for (int j = 0; j < V; j++) {
            if (graph[i][j]) printf(GREEN "%d " RESET, graph[i][j]);
            else printf("%d ", graph[i][j]);
        }
        printf("|\n");
    }
}

/**
 * @brief NEW: Helper to draw the BFS animation frame.
 */
void drawBFSState(int queue[], int front, int rear, bool visited[], const char* message) {
    clearScreen();
    printf("--- Visual BFS Traversal ---\n");
    printf("Queue:   [ ");
    for(int i = front; i < rear; i++) printf(YELLOW "%d " RESET, queue[i]);
    printf("]\n");
    printf("Visited: [ ");
    for(int i = 0; i < V; i++) if(visited[i]) printf(GREEN "%d " RESET, i);
    printf("]\n\n");
    if(message) printf("%s\n", message);
}

void visualBFS(int graph[V][V], int startNode) {
    bool visited[V]; memset(visited, false, sizeof(visited));
    int queue[V]; int front = 0, rear = 0;
    queue[rear++] = startNode; visited[startNode] = true;
    while (front < rear) {
        int u = queue[front++];
        snprintf(msg_buffer, sizeof(msg_buffer), "Popped " RED "%d" RESET " from queue. Visiting its neighbors...", u);
        drawBFSState(queue, front, rear, visited, msg_buffer);
        visualDelay(ANIM_SPEED);
        for (int v = 0; v < V; v++) {
            if (graph[u][v] == 1 && !visited[v]) {
                visited[v] = true; queue[rear++] = v;
                snprintf(msg_buffer, sizeof(msg_buffer), "... Found unvisited neighbor " GREEN "%d" RESET ". Adding to queue.", v);
                drawBFSState(queue, front, rear, visited, msg_buffer);
                visualDelay(ANIM_SPEED);
            }
        }
    }
    snprintf(msg_buffer, sizeof(msg_buffer), GREEN "BFS Traversal Complete!" RESET);
    drawBFSState(queue, front, rear, visited, msg_buffer);
    pressEnterToContinue();
}

void graphMenu() {
    int graph[V][V]; memset(graph, 0, sizeof(graph));
    int choice = -1, u, v, startNode;
    while (choice != 0) {
        clearScreen();
        printf("--- Graph Visualizer (BFS, %d vertices) ---\n", V);
        printGraphVisual(graph);
        printf("\n1. Add an Edge (Undirected)\n2. Run Animated BFS\n0. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf(" %d", &choice);
        switch (choice) {
            case 1:
                printf("Enter edge (u v), e.g., 0 1: ");
                scanf(" %d %d", &u, &v);
                if (u >= 0 && u < V && v >= 0 && v < V) {
                    graph[u][v] = 1; graph[v][u] = 1;
                    printf(GREEN "Added edge between %d and %d." RESET "\n", u, v);
                } else printf(RED "Invalid vertices." RESET "\n");
                visualDelay(ANIM_SPEED / 2);
                break;
            case 2:
                printf("Enter starting node for BFS (0 to %d): ", V - 1);
                scanf(" %d", &startNode);
                if (startNode >= 0 && startNode < V) visualBFS(graph, startNode);
                else { printf(RED "Invalid start node." RESET "\n"); visualDelay(ANIM_SPEED / 2); }
                break;
        }
    }
}

// --- [ Main Function (The "Game" Menu) ] ---

int main() {
    int choice = -1;
    while (choice != 0) {
        clearScreen();
        printf(YELLOW "=============== C Data Structure Visualizer ===============\n" RESET);
        printf("Welcome! Pick a topic to visualize:\n\n");
        printf("  1. Array Sorting (Bubble Sort)\n");
        printf("  2. Stack (Push / Pop)\n");
        printf("  3. Linked List (Insertion)\n");
        printf("  4. Queue (Enqueue / Dequeue)\n");
        printf("  5. Graph (BFS Traversal)\n");
        printf("  6. Tree (BST Insert / Traversal)\n");
        printf("\n  0. Exit\n");
        printf(YELLOW "=========================================================\n" RESET);
        printf("Enter your choice: ");
        scanf(" %d", &choice);

        switch (choice) {
            case 1: arrayMenu(); break;
            case 2: stackMenu(); break;
            case 3: linkedListMenu(); break;
            case 4: queueMenu(); break;
            case 5: graphMenu(); break;
            case 6: treeMenu(); break;
            case 0: printf("Exiting... Goodbye!\n"); break;
            default: printf(RED "Invalid choice! Please try again." RESET "\n"); visualDelay(ANIM_SPEED);
        }
    }
    return 0;
}