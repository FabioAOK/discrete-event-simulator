# Discrete Event Simulator — The Boys

![Language](https://img.shields.io/badge/Language-C99-00599C)
![Build](https://img.shields.io/badge/Build-GNU%20Make-333333)
![Type](https://img.shields.io/badge/Type-Academic%20Project-555555)

## Overview

A discrete event simulator developed in C as a final project for the Programming I (CI1001) course at the Federal University of Paraná (UFPR).

Inspired by the television series *The Boys*, the simulation models a fictional world where superheroes travel between bases, form teams, and complete missions according to their combined abilities.

The project focuses on abstract data types, dynamic memory allocation, modular programming, and event-driven simulation.

## Features

- Chronological event processing through a priority queue.
- FIFO waiting queues for superhero bases.
- Randomized hero attributes and abilities.
- Travel between geographically distributed bases.
- Mission assignment based on team abilities and distance.
- Mission rescheduling when no eligible team is available.
- Limited Compound V resources.
- Hero mortality and experience tracking.
- Detailed event logs and final simulation statistics.

## Simulation Parameters

| Parameter | Value |
|---|---:|
| Simulation duration | 525,600 minutes |
| Heroes | 50 |
| Bases | 10 |
| Missions | 5,256 |
| Distinct abilities | 10 |
| Compound V units | 30 |
| World dimensions | 20,000 × 20,000 meters |

## How It Works

The simulator maintains a global simulation clock and a Future Event List (FEL), implemented as a priority queue.

The simulation follows an event-driven execution cycle:

1. Retrieve the next scheduled event.
2. Advance the simulation clock to the event timestamp.
3. Process the event and update the world state.
4. Schedule new events when necessary.
5. Repeat until the simulation ends.

Events with identical timestamps are processed in FIFO order.

## Data Structures

| Data structure | Purpose |
|---|---|
| Priority queue | Chronological event scheduling |
| FIFO queue | Base waiting queues |
| Integer sets | Hero abilities and base occupancy |
| Structs | Representation of simulation entities |
| Arrays | Storage of heroes, bases, and missions |

## Project Structure

```text
.
├── theboys.c     # Simulation logic
├── fila.c        # FIFO queue implementation
├── fila.h        # FIFO queue interface
├── fprio.c       # Priority queue implementation
├── fprio.h       # Priority queue interface
├── conjunto.h    # Integer set interface
├── conjunto.o    # Provided integer set implementation
└── makefile      # Build automation
```

## Build and Run

### Requirements

- Linux environment compatible with the provided object file
- GCC
- GNU Make

### Compilation

```bash
make
```

### Execution

```bash
./theboys
```

To save the simulation output to a file:

```bash
./theboys > output.txt
```

To remove generated build files:

```bash
make clean
```

## Technical Skills

- C programming
- Abstract data types
- Linked lists
- Priority queues
- Dynamic memory management
- Modular software design
- Event-driven simulation
- Build automation

## Academic Context

- **Institution:** Federal University of Paraná (UFPR)
- **Degree:** B.Sc. in Computer Science
- **Course:** Programming I (CI1001)
- **Project:** The Boys — Final Programming Project

## Credits

**Implementation:** Fabio Karvat

The original academic project was conceived by professors Fabiano Silva, Luis Bona, and Marcos Castilho.

The integer set module was provided as part of the course materials.
