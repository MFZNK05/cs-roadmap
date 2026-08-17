#!/usr/bin/env python3
"""MLFQ scheduler simulator. You implement simulate().

The exact scheduling rules live in README.md ("Part 1 spec"). The tests
diff stdout byte for byte against tests/expected/*.out, so follow the
event ordering exactly: unblocks, arrivals, boost, schedule.
"""
import argparse
import sys


class Job:
    def __init__(self, name, arrival, total_cpu, io_every, io_duration):
        self.name = name
        self.arrival = arrival
        self.total_cpu = total_cpu
        self.io_every = io_every
        self.io_duration = io_duration
        # simulation state
        self.cpu_done = 0
        self.level = 0
        self.first_run = None    # tick of first dispatch
        self.completion = None   # tick just after the last CPU tick


def load_jobs(path):
    jobs = []
    with open(path) as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            name, arrival, total_cpu, io_every, io_dur = line.split()
            jobs.append(Job(name, int(arrival), int(total_cpu),
                            int(io_every), int(io_dur)))
    return jobs


def print_report(jobs, gantt):
    print(f"GANTT {gantt}")
    for j in jobs:
        ta = j.completion - j.arrival
        resp = j.first_run - j.arrival
        print(f"JOB {j.name} arrival={j.arrival} completion={j.completion} "
              f"turnaround={ta} response={resp}")
    n = len(jobs)
    avg_ta = sum(j.completion - j.arrival for j in jobs) / n
    avg_resp = sum(j.first_run - j.arrival for j in jobs) / n
    print(f"AVG turnaround={avg_ta:.2f} response={avg_resp:.2f}")


def simulate(jobs, quanta, boost):
    """Run the MLFQ simulation. Return the Gantt string; fill in each
    job's first_run and completion fields as a side effect.

    State you probably want:
      queues   : one FIFO (collections.deque) per level, len(quanta) levels
      blocked  : list of jobs with a ready_time attribute (or (t, job) pairs)
      running  : current job or None
      qleft    : remaining quantum of the running job

    Per tick t (see README for the precise semantics):
      1. unblocks  -> tail of queue[job.level], alphabetical on ties
      2. arrivals  -> tail of queue[0], job-file order
      3. boost     -> if boost and t > 0 and t % boost == 0: everything
                      to level 0 (queued jobs by (old level, FIFO), the
                      running job preempted and appended last)
      4. schedule  -> demote on used-up quantum; preempt if a strictly
                      higher level has a waiter; dispatch head of the
                      highest non-empty queue with a fresh quantum
      run one tick -> gantt char, cpu_done += 1, qleft -= 1
      end of tick  -> completion first, then I/O block (blocking keeps
                      the level even if the quantum just hit 0)
    Idle tick: append '.' to the gantt.
    """
    raise NotImplementedError("simulate() is your job")


def main():
    ap = argparse.ArgumentParser(description="MLFQ scheduler simulator")
    ap.add_argument("--jobs", required=True, help="job file")
    ap.add_argument("--quanta", default="2,4,8",
                    help="per-level quanta, level 0 first (default 2,4,8)")
    ap.add_argument("--boost", type=int, default=0,
                    help="priority boost period in ticks, 0 = off")
    args = ap.parse_args()

    jobs = load_jobs(args.jobs)
    if not jobs:
        sys.exit("no jobs loaded")
    quanta = [int(q) for q in args.quanta.split(",")]

    gantt = simulate(jobs, quanta, args.boost)
    print_report(jobs, gantt)


if __name__ == "__main__":
    main()
