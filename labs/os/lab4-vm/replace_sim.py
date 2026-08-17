#!/usr/bin/env python3
"""Lab 4 Part B: page replacement simulator (skeleton).

Implement FIFO, LRU, Clock (second chance) and Optimal.

Usage:
    python3 replace_sim.py --algo fifo --frames 3 --refs "7 0 1 2 0 3 ..."

The LAST line of output must be exactly:  faults=N
You may print any per-step trace you like above it.

Clock variant (must match the README exactly):
  - hit: set the frame's ref bit to 1, hand does not move
  - fault: scan from the hand; ref==1 -> clear it, advance;
    ref==0 or empty slot -> evict, insert new page with ref=1,
    advance hand one past the inserted frame
"""

import argparse


def sim_fifo(refs, nframes):
    faults = 0
    frames = []  # oldest first
    for page in refs:
        # TODO: if page not resident, fault; evict frames[0] when full.
        raise NotImplementedError
    return faults


def sim_lru(refs, nframes):
    faults = 0
    # TODO: track recency; an ordered list or dict of last-use times both work.
    for page in refs:
        raise NotImplementedError
    return faults


def sim_clock(refs, nframes):
    faults = 0
    slots = [None] * nframes  # each slot: [page, refbit] or None
    hand = 0
    for page in refs:
        # TODO: implement the exact variant described above.
        raise NotImplementedError
    return faults


def sim_optimal(refs, nframes):
    faults = 0
    # TODO: on a fault with full frames, evict the resident page whose next
    # use is furthest in the future; never-used-again beats everything.
    # Ties: evict the lowest-numbered page (keeps output deterministic).
    for i, page in enumerate(refs):
        raise NotImplementedError
    return faults


ALGOS = {
    "fifo": sim_fifo,
    "lru": sim_lru,
    "clock": sim_clock,
    "optimal": sim_optimal,
}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--algo", required=True, choices=sorted(ALGOS))
    ap.add_argument("--frames", required=True, type=int)
    ap.add_argument("--refs", required=True,
                    help="space-separated page reference string")
    args = ap.parse_args()

    refs = [int(x) for x in args.refs.split()]
    faults = ALGOS[args.algo](refs, args.frames)
    print(f"faults={faults}")


if __name__ == "__main__":
    main()
