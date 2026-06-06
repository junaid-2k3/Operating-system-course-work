# Lab 7 IPC Submission

## Task 1 - Unnamed Pipe: Basic Message Passing
Source code: task1_unnamed_pipe_basic.c

Compile command:
```bash
gcc task1_unnamed_pipe_basic.c -o task1
```

Run command:
```bash
./task1
```

Terminal screenshot: task1_screenshot.svg

## Task 2 - Unnamed Pipe: Two-Pipe Calculator
Source code: task2_two_pipe_calculator.c

Compile command:
```bash
gcc task2_two_pipe_calculator.c -o task2
```

Run command:
```bash
./task2
```

Terminal screenshot: task2_screenshot.svg

## Task 3 - Shell Pipe Simulation
Source code: task3_shell_pipe_simulation.c

Compile command:
```bash
gcc task3_shell_pipe_simulation.c -o task3
```

Run command:
```bash
./task3
```

Terminal screenshot: task3_screenshot.svg

## Task 4 - Named Pipe: Chat Application
Source code:
- task4_sender.c
- task4_receiver.c

Compile commands:
```bash
gcc task4_sender.c -o sender
gcc task4_receiver.c -o receiver
```

Run commands (two terminals):
```bash
# Terminal A
./receiver

# Terminal B
./sender
```

Terminal screenshot: task4_screenshot.svg

## Task 5 - Bonus: Broadcast with Multiple Readers
Source code:
- task5_writer.c
- task5_reader1.c
- task5_reader2.c

Compile commands:
```bash
gcc task5_writer.c -o writer
gcc task5_reader1.c -o reader1
gcc task5_reader2.c -o reader2
```

Run commands (three terminals):
```bash
# Terminal A
./reader1

# Terminal B
./reader2

# Terminal C
./writer
```

Terminal screenshot: task5_screenshot.svg

One-paragraph explanation:
When two readers open the same FIFO, the kernel does not duplicate each message to both readers. A FIFO is a queue, so each read removes data from that queue and the next available reader gets the next chunk. In practice this means messages are split between readers based on scheduling and timing. In the screenshot, reader1 got messages 1, 3, and 5 while reader2 got messages 2, 4, and quit. This behavior is first-come-first-served consumption, not broadcast delivery.
