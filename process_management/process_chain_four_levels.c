#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>   // fork(), getpid(), sleep()
#include <sys/wait.h> // wait()

int main() {

    /*
     * PARALLEL PROGRAMMING CHAIN STRUCTURE:
     * ======================================
     * This program creates a LINEAR CHAIN of 4 processes:
     *
     *   Process 1 (main/parent)
     *       |
     *       +---> Process 2
     *                 |
     *                 +---> Process 3
     *                           |
     *                           +---> Process 4 (does the actual work)
     *
     * Each process waits for its DIRECT child only.
     * This models a pipeline where tasks can be delegated
     * down the chain, and completion is reported back up.
     *
     * Termination order (innermost first):
     *   Process 4 → Process 3 → Process 2 → Process 1
     */

    printf("Process 1 (PID=%d): Starting — forking Process 2...\n", getpid());

    /*
     * FORK #1: Process 1 creates Process 2
     *
     * After this fork():
     *   Process 1 receives: pid1 = Process 2's PID (positive)
     *   Process 2 receives: pid1 = 0
     *
     * Both processes continue from here, but take different
     * paths based on the value of pid1.
     */
    pid_t pid1 = fork();

    if (pid1 < 0) {
        perror("Fork 1 failed");
        exit(1);
    }

    /* ============================================================
     * PROCESS 2's execution block
     * Process 1 skips this entire if-block (its pid1 > 0)
     * ============================================================ */
    if (pid1 == 0) {

        printf("Process 2 (PID=%d): Started — forking Process 3...\n", getpid());

        /*
         * FORK #2: Process 2 creates Process 3
         *
         * After this fork():
         *   Process 2 receives: pid2 = Process 3's PID (positive)
         *   Process 3 receives: pid2 = 0
         *
         * Now 3 processes exist simultaneously:
         * Process 1 (blocked on wait), Process 2, Process 3
         */
        pid_t pid2 = fork();

        if (pid2 < 0) {
            perror("Fork 2 failed");
            exit(1);
        }

        /* ============================================================
         * PROCESS 3's execution block
         * Process 2 skips this entire if-block (its pid2 > 0)
         * ============================================================ */
        if (pid2 == 0) {

            printf("Process 3 (PID=%d): Started — forking Process 4...\n", getpid());

            /*
             * FORK #3: Process 3 creates Process 4
             *
             * After this fork():
             *   Process 3 receives: pid3 = Process 4's PID (positive)
             *   Process 4 receives: pid3 = 0
             *
             * Now all 4 processes exist simultaneously:
             * P1 (blocked), P2 (blocked), P3, P4
             *
             * This is the moment of MAXIMUM PARALLELISM —
             * all 4 processes are alive at the same time.
             */
            pid_t pid3 = fork();

            if (pid3 < 0) {
                perror("Fork 3 failed");
                exit(1);
            }

            /* ============================================================
             * PROCESS 4's execution block — the deepest worker
             * Process 3 skips this block (its pid3 > 0)
             * ============================================================ */
            if (pid3 == 0) {
                /*
                 * Process 4 is the LEAF process — it has no children.
                 * In a real parallel program, this is where the
                 * actual computational work would happen
                 * (e.g., processing a chunk of data, handling a request).
                 *
                 * sleep(1) simulates work being done.
                 */
                printf("Process 4 (PID=%d): Doing work...\n", getpid());
                sleep(1); // Simulate work (e.g., computation, I/O)
                printf("Process 4 (PID=%d): Work done — terminating\n", getpid());

                /*
                 * exit(0) here:
                 *   - Terminates Process 4
                 *   - Sends SIGCHLD signal to its parent (Process 3)
                 *   - Process 3's wait() call will now unblock
                 */
                exit(0);
            }

            /*
             * PROCESS 3 continues here (pid3 > 0, so it's not the child)
             *
             * Process 3 can do its own work HERE (before or after wait).
             * For this example it just waits, but in real parallel
             * programs, Process 3 could do independent work while
             * Process 4 runs simultaneously.
             *
             * wait(NULL) blocks Process 3 until Process 4 exits.
             * This ensures Process 3 doesn't terminate and become
             * a zombie before its child is done.
             */
            printf("Process 3 (PID=%d): Waiting for Process 4...\n", getpid());
            wait(NULL); // Block until Process 4 finishes

            printf("Process 3 (PID=%d): Process 4 finished — Process 3 terminating\n", getpid());
            exit(0); // Now Process 3 exits, unblocking Process 2's wait()
        }

        /*
         * PROCESS 2 continues here (pid2 > 0)
         *
         * Same idea — Process 2 waits for its direct child (Process 3).
         * Process 3 won't finish until Process 4 finishes first.
         * So the termination order is automatically enforced.
         */
        printf("Process 2 (PID=%d): Waiting for Process 3...\n", getpid());
        wait(NULL); // Block until Process 3 finishes

        printf("Process 2 (PID=%d): Process 3 finished — Process 2 terminating\n", getpid());
        exit(0); // Now Process 2 exits, unblocking Process 1's wait()
    }

    /*
     * PROCESS 1 (original parent) continues here (pid1 > 0)
     *
     * Process 1 only knows about Process 2 directly.
     * It doesn't need to know about Process 3 or 4 —
     * the chain handles that automatically.
     *
     * This is the key idea of HIERARCHICAL PROCESS MANAGEMENT:
     * each parent is only responsible for its direct child.
     */
    printf("Process 1 (PID=%d): Waiting for Process 2...\n", getpid());
    wait(NULL); // Block until Process 2 finishes

    /*
     * By the time we reach here, the ENTIRE chain has finished:
     *   Process 4 finished → unblocked Process 3
     *   Process 3 finished → unblocked Process 2
     *   Process 2 finished → unblocked Process 1 (here)
     */
    printf("Process 1 (PID=%d): All processes done — Program complete\n", getpid());

    return 0;
}