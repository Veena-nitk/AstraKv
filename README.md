# AstraKV

**A Redis-inspired, persistent, thread-safe in-memory key-value store built from scratch in C++17.**

AstraKV is a lightweight database engine that implements core **data structures**, **operating systems**, and **database management systems (DBMS)** concepts end-to-end — hash table storage, LRU cache eviction, TTL-based key expiration, mutex-based concurrency control, and file-based persistence — without relying on any external database library.

---

## 🚀 Features

- **O(1) Key-Value Operations** — `SET`, `GET`, `DELETE`, `EXISTS` backed by a hash table (`std::unordered_map`)
- **LRU Cache Eviction** — custom Least Recently Used cache implemented with a hash map + doubly linked list hybrid for O(1) access and eviction
- **TTL (Time-To-Live) Expiration** — keys can be set to auto-expire, with lazy deletion on access
- **Persistence Layer** — custom file-based serialization/deserialization (`SAVE` / `LOAD`) for full state recovery across restarts
- **Thread-Safe Concurrency** — all operations are guarded using `std::mutex` and RAII-based `std::lock_guard` to prevent race conditions
- **Simple CLI / REPL Interface** — Redis-style command-line interaction loop

---

## 🧠 Core Concepts & Keywords

| Domain | Concepts Applied |
|---|---|
| **Data Structures & Algorithms** | Hash Tables, Doubly Linked Lists, LRU Cache, Time Complexity Analysis (O(1) operations) |
| **Operating Systems** | Multithreading, Mutex Synchronization, Race Condition Prevention, Critical Sections, RAII |
| **Database Management Systems** | Persistence, Serialization, Deserialization, Data Durability, Crash Recovery, Lazy Deletion, Key Expiration |
| **C++ / Systems Programming** | Object-Oriented Design, Encapsulation, STL Containers, File I/O, Modern C++ (C++17) |

**Tech stack:** `C++17` · `STL (unordered_map, list)` · `std::mutex` · `std::lock_guard` · `fstream` · `Multithreading` · `File I/O` · `CMake/g++`

---

## 📐 Architecture

```
                        AstraKV
                           │
        ┌──────────────────┼──────────────────┐
        │                  │                   │
        ▼                  ▼                   ▼
  Command Parser     Storage Engine       Persistence Layer
  (stringstream)    (unordered_map)         (SAVE / LOAD)
        │                  │
        │                  ▼
        │           LRU Cache Manager
        │        (hash map + linked list)
        │                  │
        │                  ▼
        │             TTL Manager
        │          (lazy expiration)
        │                  │
        └──────────► Thread Safety Layer
                      (mutex + lock_guard)
```

Every read/write operation flows through the mutex-guarded storage engine, which checks TTL expiration, updates LRU access order, and persists to disk on demand.

---

## 📦 Project Structure

```
AstraKV/
├── include/
│   └── Keyvaluestore.h        # Class declaration: storage, LRU, TTL, persistence, mutex
├── src/
│   ├── Keyvaluestore.cpp      # Core engine implementation
│   └── main.cpp                # CLI / REPL entry point
├── storage/
│   └── data.db                  # Persisted key-value data (generated at runtime)
└── README.md
```

---

## 🛠️ Getting Started

### Prerequisites
- A C++17-compatible compiler (`g++`, `clang++`)

### Build
```bash
mkdir -p storage
g++ -std=c++17 -Wall -Iinclude src/main.cpp src/Keyvaluestore.cpp -o astrakv
```

### Run
```bash
./astrakv
```

---

## ⌨️ Usage / Command Reference

| Command | Description |
|---|---|
| `SET key value` | Store a key-value pair |
| `SET key value TTL seconds` | Store a key-value pair with automatic expiration |
| `GET key` | Retrieve the value for a key |
| `DELETE key` | Remove a key |
| `EXISTS key` | Check whether a key exists |
| `SAVE` | Persist the current in-memory state to `storage/data.db` |
| `LOAD` | Restore state from `storage/data.db` |
| `EXIT` | Exit the CLI |

### Example Session
```
> SET name Veena
OK
> SET otp 1234 TTL 60
OK
> GET name
Veena
> SAVE
Saved to disk
> EXIT
Goodbye!

$ ./astrakv
> LOAD
Loaded from disk
> GET name
Veena
```

---

## ⚙️ Design Decisions

- **LRU eviction** uses a hash map (`unordered_map<string, list<string>::iterator>`) combined with a doubly linked list (`list<string>`) so that both lookup and eviction run in **O(1)** — the standard interview-grade LRU cache pattern.
- **TTL expiration is lazy**, not background-swept: expiry is checked only when a key is accessed (`GET`/`EXISTS`), avoiding the overhead of a dedicated cleanup thread while keeping memory usage bounded.
- **Thread safety** is implemented with a single global `std::mutex` guarding all state-mutating operations via RAII (`std::lock_guard`), ensuring no operation can leave the store in an inconsistent state under concurrent access.
- **Persistence format** is a simple pipe-delimited flat file (`key|value|expiry`) chosen for transparency and ease of debugging — a deliberate trade-off favoring clarity over binary efficiency, appropriate for a learning-focused systems project.

---

## 📊 Time Complexity

| Operation | Average Case |
|---|---|
| `SET` / `GET` / `DELETE` / `EXISTS` | O(1) |
| LRU touch / eviction | O(1) |
| `SAVE` / `LOAD` | O(n) |

---

## 🔭 Future Work

- Multi-threaded stress testing to empirically validate concurrent throughput
- Lock sharding (per key-range locks) to reduce contention under high concurrency
- Write-ahead logging (WAL) for stronger crash-consistency guarantees
- TCP-based server mode for multi-client access, similar to `redis-server`
- `INFO` command for runtime statistics (hit/miss ratio, memory usage, request counts)

---

## 📚 What This Project Demonstrates

Built as a systems-programming portfolio project applying **Data Structures & Algorithms**, **Operating Systems**, and **Database Internals** in a single, coherent C++ codebase — covering hash tables, LRU caching, mutex synchronization, and file-based persistence from first principles rather than relying on a library.

---

## 📄 License

This project is open-sourced for educational purposes.

## 👤 Author

**Veenaa S** — B.Tech Computer Science & Engineering, NITK Surathkal
[GitHub](https://github.com/Veena-nitk) · [LinkedIn](https://linkedin.com/in/veena-s-63b2b2344) · [LeetCode](https://leetcode.com/u/veena1005/)
