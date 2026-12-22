*This project has been created as part of the 42 curriculum by \<rodcaeta>.*

# Codexion

## Description

Codexion is a concurrency simulation written in C with POSIX threads. Coders sit in a circular co-working hub and compete for USB dongles. Each coder needs two dongles to compile, then debugs and refactors before trying again.

The goal is to coordinate the threads without data races or deadlocks, while preventing burnout whenever the timing parameters allow it. The simulation ends when a coder burns out or when every coder has compiled the required number of times.

The project explores threads, mutexes, condition variables, priority queues (heap) and FIFO/EDF scheduling.

## Instructions

### Requirements

- A C compiler available as `cc`
- `make`
- POSIX threads (`pthread`)
- Valgrind (optional, for memory checking)

### Compilation

```bash
make          # build ./codexion
make clean    # remove object files
make fclean   # remove object files and the binary
make re       # rebuild from scratch
```

### Usage

```bash
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All arguments are mandatory and times are in milliseconds.

| Argument | Meaning |
|---|---|
| `number_of_coders` | Number of coders (and of dongles) |
| `time_to_burnout` | Maximum time since the start of the last compile (or of the simulation) before a coder burns out |
| `time_to_compile` | Compile duration, holding two dongles |
| `time_to_debug` | Debug duration |
| `time_to_refactor` | Refactor duration |
| `number_of_compiles_required` | Compiles each coder needs for the simulation to stop |
| `dongle_cooldown` | Time a released dongle stays unavailable |
| `scheduler` | `fifo` (first request served first) or `edf` (earliest burnout deadline first) |

Example:

```bash
./codexion 4 2000 200 200 200 3 50 fifo
```


## Blocking cases handled

- **Deadlock:** every coder takes the dongle with the lower ID first. This global order prevents circular wait, one of the Coffman conditions.
- **Starvation:** each dongle keeps its waiting coders in a priority queue (min-heap). `fifo` serves them in arrival order. `edf` serves the closest burnout deadline first, using arrival order as a tie-breaker. No policy can prevent burnout if the timing parameters are too tight.
- **Cooldown:** a released dongle stores the time it becomes available again, and the next coder waits for it with `pthread_cond_timedwait`.
- **Burnout detection:** a monitor thread checks all coders about every 0.5 ms.
- **Log serialization:** messages are printed while holding the simulation mutex, so lines do not mix and no state message appears after the simulation stops.
- **Single coder:** there is only one dongle, so the coder takes it and waits until it burns out.

## Thread synchronization mechanisms

- **`pthread_mutex`:** a mutex protects shared state. A thread locks it with `pthread_mutex_lock` before accessing that state and unlocks it with `pthread_mutex_unlock` when done. The simulation mutex protects simulation state and logging; each dongle also has a mutex to protect its occupied state, cooldown time and waiting queue.
- **`pthread_cond_wait`:** a condition variable lets a thread sleep until shared state may have changed, instead of repeatedly checking it. The waiting thread must hold the associated mutex; `pthread_cond_wait` atomically releases that mutex while the thread sleeps and locks it again before returning. The thread then checks the condition again while holding the mutex.
- **`pthread_cond_broadcast`:** broadcasts wake all threads waiting on that condition variable. Woken threads compete to reacquire the mutex and each rechecks whether it can proceed; waking does not guarantee that the condition is true for every thread. The simulation broadcasts when dongles are released and when it stops, so waiting coders can retry or exit.
- **Timed waits:** `pthread_cond_timedwait` works like `pthread_cond_wait`, but also wakes when its deadline is reached. It lets a coder sleep until a dongle's cooldown expires, then recheck availability.
- **Monitor and coders:** the monitor sets the stop flag under the simulation mutex, then broadcasts the condition variables so that waiting coders wake up and exit.

## Resources

### Threads

- [Multithreading in C (GeeksforGeeks)](https://www.geeksforgeeks.org/c/multithreading-in-c/)
- [POSIX threads in OS (GeeksforGeeks)](https://www.geeksforgeeks.org/operating-systems/posix-threads-in-os/)
- [Thread functions in C/C++ (GeeksforGeeks)](https://www.geeksforgeeks.org/c/thread-functions-in-c-c/)

### Dining philosophers problem

- [O que é o problema dos filósofos glutões? (Stack Overflow em Português)](https://pt.stackoverflow.com/questions/283375/o-que-%C3%A9-o-problema-dos-fil%C3%B3sofos-glut%C3%B5es)

### Deadlock

- [Deadlock lesson (Code Vault)](https://code-vault.net/lesson/yk00ihnexz:1609011623086)
- [Sistemas operacionais: o que é deadlock? (Oficina da Net)](https://www.oficinadanet.com.br/post/12786-sistemas-operacionais-o-que-e-deadlock)

### AI usage

AI was used to help me with C structure, with specific questions about threads, and with formatting this README.