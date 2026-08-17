# Distributed Labs: MIT 6.824

External labs, best in class, no point rebuilding them. This file = setup + order + survival rules.

## Setup

1. Install Go (labs need a recent version; check course page).
2. Course page: https://pdos.csail.mit.edu/6.824/ (current year). Lab handouts under "Schedule".
3. `git clone git://g.csail.mit.edu/6.824-golabs-<year>` (exact URL on lab 1 page).
4. Lectures if wanted: search YouTube "MIT 6.824 2020 Robert Morris playlist".

## Order (matches roadmap Phase 10)

| Lab | What | Prereq reading | Budget |
|---|---|---|---|
| Lab 1: MapReduce | coordinator + workers, fault tolerance via task re-execution | MapReduce paper (full) | 1 week |
| Lab 2: Raft | leader election, log replication, persistence, log compaction | Raft paper (full, twice), DDIA ch 9 | 3 weeks, THE lab |
| Lab 3: KV on Raft | linearizable KV service on top of own Raft | DDIA ch 9 linearizability section | 1-2 weeks, stretch if Raft overran |

## Survival rules (learned by everyone the hard way)

1. Read the paper before the code. For Raft: figure 2 is the spec, treat every sentence as a MUST.
2. Tests are designed to catch rare interleavings. One green run means nothing. Loop them:
   `for i in $(seq 50); do go test -run 2A -race || break; done`
3. `-race` always on.
4. Print-debug with a logging helper that tags server id + term; grep the interleavings. 6.824 TA guide "Debugging by Pretty Printing" is gold, search it.
5. Do not look at other people's Raft solutions when stuck; look at figure 2 again. It is always figure 2.
6. Locks: big lock per Raft peer first. Optimize never (tests do not require it).

## Done when

- Each lab's full test suite passes 50 consecutive runs with -race.
- Writeup per lab in this dir: what design, what bugs, what interleaving caused them (this is CV/interview material, the bugs ARE the stories).
