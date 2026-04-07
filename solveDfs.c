// DFS maze solver

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "cell.h"
#include "matrix.h"
#include "Maze.h"
#include "Stack.h"

bool inBounds(Maze m, struct cell c);
bool sameCell(struct cell a, struct cell b);

bool solve(Maze m) {
    int rows = MazeHeight(m);
    int cols = MazeWidth(m);
    // visited[r][c]
    bool **visited = createBoolMatrix(rows, cols);
    struct cell **prev = createCellMatrix(rows, cols);

    Stack s = StackNew();
    struct cell start = MazeGetStart(m);
    StackPush(s, start);
    while (!StackIsEmpty(s)) {
        struct cell curr = StackPop(s);
        if (visited[curr.row][curr.col]) {
            continue;
        }
        visited[curr.row][curr.col] = true;

        if (MazeVisit(m, curr)) {
            struct cell p = curr;
            while (!sameCell(p, start)) {
                MazeMarkPath(m, p);
                p = prev[p.row][p.col];
            }
            MazeMarkPath(m, start);
            freeBoolMatrix(visited);
            freeCellMatrix(prev);
            StackFree(s);
            return true;
        }
        struct cell neighbours[4] = {
            {curr.row, curr.col - 1}, // Left
            {curr.row + 1, curr.col}, // Down
            {curr.row, curr.col + 1}, // Right
            {curr.row - 1, curr.col}, // Up          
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
            prev[next.row][next.col] = curr;
            StackPush(s, next);
        }
    }
    freeBoolMatrix(visited);
    freeCellMatrix(prev);
    StackFree(s);
    return false;
}

bool inBounds(Maze m, struct cell c) {
    return c.row >= 0 && c.row < MazeHeight(m) &&
            c.col >= 0 && c.col < MazeWidth(m);
}

bool sameCell(struct cell a, struct cell b) {
    return a.row == b.row && a.col == b.col;
}

