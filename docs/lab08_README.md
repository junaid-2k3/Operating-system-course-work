# Lab 08 Tasks - Compile and Run Guide

Use these commands in the same order as the lab tasks.

## Task 01: Parent-Child Communication using Shared Memory

Compile:
```bash
gcc task1_shm_parent_child.c -o task1
```

Run:
```bash
./task1
```

## Task 02: Local Chat System (Server/Client) using Message Queue

Compile:
```bash
gcc task2_server.c -o task2_server
gcc task2_client.c -o task2_client
```

Run (two terminals):

Terminal 1:
```bash
./task2_server
```

Terminal 2:
```bash
./task2_client
```

## Task 03: Two Programs using Shared Memory Handshake and Table

Compile:
```bash
gcc task3_program1.c -o task3_p1
gcc task3_program2.c -o task3_p2
```

Run (two terminals):

Terminal 1:
```bash
./task3_p1
```

Terminal 2:
```bash
./task3_p2
```

## Task 04: Fibonacci using Three Programs (A, B writers and C reader)

Compile:
```bash
gcc task4_A.c -o task4_A
gcc task4_B.c -o task4_B
gcc task4_C.c -o task4_C
```

Run in order:
```bash
./task4_A
./task4_B
./task4_C
```

When task4_C asks `Enter n (1-100):`, type any value from 1 to 100.
