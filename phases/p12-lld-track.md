# Phase 12: LLD Parallel Track (whole run, 30-45 min/day)

**Goal:** class-level design + clean code habits + machine coding speed. Runs alongside both passes, never blocks them.

## Books

| Have? | Book | Use |
|---|---|---|
| GET | Ousterhout, A Philosophy of Software Design | weeks 1-5, primary. Short, ~170 pages. Better than Clean Code for design thinking: deep modules, information hiding, complexity as the enemy |
| no, skim only | Martin, Clean Code | ch 1-10 once (naming, functions, comments). Take rules, ignore dogma |
| free | refactoring.guru/design-patterns | patterns weeks 5-12 |
| yes (docs) | `~/Documents/lld-prep-assessment.md` | mastery checklist, section by section |
| yes (doc) | `~/Documents/lld-parking-lot-tutorial.md` | first machine coding rep |

## Schedule

Weeks 1-5: Philosophy of Software Design, ~1 chapter/day. Apply immediately: every lab from `labs/` gets judged by its standards (deep modules, define errors out of existence).

Weeks 5-12: patterns via refactoring.guru + assessment doc sections. Priority patterns: Strategy, Factory, Observer, Builder, Decorator, Singleton (and why to avoid), Adapter, State, Command. Rule: implement each INSIDE a roadmap lab where it fits naturally (e.g. Strategy for allocator fit policy, Observer in chat server, State for TCP connection states), not as toy zoo examples.

Week 10 onward: machine coding rep every 2 weeks, 90 min timed, working code not just diagrams. Order in `labs/lld/README.md`:
1. Parking lot (tutorial doc exists)
2. Splitwise
3. Rate limiter (token bucket + sliding window)
4. Elevator system
5. LRU cache (then LFU stretch)
6. Snake and ladder / chess (pick one)
7. Logger framework
8. Vending machine

Clean Code skim: any 2 weeks in pass 2, low intensity.

## Done when

- [ ] Ousterhout finished, can name its 5 core ideas from memory
- [ ] Assessment doc all sections green
- [ ] 8 machine coding reps done, each within 90 min, each compiling and running
- [ ] Can explain SOLID with one real example each from OWN lab code, not textbook examples
