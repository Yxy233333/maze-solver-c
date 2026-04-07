// BFS maze solver

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "cell.h"
#include "matrix.h"
#include "Maze.h"
#include "Queue.h"
bool inBounds(Maze m, struct cell c);
bool sameCell(struct cell a, struct cell b);

bool solve(Maze m) {
    int rows = MazeHeight(m);
    int cols = MazeWidth(m);
    // visited[r][c] = true: already visited
    bool **visited = createBoolMatrix(rows, cols);
    // pred[r][c]: pre_matrix
    struct cell ** prev = createCellMatrix(rows, cols);
    Queue q = QueueNew();
    struct cell start = MazeGetStart(m);

    // enqueue
    QueueEnqueue(q, start);
    visited[start.row][start.col] = true;

    while (!QueueIsEmpty(q)) {
        struct cell curr = QueueDequeue(q);

        if (MazeVisit(m, curr)) {
            // From the end
            struct cell p = curr;
            while (!sameCell(p, start)) {
                MazeMarkPath(m, p);
                p = prev[p.row][p.col];
            }
            MazeMarkPath(m, start);

            freeBoolMatrix(visited);
            freeCellMatrix(prev);
            QueueFree(q);
            return true;
        }
        // check
        struct cell neighbours[4] = {
            {curr.row, curr.col - 1}, // Left
            {curr.row, curr.col + 1}, // Right
            {curr.row - 1, curr.col}, // Up
            {curr.row + 1, curr.col} // Down
        };
        for (int i = 0; i < 4; i++) {
            struct cell next = neighbours[i];
            if (!inBounds(m, next)) {
                continue;
            }
            if (MazeIsWall(m, next)) {
                continue;
            }
            if (visited[next.row][next.col]) {
                continue;
            }
            visited[next.row][next.col] = true;
            prev[next.row][next.col] = curr;
            QueueEnqueue(q, next);
        }
    }
    freeBoolMatrix(visited);
    freeCellMatrix(prev);
    QueueFree(q);
    return false;
}


bool inBounds(Maze m, struct cell c) {
    return c. row >= 0 && c.row < MazeHeight(m) && c.col >= 0 && c.col < MazeWidth(m);
}

bool sameCell(struct cell a, struct cell b) {
    return a.row == b.row && a.col == b.col;
}
