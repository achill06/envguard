# envguard (Work in Progress)

**envguard** is a lightweight, developer-first CLI tool designed to prevent hardcoded secrets from being committed, while enabling secure, zero-knowledge peer-to-peer syncing of `.env` files.

No enterprise dashboards, no complex RBAC, no plaintext ever leaving your machine.

*Note: This project is currently in active development.*

## Core Features

### 1. Pre-commit Secret Scanning
Catches API keys and passwords before they enter version control.
* **Mechanic:** Utilizes Shannon entropy calculations to flag highly randomized strings, layered with context-aware filtering (e.g., intentionally ignoring `DUMMY_HASH`). AST-based parsing is planned to further cut false positives.
* **Goal:** Zero exposed credentials with minimal false positives.

### 2. Zero-Knowledge E2EE Syncing
Replace sharing `.env` files over Slack with a single terminal command.
* **`envguard init`**: Generates local keypairs and a shareable Team Key.
* **`envguard push`**: Encrypts the `.env` locally using XSalsa20-Poly1305 (`libsodium`). Only ciphertext hits the backend.
* **`envguard pull --key <TEAM_KEY>`**: Downloads ciphertext and decrypts it locally.

## 🛠️ Tech Stack
* **Language:** C++17
* **Build:** GNU Make
* **Cryptography (planned):** `libsodium` (XSalsa20-Poly1305 symmetric encryption)
* **CLI Parsing:** hand-rolled (no external dependency for now)
* **Backend API (Planned):** Go/Node.js with PostgreSQL

## Roadmap & Implementation Status
- [x] CLI architecture and command skeleton
- [x] Shannon entropy scanner logic
- [x] Placeholder/dummy-value filtering (regex-based first pass)
- [ ] AST-aware parsing for further false-positive reduction
- [ ] Setup `libsodium` bindings and local key generation
- [ ] Build backend API for ciphertext storage
- [ ] E2EE push/pull integration

## Build

```bash
make          # builds ./envguard
make install  # installs to /usr/local/bin
make clean
```

## Usage (WIP)

```bash
# Scan for exposed secrets (defaults to current directory)
envguard scan [path]

# Initialize a new sync workspace
envguard init

# Push encrypted environment variables
envguard push

# Pull and decrypt environment variables
envguard pull --key ezk-f7x2-9qhm-3bnt
```

## Project Layout

```
.
├── Makefile
├── README.md
└── src
    ├── commands.hpp   # command function declarations
    ├── entropy.hpp    # Shannon entropy calculation
    ├── main.cpp       # CLI entry point / dispatch
    ├── scan.cpp       # secret scanning implementation
    └── sync.cpp       # init/push/pull (stubs, pending libsodium)
```
