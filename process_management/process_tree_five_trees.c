#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

/* Helper macro to safely fork and handle error */
#define SAFE_FORK(var) \
    var = fork(); \
    if (var < 0) { perror("Fork failed"); exit(1); }

/* Helper: wait for n children */
void wait_for(int n) {
    for (int i = 0; i < n; i++) wait(NULL);
}

int main() {

    /* =====================================================
     * TREE 1:
     *           10 (root)
     *          /  \
     *         6    18   (inner nodes)
     *        / \  /  \
     *       4  8 15  21 (leaves)
     *
     * Root 10 forks: 6, 18
     * Node 6 forks:  4, 8
     * Node 18 forks: 15, 21
     * ===================================================== */
    printf("\n============ TREE 1 ============\n");
    printf("Node 10 (ROOT)       | PID=%d\n", getpid());

    pid_t p6, p18;

    // Root 10 forks inner node 6
    SAFE_FORK(p6);
    if (p6 == 0) {
        printf("Node  6 (INNER)      | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t p4, p8;

        // Node 6 forks leaf 4
        SAFE_FORK(p4);
        if (p4 == 0) {
            printf("Node  4 (LEAF)       | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        // Node 6 forks leaf 8
        SAFE_FORK(p8);
        if (p8 == 0) {
            printf("Node  8 (LEAF)       | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(2); // Node 6 waits for leaves 4 and 8
        exit(0);
    }

    // Root 10 forks inner node 18
    SAFE_FORK(p18);
    if (p18 == 0) {
        printf("Node 18 (INNER)      | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t p15, p21;

        // Node 18 forks leaf 15
        SAFE_FORK(p15);
        if (p15 == 0) {
            printf("Node 15 (LEAF)       | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        // Node 18 forks leaf 21
        SAFE_FORK(p21);
        if (p21 == 0) {
            printf("Node 21 (LEAF)       | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(2); // Node 18 waits for leaves 15 and 21
        exit(0);
    }

    wait_for(2); // Root 10 waits for nodes 6 and 18
    printf("Node 10 (ROOT) — Tree 1 complete\n");


    /* =====================================================
     * TREE 2:
     *           A (root)
     *          / \
     *         B   C    (B=inner, C=inner)
     *         |  / \
     *         D E   F  (all leaves)
     *
     * Root A forks: B, C
     * Node B forks: D
     * Node C forks: E, F
     * ===================================================== */
    printf("\n============ TREE 2 ============\n");
    printf("Node A (ROOT)        | PID=%d\n", getpid());

    pid_t pB, pC;

    // Root A forks inner node B
    SAFE_FORK(pB);
    if (pB == 0) {
        printf("Node B (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t pD;

        // Node B forks leaf D
        SAFE_FORK(pD);
        if (pD == 0) {
            printf("Node D (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(1); // B waits for D
        exit(0);
    }

    // Root A forks inner node C
    SAFE_FORK(pC);
    if (pC == 0) {
        printf("Node C (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t pE, pF;

        // Node C forks leaf E
        SAFE_FORK(pE);
        if (pE == 0) {
            printf("Node E (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        // Node C forks leaf F
        SAFE_FORK(pF);
        if (pF == 0) {
            printf("Node F (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(2); // C waits for E and F
        exit(0);
    }

    wait_for(2); // Root A waits for B and C
    printf("Node A (ROOT) — Tree 2 complete\n");


    /* =====================================================
     * TREE 3 (blue):
     *           A (root)
     *         / | \
     *        B  C  D    (B=inner, C=inner, D=leaf)
     *        |  |\
     *        E  F G     (all leaves)
     *
     * Root A forks: B, C, D
     * Node B forks: E
     * Node C forks: F, G
     * ===================================================== */
    printf("\n============ TREE 3 ============\n");
    printf("Node A (ROOT)        | PID=%d\n", getpid());

    pid_t pB3, pC3, pD3;

    // Root A forks inner node B
    SAFE_FORK(pB3);
    if (pB3 == 0) {
        printf("Node B (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t pE3;
        SAFE_FORK(pE3);
        if (pE3 == 0) {
            printf("Node E (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(1); // B waits for E
        exit(0);
    }

    // Root A forks inner node C
    SAFE_FORK(pC3);
    if (pC3 == 0) {
        printf("Node C (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t pF3, pG3;

        // Node C forks leaf F
        SAFE_FORK(pF3);
        if (pF3 == 0) {
            printf("Node F (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        // Node C forks leaf G
        SAFE_FORK(pG3);
        if (pG3 == 0) {
            printf("Node G (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(2); // C waits for F and G
        exit(0);
    }

    // Root A forks leaf D
    SAFE_FORK(pD3);
    if (pD3 == 0) {
        printf("Node D (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
        exit(0);
    }

    wait_for(3); // Root A waits for B, C, D
    printf("Node A (ROOT) — Tree 3 complete\n");


    /* =====================================================
     * TREE 4 (Logical View):
     *            A (root)
     *          / | \
     *         B  C  D      (all inner nodes)
     *         |  |  |\
     *         E  F  G H    (all leaves)
     *
     * Root A forks: B, C, D
     * Node B forks: E
     * Node C forks: F
     * Node D forks: G, H
     * ===================================================== */
    printf("\n============ TREE 4 (Logical View) ============\n");
    printf("Node A (ROOT)        | PID=%d\n", getpid());

    pid_t pB4, pC4, pD4;

    // Root A forks inner node B
    SAFE_FORK(pB4);
    if (pB4 == 0) {
        printf("Node B (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t pE4;
        SAFE_FORK(pE4);
        if (pE4 == 0) {
            printf("Node E (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(1); // B waits for E
        exit(0);
    }

    // Root A forks inner node C
    SAFE_FORK(pC4);
    if (pC4 == 0) {
        printf("Node C (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t pF4;
        SAFE_FORK(pF4);
        if (pF4 == 0) {
            printf("Node F (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(1); // C waits for F
        exit(0);
    }

    // Root A forks inner node D
    SAFE_FORK(pD4);
    if (pD4 == 0) {
        printf("Node D (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t pG4, pH4;

        // Node D forks leaf G
        SAFE_FORK(pG4);
        if (pG4 == 0) {
            printf("Node G (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        // Node D forks leaf H
        SAFE_FORK(pH4);
        if (pH4 == 0) {
            printf("Node H (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(2); // D waits for G and H
        exit(0);
    }

    wait_for(3); // Root A waits for B, C, D
    printf("Node A (ROOT) — Tree 4 complete\n");


    /* =====================================================
     * TREE 5:
     *              1 (root)
     *             / \
     *            2   3        (inner nodes)
     *           / \   \
     *          4   5   6      (4=inner, 5=leaf, 6=leaf)
     *         / \       \
     *        8   9       7    (leaves)
     *
     * Root 1 forks: 2, 3
     * Node 2 forks: 4, 5
     * Node 3 forks: 6
     * Node 4 forks: 8, 9
     * Node 6 forks: 7
     * ===================================================== */
    printf("\n============ TREE 5 ============\n");
    printf("Node 1 (ROOT)        | PID=%d\n", getpid());

    pid_t p2, p3;

    // Root 1 forks inner node 2
    SAFE_FORK(p2);
    if (p2 == 0) {
        printf("Node 2 (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t p4, p5;

        // Node 2 forks inner node 4
        SAFE_FORK(p4);
        if (p4 == 0) {
            printf("Node 4 (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

            pid_t p8, p9;

            // Node 4 forks leaf 8
            SAFE_FORK(p8);
            if (p8 == 0) {
                printf("Node 8 (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
                exit(0);
            }

            // Node 4 forks leaf 9
            SAFE_FORK(p9);
            if (p9 == 0) {
                printf("Node 9 (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
                exit(0);
            }

            wait_for(2); // Node 4 waits for 8 and 9
            exit(0);
        }

        // Node 2 forks leaf 5
        SAFE_FORK(p5);
        if (p5 == 0) {
            printf("Node 5 (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
            exit(0);
        }

        wait_for(2); // Node 2 waits for 4 and 5
        exit(0);
    }

    // Root 1 forks inner node 3
    SAFE_FORK(p3);
    if (p3 == 0) {
        printf("Node 3 (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

        pid_t p6;

        // Node 3 forks inner node 6
        SAFE_FORK(p6);
        if (p6 == 0) {
            printf("Node 6 (INNER)       | PID=%d | ParentPID=%d\n", getpid(), getppid());

            pid_t p7;

            // Node 6 forks leaf 7
            SAFE_FORK(p7);
            if (p7 == 0) {
                printf("Node 7 (LEAF)        | PID=%d | ParentPID=%d\n", getpid(), getppid());
                exit(0);
            }

            wait_for(1); // Node 6 waits for 7
            exit(0);
        }

        wait_for(1); // Node 3 waits for 6
        exit(0);
    }

    wait_for(2); // Root 1 waits for 2 and 3
    printf("Node 1 (ROOT) — Tree 5 complete\n");

    printf("\n======== ALL 5 TREES COMPLETE ========\n");
    return 0;
}