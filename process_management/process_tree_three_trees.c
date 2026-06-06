#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {

    /*
     * ================================================
     * TREE 1:
     *         1 (root)
     *        / \
     *       5   3 (inner node)
     *           |
     *           4 (leaf)
     *
     * Process 1 forks Process 5 and Process 3
     * Process 3 forks Process 4
     * Process 5 is a leaf (no children)
     * Process 4 is a leaf (no children)
     * ================================================
     */

    printf("\n========== TREE 1 ==========\n");
    printf("Node 1 (ROOT) | PID=%d\n", getpid());

    // --- Fork Child "5" (left leaf of root) ---
    pid_t pid5 = fork();
    if (pid5 < 0) { perror("Fork failed"); exit(1); }

    if (pid5 == 0) {
        /*
         * Process "5" — LEFT LEAF of root node 1
         * Has no children, terminates immediately after printing
         */
        printf("Node 5 (LEAF) | PID=%d | Parent PID=%d\n", getpid(), getppid());
        exit(0);
    }

    // --- Fork Child "3" (right inner node of root) ---
    pid_t pid3 = fork();
    if (pid3 < 0) { perror("Fork failed"); exit(1); }

    if (pid3 == 0) {
        /*
         * Process "3" — RIGHT INNER NODE of root node 1
         * This is an inner node, so it must fork its own child (4)
         */
        printf("Node 3 (INNER NODE) | PID=%d | Parent PID=%d\n", getpid(), getppid());

        // Process 3 forks Process 4 (its only child — a leaf)
        pid_t pid4 = fork();
        if (pid4 < 0) { perror("Fork failed"); exit(1); }

        if (pid4 == 0) {
            /*
             * Process "4" — LEAF child of node 3
             * Deepest node in Tree 1, no children
             */
            printf("Node 4 (LEAF) | PID=%d | Parent PID=%d\n", getpid(), getppid());
            exit(0);
        }

        // Node 3 waits for Node 4 to finish before it exits
        wait(NULL);
        exit(0);
    }

    // Root (Node 1) waits for both Node 5 and Node 3 to finish
    wait(NULL);
    wait(NULL);
    printf("Node 1 (ROOT) — Tree 1 complete\n");

    /*
     * ================================================
     * TREE 2:
     *       6 (root)
     *       |
     *       9 (leaf)
     *
     * Simplest tree — root with one single child
     * ================================================
     */

    printf("\n========== TREE 2 ==========\n");
    printf("Node 6 (ROOT) | PID=%d\n", getpid());

    // Root node 6 forks its only child, node 9
    pid_t pid9 = fork();
    if (pid9 < 0) { perror("Fork failed"); exit(1); }

    if (pid9 == 0) {
        /*
         * Process "9" — LEAF and only child of root node 6
         * No children to fork, terminates immediately
         */
        printf("Node 9 (LEAF) | PID=%d | Parent PID=%d\n", getpid(), getppid());
        exit(0);
    }

    // Root (Node 6) waits for Node 9
    wait(NULL);
    printf("Node 6 (ROOT) — Tree 2 complete\n");

    /*
     * ================================================
     * TREE 3:
     *         8 (root)
     *         |
     *         0 (inner node)
     *        / \
     *       7   2 (both leaves)
     *
     * Node 8 forks Node 0
     * Node 0 forks Node 7 and Node 2 (both leaves, run in parallel)
     * ================================================
     */

    printf("\n========== TREE 3 ==========\n");
    printf("Node 8 (ROOT) | PID=%d\n", getpid());

    // Root node 8 forks its only child, inner node 0
    pid_t pid0 = fork();
    if (pid0 < 0) { perror("Fork failed"); exit(1); }

    if (pid0 == 0) {
        /*
         * Process "0" — INNER NODE, only child of root node 8
         * Must fork two leaf children: Node 7 and Node 2
         */
        printf("Node 0 (INNER NODE) | PID=%d | Parent PID=%d\n", getpid(), getppid());

        // Node 0 forks Node 7 (left leaf)
        pid_t pid7 = fork();
        if (pid7 < 0) { perror("Fork failed"); exit(1); }

        if (pid7 == 0) {
            /*
             * Process "7" — LEFT LEAF of inner node 0
             * No children, terminates immediately
             */
            printf("Node 7 (LEAF) | PID=%d | Parent PID=%d\n", getpid(), getppid());
            exit(0);
        }

        // Node 0 forks Node 2 (right leaf)
        pid_t pid2 = fork();
        if (pid2 < 0) { perror("Fork failed"); exit(1); }

        if (pid2 == 0) {
            /*
             * Process "2" — RIGHT LEAF of inner node 0
             * No children, terminates immediately
             * Runs in PARALLEL with Node 7
             */
            printf("Node 2 (LEAF) | PID=%d | Parent PID=%d\n", getpid(), getppid());
            exit(0);
        }

        /*
         * Node 0 waits for BOTH its children (Node 7 and Node 2)
         * Both children run in parallel — Node 0 collects whichever finishes first
         */
        wait(NULL); // wait for first child to finish (7 or 2, whichever first)
        wait(NULL); // wait for second child to finish
        exit(0);    // Node 0 exits, unblocking Node 8's wait()
    }

    // Root Node 8 waits for inner Node 0 (which waits for 7 and 2)
    wait(NULL);
    printf("Node 8 (ROOT) — Tree 3 complete\n");

    printf("\n========== ALL TREES COMPLETE ==========\n");
    return 0;
}
// ```

// ---

// ## Expected Output
// ```
// ========== TREE 1 ==========
// Node 1 (ROOT)       | PID=1000
// Node 5 (LEAF)       | PID=1001 | Parent PID=1000
// Node 3 (INNER NODE) | PID=1002 | Parent PID=1000
// Node 4 (LEAF)       | PID=1003 | Parent PID=1002
// Node 1 (ROOT) — Tree 1 complete

// ========== TREE 2 ==========
// Node 6 (ROOT)       | PID=1000
// Node 9 (LEAF)       | PID=1004 | Parent PID=1000
// Node 6 (ROOT) — Tree 2 complete

// ========== TREE 3 ==========
// Node 8 (ROOT)       | PID=1000
// Node 0 (INNER NODE) | PID=1005 | Parent PID=1000
// Node 7 (LEAF)       | PID=1006 | Parent PID=1005
// Node 2 (LEAF)       | PID=1007 | Parent PID=1005
// Node 8 (ROOT) — Tree 3 complete

// ========== ALL TREES COMPLETE ==========

