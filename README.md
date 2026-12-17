# Codexion

A 42 systems-programming project in C that simulates concurrent coders competing for shared dongles. The central problem is coordinating resource acquisition, deadlines, and shutdown under contention.

## Design

- **Workers:** pthreads simulate compilation, debugging, and refactoring.
- **Scheduling:** a binary heap orders pending requests by FIFO or earliest deadline first (EDF), with tie-breaks.
- **Synchronization:** mutexes protect shared state; condition variables notify waiting workers of state changes.
- **Monitoring:** a supervisor checks burnout deadlines and completion, then requests a coordinated shutdown.
- **Memory:** a small allocation registry wraps standard malloc and provides bulk cleanup. This is not a general-purpose heap allocator.

```mermaid
flowchart LR
  W[Coder threads] --> R[Resource requests]
  R --> H[Priority heap FIFO / EDF]
  H --> D[Shared dongles]
  M[Supervisor] --> S[Stop flag + notifications]
  S --> W
  W --> J[Join and cleanup]
```

## Build and run

Requires a C compiler and POSIX pthreads.

```sh
make
./codexion 5 800 100 50 50 2 20 fifo
./codexion 5 800 100 50 50 2 20 edf
```

Arguments: number of coders, burnout deadline (ms), compile time (ms), debug time (ms), refactor time (ms), required compiles per coder, dongle cooldown (ms), and scheduler.

## Verification

```sh
make test
```

The smoke tests use Python 3's standard library and check FIFO, EDF, five workers completing two compile operations each, and rejection of an invalid scheduler. Each run is bounded by a timeout. These tests do not establish fairness, absence of every race, or performance under arbitrary contention.

On Linux with GNU-compatible linker wrapping and `timeout`, run
`sh tests/startup_failures.sh` to inject failures at all 17 mutex initialization
points in the five-worker setup and at the first thread creation. The test
checks failure status and cleanup without starting any workers.

## Source map

| File | Responsibility |
| --- | --- |
| `coders/starter.c`, `coder.c` | Worker startup, lifecycle, and join |
| `coders/dongle.c`, `dongle_helper.c` | Shared-resource coordination |
| `coders/heap.c`, `heap_utils.c` | Priority queue |
| `coders/monitor.c`, `state.c` | Deadline monitoring and stop state |
| `coders/ft_malloc.c`, `clean_all.c` | Allocation tracking and cleanup |
| `coders/parsing.c` | CLI argument validation |

Created as part of the 42 curriculum.
