# Versioned File System (C++)

An in-memory file system with Git-like version history, written in C++ on top of hand-built hash maps, a version tree and max-heaps. Every file keeps a tree of snapshots that you can roll back to and branch from, and the system can report the most recently modified files and the files with the most versions.

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![Build](https://img.shields.io/badge/build-g%2B%2B-lightgrey.svg)

## Overview

The program reads commands from standard input, one per line, and keeps all state in memory. Each file's history is a tree of versions. Editing a version that has been snapshotted creates a new child version. Editing a version that has not been snapshotted changes it in place. Rolling back to an older version and then editing it starts a new branch, so the history behaves like a commit tree rather than a linear undo stack.

The core data structures are written from scratch. They are two separate-chaining hash maps (one keyed by version ID, one by filename) and a binary max-heap. The only STL containers used are `vector` and `string`; heap entries are stored as `pair<string, long long>`.

## Features

- Create files, read the active version, append to it (`INSERT`) or replace it (`UPDATE`). Creating a file that already exists prints `File already exists!`.
- Snapshot the active version with a message, which freezes it so the next edit creates a new version.
- Roll back to the parent version, or jump directly to any version by ID.
- Print a file's snapshot history from the root to the active version.
- List the N most recently modified files, and the N files with the largest version trees.
- Report clear errors for unknown files, duplicate creates, invalid version IDs and unknown commands.

## How it works

### Data structures

| Structure | Implementation | Used for |
| --- | --- | --- |
| `TreeNode` | Version node: ID, content, message, created and snapshot timestamps, parent pointer, child list | One version of a file |
| `HashMap` | Separate chaining, `key % capacity`, doubles capacity above 0.75 load factor | Per-file map from version ID to `TreeNode*`, for O(1) average `ROLLBACK <id>` |
| `HashMapString` | Separate chaining, polynomial rolling hash (base 31), same resizing rule | Global map from filename to `File*` |
| `MaxHeap` | Array-backed binary heap of `(filename, key)` pairs | Two heaps: one keyed by last-modified time, one by version count |
| `File` | Root node, active-version pointer, version map, version count, last-modified time | One file |

### Version tree

Creating a file creates version 0 with empty content, already snapshotted with the message "Initial snapshot". Each version has a `snapshot_timestamp`, which is 0 until the version is snapshotted.

- **INSERT / UPDATE on a snapshotted version** create a new child with the next version ID, append or replace the content, and make the child active.
- **INSERT / UPDATE on an unsnapshotted version** modify the active version in place.
- **ROLLBACK** moves the active pointer, either to the parent or to any ID found through the version map. Nothing is deleted.
- **HISTORY** walks parent pointers from the active version to the root, keeps only snapshotted versions, and prints them oldest first.

The example session below produces this tree. Rolling back to version 1 and editing it creates version 3 as a sibling of version 2:

```
v0  "" (Initial snapshot)
└── v1  "Hello" (first draft)
    ├── v2  "Hello, world" (added greeting)
    └── v3  "Hello again" (alternate ending)   <- active
```

### Recent and biggest files

Each modifying command (`CREATE`, `INSERT`, `UPDATE`, `ROLLBACK`) refreshes the file's entries in both heaps. It finds the old entry by a linear scan, removes it by swapping with the last element and re-heapifying, then inserts the new key. `RECENT_FILES n` and `BIGGEST_TREES n` copy the heap and pop the top `n` entries, so the stored heaps are never disturbed by a query.

### Complexity

With F files and V versions in one file:

| Operation | Cost |
| --- | --- |
| Look up a file or a version by ID | O(1) average |
| `READ`, `SNAPSHOT` | O(1) average |
| `INSERT`, `UPDATE`, `ROLLBACK`, `CREATE` | O(1) average for the tree, plus O(F) for the heap refresh (linear search) |
| `HISTORY` | O(depth of the active version) |
| `RECENT_FILES n`, `BIGGEST_TREES n` | O(F + n log F) |

## Command reference

| Command | Effect |
| --- | --- |
| `CREATE <file>` | Create a file with snapshotted version 0. |
| `READ <file>` | Print the content of the active version. |
| `INSERT <file> <text>` | Append text to the active version, or to a new child version if it is snapshotted. |
| `UPDATE <file> <text>` | Replace the content, with the same versioning rule as `INSERT`. |
| `SNAPSHOT <file> <message>` | Mark the active version as a snapshot with a message. |
| `ROLLBACK <file> [id]` | Make version `id` active, or the parent version if no ID is given. |
| `HISTORY <file>` | List snapshots on the path from the root to the active version: ID, timestamp, message. |
| `RECENT_FILES <n>` | List the `n` most recently modified files as `name (last modified: <unix timestamp>)`. |
| `BIGGEST_TREES <n>` | List the `n` files with the most versions as `name (k versions)`. |
| `EXIT` | Quit. |

Text arguments are the rest of the line after the filename, with one leading space removed.

## Getting started

### Prerequisites

Any C++17 compiler, for example g++ 9 or later.

### Build and run

```bash
g++ -std=c++17 -O2 -o vfs long_assignment_1.cpp
./vfs                 # type commands interactively
./vfs < commands.txt  # or feed a script
```

### Example session

Input:

```
CREATE notes.txt
INSERT notes.txt Hello
SNAPSHOT notes.txt first draft
INSERT notes.txt , world
SNAPSHOT notes.txt added greeting
READ notes.txt
ROLLBACK notes.txt 1
UPDATE notes.txt Hello again
SNAPSHOT notes.txt alternate ending
READ notes.txt
HISTORY notes.txt
CREATE todo.txt
BIGGEST_TREES 2
ROLLBACK notes.txt 9
READ missing.txt
EXIT
```

Output:

```
Hello, world
Hello again
0 | Wed Dec 23 11:11:45 2026
 | Initial snapshot
1 | Wed Dec 23 11:11:45 2026
 | first draft
3 | Wed Dec 23 11:11:45 2026
 | alternate ending
notes.txt (4 versions)
todo.txt (1 versions)
Invalid version ID!
File not found!
```

`HISTORY` prints the timestamp with `ctime()`, which ends in a newline, so each entry's message appears on the following line. `RECENT_FILES` prints Unix timestamps, for example `notes.txt (last modified: 1798024680)`.

## Limitations

- All state is in memory and is lost on exit. There is no delete command.
- Timestamps have one-second resolution, so files modified in the same second tie in `RECENT_FILES`.
- `SNAPSHOT` updates a file's last-modified time but does not refresh its position in the recent-files heap.
- Version nodes and files are never freed. This is acceptable for a single-run command interpreter.

## Project structure

| File | Purpose |
| --- | --- |
| `long_assignment_1.cpp` | Entire program: hash maps, max-heap, version tree, `FileSystem` class and command loop. |

## Tech stack

C++17, with custom hash tables, an n-ary version tree and binary heaps.

## Author

Radhika Goel ([@coderadG](https://github.com/coderadG))
