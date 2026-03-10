# Concurrency Bug Diagnosis & Stability Case Study (C++)

## Overview

This project demonstrates the diagnosis and resolution of common concurrency issues in C++ systems, including:

- Data races
- Non‑deterministic behavior
- Synchronization overhead trade‑offs
- Deadlocks due to inconsistent lock ordering

The goal was to simulate real‑world production failures and resolve them using proper debugging methodology and synchronization strategies.

---

## 1️⃣ Case 1 — Data Race Under High Concurrency

### Problem

A shared counter is incremented concurrently across multiple threads without synchronization:

```cpp
shared_counter++;
```

Under heavy load (8 threads × 1 000 000 increments), results become inconsistent.

### Observed Behavior

- **Expected:** `8000000`
- **Actual:** unpredictable (lower than expected)

The issue manifests as non‑deterministic data corruption.

### Root Cause

`shared_counter++` is not atomic. It expands to:

1. Load  
2. Increment  
3. Store

Multiple threads interleave these steps, causing lost updates.

### Tool‑Based Diagnosis

Compiled with `-fsanitize=thread`. ThreadSanitizer reported:

```
WARNING: ThreadSanitizer: data race
```

This confirmed unsynchronized concurrent writes to shared memory.

### 2️⃣ Fix Strategy Comparison

| Version       | Correct | Performance | Notes                          |
|---------------|:-------:|:-----------:|--------------------------------|
| No Sync       | ❌      | Fast        | Data corruption                |
| `std::mutex`  | ✅      | Slower      | High contention                |
| `std::atomic` | ✅      | Fast        | Scales well                    |

#### Fix A — Mutex Protection

```cpp
std::lock_guard<std::mutex> lock(counter_mutex);
shared_counter++;
```

- **Pros:** Simple, correct  
- **Cons:** Severe contention under heavy increments

#### Fix B — Atomic Operation

```cpp
shared_counter.fetch_add(1, std::memory_order_relaxed);
```

- **Pros:** Lock‑free, scales significantly better, correct  
- **Cons:** Limited to atomic‑friendly operations

> **Performance observation:**  
> Under heavy concurrency, mutexes serialize access; atomics achieve significantly better scalability.  
> Correctness must always precede performance.

---

## 3️⃣ Case 2 — Deadlock Scenario

### Problem

Two threads acquire two mutexes in different order:

**Thread 1:**
```cpp
lock(m1);
lock(m2);
```
**Thread 2:**
```cpp
lock(m2);
lock(m1);
```

**Result:** Circular wait → program hangs (no crash, just freeze).

This is significantly harder to debug in production systems.

### Root Cause

Violation of consistent lock acquisition ordering. All four Coffman deadlock conditions were met:

- Mutual exclusion
- Hold and wait
- No preemption
- Circular wait

### Fix Strategy

Use `std::scoped_lock`:
```cpp
std::scoped_lock lock(m1, m2);
```
- Ensures consistent lock acquisition
- Avoids deadlock
- Safer multi‑mutex locking

---

## Engineering Lessons Learned

- Data races often appear correct under light testing.
- Non‑determinism is a key debugging signal.
- Tooling (ThreadSanitizer) drastically reduces diagnosis time.
- Lock‑ordering discipline prevents catastrophic deadlocks.
- Atomic operations are superior for simple shared counters.
- Mutexes are safer but introduce contention.

### Real‑World Relevance

These patterns frequently appear in:

- High‑performance backend systems
- Embedded multi‑threaded services
- Financial trading engines
- Game engines
- Distributed service coordination layers

Understanding both correctness and performance trade‑offs is critical in production‑grade C++ systems.

---

## Build Instructions

```bash
mkdir build
cd build
cmake ..
make
```