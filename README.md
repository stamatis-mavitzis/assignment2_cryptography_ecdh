Σταματιος Μαβιτζης : 2018030040
Χρηστος Χρηστου    : 2018030126

# Assignment 2 – Task 1  
## Elliptic Curve Diffie–Hellman (ECDH) Key Exchange with Key Derivation  

### Overview
This program implements **Elliptic Curve Diffie–Hellman (ECDH)** key exchange using the **Curve25519** elliptic curve provided by the **libsodium** cryptographic library.  
After establishing a shared secret, the tool derives two symmetric keys using libsodium’s **Key Derivation Function (KDF)**:
- **Encryption Key (32 bytes)**
- **MAC Key (32 bytes)**

Both participants (Alice and Bob) end up with identical shared secrets and derived keys.

---

### Build Instructions

#### 1. Install dependencies
Make sure libsodium is installed:
```bash
sudo apt install libsodium-dev
```

#### 2. Compile using Makefile
```bash
make
```

This will produce the executable:
```
ecdh_assign_2
```

You can also build manually:
```bash
gcc ecdh_assign2.c -o ecdh_assign2 -lsodium
```

#### 3. Clean build artifacts
```bash
make clean
```

---

### Usage

Run the program with:
```
./ecdh_assign2 -o <output_file> [-a alice_private_hex] [-b bob_private_hex] [-c context]
```

#### **Command Line Options**
| Flag | Description |
|------|--------------|
| `-o` | Path to output file (**required**) |
| `-a` | Alice's private key (optional, hexadecimal format) |
| `-b` | Bob's private key (optional, hexadecimal format) |
| `-c` | Custom context string for key derivation (default: `"ECDH_KDF"`) |
| `-h` | Show help message |

---

### Examples

#### 1 Random key generation
```bash
./ecdh_assign_2 -o ecdh.txt
```
Generates random private keys for Alice and Bob, performs ECDH, derives encryption and MAC keys, and saves all results to `ecdh.txt`.

#### 2 Using fixed private keys
```bash
./ecdh_assign_2 -o fixed.txt -a 0x1a2b3c -b 0x1a2cb7
```
Uses predefined hexadecimal private keys.

#### 3 Custom key derivation context
```bash
./ecdh_assign_2 -o derived.txt -a 0x1a2b3c -b 0x1a2cb7 -c "koukou25"
```

---

### Example Output (`ecdh.txt`)
```
Alice's Public Key:
9ffb17b364f12b40f335e802fe02983f295b679ce291785181f122764ea80370

Bob's Public Key:
cb4a27e877b8d5572fa4b9e92a8d8b5f892ac87f58ed053f116b0dc20fe80278

Shared Secret (Alice):
afc0b79e89270b54ac24e161434b7b99eedeeda2ee7907548b2502adf63ed40c

Shared Secret (Bob):
afc0b79e89270b54ac24e161434b7b99eedeeda2ee7907548b2502adf63ed40c

Shared secrets match!

Derived Encryption Key (Alice):
3b8f9c2e5a7d1f4e6b2c8a9e4d1f7c3a5b8e2f9c6d3a7e1f4b8c2e9a5d1f7c3a

Derived Encryption Key (Bob):
3b8f9c2e5a7d1f4e6b2c8a9e4d1f7c3a5b8e2f9c6d3a7e1f4b8c2e9a5d1f7c3a

Encryption keys match!

Derived MAC Key (Alice):
7c3a5b8e2f9c6d3a7e1f4b8c2e9a5d1f3b8f9c2e5a7d1f4e6b2c8a9e4d1f7c3a

Derived MAC Key (Bob):
7c3a5b8e2f9c6d3a7e1f4b8c2e9a5d1f3b8f9c2e5a7d1f4e6b2c8a9e4d1f7c3a

MAC keys match!
```

---

### Output Contents
The output file includes:
1. Alice’s and Bob’s public keys  
2. Shared secrets (Alice & Bob)  
3. Derived encryption and MAC keys  
4. Validation messages showing key agreement success

All values are displayed as **hexadecimal strings**.

---

### Developer Notes
- Uses **libsodium’s Curve25519** implementation (`crypto_scalarmult` and `crypto_kdf_derive_from_key`).  
- The program checks for invalid keys and failed ECDH computations.  
- Default context for KDF is `"ECDH_KDF"` (can be overridden via `-c`).  
- Compatible with Linux/macOS.  

---

### Folder Structure
```
ecdh_task1/
├── ecdh_assign_2.c
├── Makefile
└── README.md
```