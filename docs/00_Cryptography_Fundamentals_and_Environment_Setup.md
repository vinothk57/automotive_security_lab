# Lab 0 – Environment Setup and Cryptographic Foundations

## Course

**Automotive Security Lab using Ubuntu 24.04 and Open Source Tools**

---

## Objective

The objective of this lab is to prepare the development environment for the remaining labs in this course. By the end of this exercise, you will:

- Install the required development tools.
- Create the project directory structure.
- Generate an RSA public/private key pair.
- Create a sample firmware image.
- Digitally sign the firmware.
- Verify the firmware signature.
- Observe how any modification invalidates the signature.

Although we are using a text file as firmware in this lab, the same cryptographic principles are used by automotive ECUs to implement Secure Boot.

---

# Background

One of the primary security goals in automotive systems is to ensure that only trusted software is executed.

Without Secure Boot, an attacker who gains access to an ECU could replace the firmware with malicious code.

Secure Boot prevents this by verifying a digital signature before the firmware is executed.

The verification process is based on asymmetric cryptography:

- Private Key → Used only for signing.
- Public Key → Used only for verification.

Only the owner of the private key can generate a valid signature.

---

# Lab Architecture

```
               Developer

          Private Key
               │
               ▼
      Sign firmware.bin
               │
               ▼
         firmware.sig
               │
        ----------------
               │
               ▼
         Bootloader
               │
     Verify using Public Key
               │
        Valid Signature?
          Yes        No
           │          │
        Execute    Reject
```

---

# Prerequisites

- Ubuntu 24.04
- Internet connection
- Basic Linux command-line knowledge

---

# Step 1 – Install Required Packages

```bash
sudo apt update

sudo apt install \
build-essential \
cmake \
git \
openssl \
libssl-dev \
gdb \
python3 \
python3-pip \
can-utils \
tree
```

---

### Package Description

| Package | Purpose |
|----------|----------|
| build-essential | GCC compiler, Make and development tools |
| cmake | Cross-platform build system |
| git | Version control |
| openssl | Cryptographic utilities |
| libssl-dev | OpenSSL development library |
| gdb | GNU debugger |
| python3 | Python interpreter |
| python3-pip | Python package manager |
| can-utils | SocketCAN utilities |
| tree | Displays directory hierarchy |

---

# Step 2 – Verify OpenSSL Installation

```bash
openssl version
```

---

# Step 3 – Create Project Directory

```bash
mkdir automotive-security-lab

cd automotive-security-lab
```

---

# Step 4 – Create Project Structure

```bash
mkdir \
bootloader \
firmware \
keys \
scripts \
certificates \
build \
docs
```

Verify

```bash
tree
```

---

# Step 5 – Generate RSA Private Key

```bash
openssl genpkey \
-algorithm RSA \
-pkeyopt rsa_keygen_bits:2048 \
-out keys/private.pem
```

## Command Breakdown

### genpkey

Generates a private key.

---

### -algorithm RSA

Selects RSA as the key algorithm.

Alternatives include

```
EC
Ed25519
DSA
```

---

### -pkeyopt

Supplies algorithm-specific options.

Here,

```
rsa_keygen_bits:2048
```

creates a 2048-bit RSA key.

Possible values

```
1024
2048
3072
4096
```

Larger keys provide stronger security but require more computation.

---

### -out

Specifies the output file.

---

# Step 6 – Generate Public Key

```bash
openssl rsa \
-pubout \
-in keys/private.pem \
-out keys/public.pem
```

## Command Breakdown

### rsa

Processes RSA keys.

---

### -pubout

Exports the public key.

---

### -in

Input file.

---

### -out

Output file.

---

# Step 7 – Create Firmware

```bash
echo "Hello Secure Boot!" > firmware/firmware.bin
```

---

# Step 8 – Generate Digital Signature

```bash
openssl dgst \
-sha256 \
-sign keys/private.pem \
-out firmware/firmware.sig \
firmware/firmware.bin
```

## Command Breakdown

### dgst

Computes message digests (hashes).

Supports

```
SHA1
SHA224
SHA256
SHA384
SHA512
```

---

### -sha256

Uses SHA-256 hashing.

---

### -sign

Signs the hash using the specified private key.

---

### -out

Stores the signature.

---

# Step 9 – Verify Signature

```bash
openssl dgst \
-sha256 \
-verify keys/public.pem \
-signature firmware/firmware.sig \
firmware/firmware.bin
```

## Explanation

### -verify

Uses the public key to verify the signature.

---

### -signature

Specifies the signature file.

---

Expected output

```
Verified OK
```

---

# Step 10 – Tamper Detection

Modify the firmware.

```bash
echo "Hacked!" >> firmware/firmware.bin
```

Run verification again.

Expected output

```
Verification failure
```

This demonstrates that even a one-byte modification changes the hash and invalidates the signature.

---

# Exercises

1. Generate a 4096-bit RSA key and compare the file size with the 2048-bit key.
2. Create three firmware files and sign each one.
3. Verify that signatures cannot be interchanged between firmware files.
4. Try verifying with an incorrect public key and observe the result.
5. Use `openssl dgst -sha512` instead of SHA-256 and compare the outputs.

---

# Troubleshooting

### "command not found"

Ensure the package is installed.

Example

```bash
sudo apt install openssl
```

---

### Verification failure

Possible causes

- Firmware modified after signing.
- Incorrect public key.
- Incorrect signature file.
- Signature generated using a different private key.

---

# Learning Outcome

After completing this lab, you should understand:

- The purpose of Secure Boot.
- Public and private key cryptography.
- RSA key generation.
- Digital signatures.
- Signature verification.
- Why firmware integrity is critical in automotive ECUs.

These concepts form the foundation for Secure Boot, Secure Flash, and Secure Onboard Communication (SecOC), which will be implemented in the following labs.
