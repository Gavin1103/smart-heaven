# Why Rust for Your Next Project?

**Engineering Future-Proof Robots — A shift from the C++ standard to safety and efficiency.**

Presenter: Rocco Reus — Embedded & Robotics Engineering

> Slides: [`assets/switching-to-rust-presentation.pptx`](assets/switching-to-rust-presentation.pptx)

This document holds the speaker notes and talking points for the 12-slide deck.

---

## Slide 1: Title — Why Rust for Your Next Project?

* **Hook:** "Engineering Future-Proof Robots."
* Frame the talk: this is about shifting away from the C++ default toward safety and efficiency.
* Audience: fellow Embedded & Robotics students.

## Slide 2: The Dilemma

* Hardware is evolving fast — drones, IoT nodes, autonomous robots.
* Yet we still rely on languages that allow 30-year-old mistakes. We build the future with fragile tools.
* Three recurring pain points:
  * **Segfaults** — memory errors that halt critical hardware mid-mission.
  * **Data Races** — concurrency bugs in complex multi-sensor stacks.
  * **Fragmented Toolchains** — fighting CMake and manual dependency management in C++.

## Slide 3: Safety Matters

* **Key stat:** Microsoft and Google report that ~**70% of security vulnerabilities** are memory safety issues [1].
* In robotics, a memory leak isn't just a crash — it's a physical hazard (a drone falling, an arm crashing into hardware).

## Slide 4: Rust's Safety Pillars

* **Ownership** — every value has a clear owner. No double-frees, no leaks.
* **Borrowing** — the compiler ensures references stay valid. No dangling pointers.
* **Fearless Concurrency** — data races are caught at compile-time, not in the field.
* Takeaway line: *"The compiler is your friend."*

## Slide 5: Modern Tooling — Cargo

* Side-by-side of the C++ workflow vs. the Rust (Cargo) workflow:
  * Write complex `CMakeLists.txt` → `cargo new robot_project`
  * Manually download header files → `cargo add driver_crate`
  * Fight the linker for hours → automatic dependency resolution
  * Manual version management → reproducible builds with `Cargo.lock`

## Slide 6: Embassy — Async on Metal

* Write concurrent, non-blocking code without the overhead of a traditional RTOS — **no "RTOS Tax."**
* Tasks are declared with `#[embassy_executor::task]` as plain `async fn`s.
* Benefits:
  * Zero-allocation state machines.
  * All tasks run on a single stack.
  * Automatic CPU sleep when idle (battery savings).

## Slide 7: Case Study — ESP32-S3

* **Semester Project 2024** — Xtensa dual-core implementation.
* Handled async sensor reads and Wi-Fi control using `embassy-esp32`.
* Quote: *"Once it compiled... it just worked. Flawless on the first try."*

## Slide 8: The Honest Truth

* **The Initial Pain:** setup for the ESP32-S3 is rough — Xtensa toolchains and custom configuration hurdles require grit.
* **The Solution:** the industry shift to **RISC-V** means native support is arriving. The pain is temporary.

## Slide 9: Performance — No Compromise

* Comparison framing: C++ vs. Rust vs. Python.
* **Zero-Cost Abstractions** — you only pay for what you use; high-level code compiles to tiny assembly.
* **No Garbage Collector** — no hidden pauses, deterministic timing for control loops.

## Slide 10: Concurrency — Mutex Management

* **C++ (risk of data race):** a shared `int` with nothing stopping you from forgetting the lock.
* **Rust (data encapsulation):** the data is inaccessible without acquiring the lock — the data and the lock are one (`Mutex<T>`).

## Slide 11: Conclusion — Try Rust for Your Next Project!

Tailored pitch per study track:

* **TI Students** — zero-overhead and hardware safety for bare-metal.
* **SE Students** — modern tooling and high-level async syntax.
* **Cyber Students** — eliminate memory vulnerabilities by default.

## Slide 12: Any Questions? — Feedback

* Open floor: ask about Embassy, the Borrow Checker, or the ESP32 setup.
* **Feedback QR code:** the slide includes a QR code linking to a Google Form. Ask the audience to scan it and submit feedback on the presentation before they leave.

---

## References & Data Points

1. **Google/Microsoft stat:** ~70% of CVEs are memory safety issues. Android's switch to memory-safe languages saw memory safety vulnerabilities drop from 76% to 24% over six years.
2. **Performance:** Rust runs at roughly 95–100% the speed of C++ while being memory safe; adoption has grown rapidly since 2021.
3. **Embassy:** eliminates the "RTOS Tax" by turning async tasks into zero-allocation state machines, with automatic CPU sleep when idle.
