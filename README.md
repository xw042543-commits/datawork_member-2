# LedgerKV

LedgerKV is a small persistent key-value store written in C++20. It focuses on the parts of
storage software that are easy to overlook in a basic CRUD project: concurrent access, recovery
after restart, expiring records, data validation, and controlling the growth of an append-only log.

## What it demonstrates

- Thread-safe reads and writes with `std::shared_mutex`
- Write-ahead logging before in-memory updates
- Recovery from valid records after a truncated WAL tail
- FNV-1a checksums for detecting damaged records
- Optional TTL values and background expiration
- WAL compaction without losing the latest value for each key
- CMake, CTest, warning-enabled builds, GitHub Actions, and a repeatable benchmark

## Design

```text
CLI / application
       |
       v
  Store API ------ shared lock ------> in-memory hash index
       |
       +---------- exclusive lock ---> PUT / DELETE
                                          |
                                          v
                                  append and flush WAL
```

A mutation is appended to the WAL before the hash index changes. On startup, LedgerKV scans the
log and replays valid records. An incomplete final record is ignored because it can be left behind
if a process stops during a write. Complete records with an invalid header or checksum are reported
as corruption instead of being silently accepted.

Each WAL record contains:

```text
magic | operation | key size | value size | expiry | checksum | key | value
```

## Build

With CMake:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

On a machine without CMake:

```bash
make
make test
```

## Try the CLI

```bash
./build/ledgerkv demo.wal
```

Example session:

```text
> put user:42 Wang Xin
OK
> get user:42
Wang Xin
> putttl session:abc 5000 active
OK
> stats
keys=2 writes=2 deletes=0 expired=0 recovered=0
> compact
OK
```

## Tests and benchmark

The test executable covers normal CRUD operations, restart recovery, TTL expiration, compaction,
input validation, and concurrent writers.

```bash
make test
make benchmark
./build/ledgerkv_benchmark 8 5000
```

Benchmark numbers depend heavily on storage hardware because every write is flushed to the WAL.
The executable prints its workload and measured throughput so results can be compared honestly.

## Possible next steps

- Add a TCP line protocol and a small client
- Group multiple writes into a single durable batch
- Introduce snapshots for faster recovery of large datasets
- Compare one global lock with a sharded hash index
