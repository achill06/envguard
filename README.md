# envguard (Work in Progress)

**envguard** is a lightweight, developer-first Rust CLI tool designed to prevent hardcoded secrets from being committed, while enabling secure, zero-knowledge peer-to-peer syncing of `.env` files. 

No enterprise dashboards, no complex RBAC, no plaintext ever leaving your machine.

`*Note: This project is currently in active development.*`

## Core Features

### 1. Pre-commit Secret Scanning
Catches API keys and passwords before they enter version control.
* **Mechanic:** Utilizes Shannon entropy calculations to flag highly randomized strings, layered with Abstract Syntax Tree (AST) parsing to understand context (e.g., intentionally ignoring `DUMMY_HASH`).
* **Goal:** Zero exposed credentials with minimal false positives.

### 2. Zero-Knowledge E2EE Syncing
Replace sharing `.env` files over Slack with a single terminal command.
* **`envguard init`**: Generates local keypairs and a shareable Team Key.
* **`envguard push`**: Encrypts the `.env` locally using XSalsa20-Poly1305 (`libsodium`). Only ciphertext hits the backend.
* **`envguard pull --key <TEAM_KEY>`**: Downloads ciphertext and decrypts it locally.

## 🛠️ Tech Stack
* **Language:** Rust
* **Cryptography:** `libsodium` (XSalsa20-Poly1305 symmetric encryption)
* **CLI Framework:** `clap`
* **Backend API (Planned):** Go/Node.js with PostgreSQL

## Roadmap & Implementation Status
- [x] CLI Architecture and Command Skeleton (`clap` integration)
- [ ] Setup `libsodium` bindings and local key generation
- [ ] Implement Shannon entropy scanner logic
- [ ] Implement AST parsing for false-positive reduction
- [ ] Build backend API for ciphertext storage
- [ ] E2EE Push/Pull integration

## Usage (WIP)

```bash
# Scan for exposed secrets
envguard scan

# Initialize a new sync workspace
envguard init

# Push encrypted environment variables
envguard push

# Pull and decrypt environment variables
envguard pull --key ezk-f7x2-9qhm-3bnt
```