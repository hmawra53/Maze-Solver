/*
 * ============================================================
 *   MAZE SOLVER USING BFS (Breadth-First Search)
 *   Data Structures & Algorithms Project in C
 * ============================================================
 *
 * Description:
 *   This program reads a maze from a 2D grid and finds the
 *   shortest path from the Source (S) to the Destination (D)
 *   using Breadth-First Search (BFS) algorithm.
 *
 * Maze Legend:
 *   '0' = Open path (walkable)
 *   '1' = Wall (blocked)
 *   'S' = Source / Start
 *   'D' = Destination / End
 *   '*' = Shortest path (shown after solving)
 *
 * Data Structures Used:
 *   - Queue (implemented as array-based circular queue)
 *   - 2D Array for the maze
 *   - 2D Array for visited tracking
 *   - 2D Array for parent tracking (to reconstruct path)
 *
 * Time Complexity:  O(V + E) = O(rows * cols)
 * Space Complexity: O(rows * cols)
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* ─── Constants ──────────────────────────────────────────── */
#define MAX_ROWS   20
#define MAX_COLS   20
#define QUEUE_SIZE (MAX_ROWS * MAX_COLS)

/* ─── Cell Structure ─────────────────────────────────────── */
typedef struct {
    int row;
    int col;
} Cell;

/* ─── Queue (Array-Based) ────────────────────────────────── */
typedef struct {
    Cell  data[QUEUE_SIZE];
    int   front;
    int   rear;
    int   size;
} Queue;

void queue_init(Queue *q) {
    q->front = 0;
    q->rear  = -1;
    q->size  = 0;
}

bool queue_is_empty(Queue *q) {
    return q->size == 0;
}

bool queue_enqueue(Queue *q, Cell c) {
    if (q->size == QUEUE_SIZE) return false;   /* full */
    q->rear = (q->rear + 1) % QUEUE_SIZE;
    q->data[q->rear] = c;
    q->size++;
    return true;
}

Cell queue_dequeue(Queue *q) {
    Cell c = q->data[q->front];
    q->front = (q->front + 1) % QUEUE_SIZE;
    q->size--;
    return c;
}

/* ─── BFS Direction Vectors (4-directional) ─────────────── */
int dr[] = {-1, 1, 0, 0};   /* Up, Down, Left, Right */
int dc[] = { 0, 0,-1, 1};
const char *dir_name[] = {"Up", "Down", "Left", "Right"};

/* ─── Maze Data ──────────────────────────────────────────── */
int  rows, cols;
char maze[MAX_ROWS][MAX_COLS + 1];

/* ─── BFS Tracking ───────────────────────────────────────── */
bool visited[MAX_ROWS][MAX_COLS];
Cell parent[MAX_ROWS][MAX_COLS];   /* stores the cell we came from */

/* ─── Utility: Print Maze ────────────────────────────────── */
void printMaze(const char *title) {
    printf("\n--- %s ---\n", title);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            switch (maze[i][j]) {
                case 'S': printf("S "); break;
                case 'D': printf("D "); break;
                case '*': printf("* "); break;
                case '1': printf("# "); break; // wall
                default : printf(". "); break; // path
            }

        }
        printf("\n");
    }
}

/* ─── Find Source and Destination ───────────────────────── */
Cell find_cell(char target) {
    Cell c = {-1, -1};
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (maze[i][j] == target) { c.row = i; c.col = j; return c; }
    return c;
}

/* ─── Reconstruct Path from parent[][] ──────────────────── */
int reconstruct_path(Cell src, Cell dst) {
    Cell path[QUEUE_SIZE];
    int  length = 0;
    Cell cur = dst;

    /* Trace back from destination to source */
    while (!(cur.row == src.row && cur.col == src.col)) {
        path[length++] = cur;
        cur = parent[cur.row][cur.col];
    }
    path[length++] = src;

    /* Reverse to get source→destination order */
    printf("\n  ┌─ Shortest Path (%d steps) ─────────────────────┐\n", length - 1);
    printf("  │  ");
    
    for (int i = length - 1; i >= 0; i--) {
        if (maze[path[i].row][path[i].col] != 'S' &&
            maze[path[i].row][path[i].col] != 'D')
            maze[path[i].row][path[i].col] = '*';   /* mark path */
        printf("(%d,%d)", path[i].row, path[i].col);
        if (i > 0) printf(" → ");
        if ((length - i) % 5 == 0 && i > 0) printf("\n  │  ");
    }
    printf("\n  └────────────────────────────────────────────────┘\n");

    return length - 1;   /* number of steps */
}

/* ─── BFS Core Algorithm ─────────────────────────────────── */
bool bfs(Cell src, Cell dst) {
    Queue q;
    queue_init(&q);

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            visited[i][j] = false;
            parent[i][j] = (Cell){-1, -1};
        }

    visited[src.row][src.col] = true;
    queue_enqueue(&q, src);

    while (!queue_is_empty(&q)) {
        Cell cur = queue_dequeue(&q);

        if (cur.row == dst.row && cur.col == dst.col) {
            return true;
        }

        for (int d = 0; d < 4; d++) {
            int nr = cur.row + dr[d];
            int nc = cur.col + dc[d];

            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (maze[nr][nc] == '1') continue;
            if (visited[nr][nc]) continue;

            visited[nr][nc] = true;
            parent[nr][nc] = cur;
            queue_enqueue(&q, (Cell){nr, nc});
        }
    }

    return false;
}
/* ─── Load a predefined maze ─────────────────────────────── */
void load_sample_maze(int choice) {
    const char *mazes[][10] = {
        /* Maze 1 — Simple 7×7 */
        {
            "S010000",
            "0010110",
            "0000100",
            "0110100",
            "0100000",
            "0101110",
            "000000D",
            NULL
        },
        /* Maze 2 — Winding 8×8 */
        {
            "S1000000",
            "01011110",
            "01010010",
            "00010110",
            "11010010",
            "10010110",
            "10000010",
            "111111D0",     /* Note: 'D' inside the string is fine */
            NULL
        },
        /* Maze 3 — No path exists 5×5 */
        {
            "S0010",
            "11110",
            "00110",
            "01110",
            "0001D",
            NULL
        }
    };

    rows = 0;
    const char **selected = mazes[choice];
    while (selected[rows] != NULL) {
        strncpy(maze[rows], selected[rows], MAX_COLS);
        maze[rows][MAX_COLS] = '\0';
        rows++;
    }
    cols = (int)strlen(maze[0]);
}

/* ─── Custom maze input ──────────────────────────────────── */
void input_custom_maze(void) {
    printf("\n=== CUSTOM MAZE INPUT ===\n");

    do {
        printf("Enter rows (1-%d): ", MAX_ROWS);
        scanf("%d", &rows);
    } while (rows <= 0 || rows > MAX_ROWS);

    do {
        printf("Enter columns (1-%d): ", MAX_COLS);
        scanf("%d", &cols);
    } while (cols <= 0 || cols > MAX_COLS);

    printf("\nInstructions:\n");
    printf("  S = Start\n");
    printf("  D = Destination\n");
    printf("  0 = Open path\n");
    printf("  1 = Wall\n\n");

    for (int i = 0; i < rows; i++) {
        while (1) {
            printf("Enter row %d: ", i);
            scanf("%s", maze[i]);

            if ((int)strlen(maze[i]) != cols) {
                printf("Length must be %d. Try again.\n", cols);
                continue;
            }

            bool valid = true;
            for (int j = 0; j < cols; j++) {
                char ch = maze[i][j];
                if (!(ch == '0' || ch == '1' || ch == 'S' || ch == 'D')) {
                    valid = false;
                    break;
                }
            }

            if (!valid) {
                printf("Invalid characters used. Try again.\n");
                continue;
            }

            break;
        }
    }
}

/* ─── Main ───────────────────────────────────────────────── */
int main(void) {
    int choice;
    char retry;

    do {
        printf("\n=========== MAZE SOLVER ===========\n");
        printf("1. Sample Maze 1\n");
        printf("2. Sample Maze 2\n");
        printf("3. Sample Maze 3 (No Path)\n");
        printf("4. Enter Custom Maze\n");
        printf("===================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice >= 1 && choice <= 3)
            load_sample_maze(choice - 1);
        else if (choice == 4)
            input_custom_maze();
        else {
            printf("Invalid choice! Defaulting to Maze 1.\n");
            load_sample_maze(0);
        }

        Cell src = find_cell('S');
        Cell dst = find_cell('D');

        if (src.row == -1 || dst.row == -1) {
            printf("Error: Missing S or D!\n");
            continue;
        }

        printMaze("Original Maze");

        if (bfs(src, dst)) {
            int steps = reconstruct_path(src, dst);
            printf("\nPath found! Steps: %d\n", steps);
            printMaze("Solved Maze");
        } else {
            printf("\nNo path exists!\n");
        }

        printf("\nDo you want to try again? (y/n): ");
        scanf(" %c", &retry);

    } while (retry == 'y' || retry == 'Y');

    printf("\nThank you for using Maze Solver!\n");
    return 0;
}
