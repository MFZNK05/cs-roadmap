# LLD Lab: Machine Coding Reps

One rep every 2 weeks from week 10. 90 min timed. Working, running code, not diagrams. Language: whatever the interview target is (Java/C++/Python/Go), pick one and stay.

Existing material: `~/Documents/lld-parking-lot-tutorial.md` (rep 1 walkthrough), `~/Documents/lld-prep-assessment.md` (topic mastery checklist, work through alongside).

## Rep schedule

| # | Problem | Patterns that fit naturally |
|---|---|---|
| 1 | Parking lot | Strategy (pricing), Factory (vehicle/spot) |
| 2 | Splitwise | Strategy (split types), Observer (balance updates) |
| 3 | Rate limiter (token bucket + sliding window) | Strategy, Factory |
| 4 | Elevator system | State, Command, Observer |
| 5 | LRU cache (then LFU stretch) | none needed, data structure discipline |
| 6 | Snake and ladder OR chess | Factory, State |
| 7 | Logger framework | Chain of Responsibility, Singleton (discuss why avoid) |
| 8 | Vending machine | State |

## Per-rep protocol

1. 10 min: requirements list + core entities on paper.
2. 60 min: code. Compiling beats complete; cut scope, not correctness.
3. 20 min: driver/demo in main() proving flows work.
4. After: 15 min self-review against Ousterhout standards (deep modules? errors defined out of existence? interfaces simple, implementations deep?). Note verdict in rep dir.

## Done when (per rep)

- Runs and demonstrates 2-3 core flows
- Adding the most likely next requirement (new pricing rule, new vehicle type) touches 1-2 files, not 10
- Could explain every class's single reason to exist in one sentence
