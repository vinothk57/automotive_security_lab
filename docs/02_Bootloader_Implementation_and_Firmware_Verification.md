# Lab 02 – Bootloader Implementation and Firmware Verification

## Objective

In this lab, we implement a simple Secure Boot bootloader that:

- Loads a firmware image.
- Loads its digital signature.
- Loads the public key.
- Verifies the firmware signature using the OpenSSL C API.
- Simulates booting the firmware only if verification succeeds.

---

# Directory Structure

```
automotive-security-lab/
├── bootloader/
│   ├── CMakeLists.txt
│   ├── include/
│   │   └── bootloader.h
│   └── src/
│       ├── main.c
│       └── bootloader.c
├── firmware/
│   ├── firmware.bin
│   └── firmware.sig
├── keys/
│   └── public.pem
```

---

# Boot Flow

```
Power ON
   │
   ▼
Load Public Key
   │
Load Firmware
   │
Load Signature
   │
Verify Signature
   │
 ┌─PASS───FAIL─┐
 │             │
 ▼             ▼
Boot      Abort
```

---

# Build test bootloader

```bash
cd bootloader
mkdir build
cd build

cmake ..
make
```

---

# OpenSSL APIs

## PEM_read_PUBKEY()

Reads a PEM-encoded public key.

```c
PEM_read_PUBKEY(FILE *, ...);
```

Returns an `EVP_PKEY` object.

---

## EVP_MD_CTX_new()

Creates a digest context.

```c
EVP_MD_CTX_new();
```

Must be released using `EVP_MD_CTX_free()`.

---

## EVP_DigestVerifyInit()

Initializes signature verification.

```c
EVP_DigestVerifyInit(
    ctx,
    NULL,
    EVP_sha256(),
    NULL,
    key);
```

Arguments:

- Context
- Engine (unused)
- Hash algorithm
- Provider (unused)
- Public key

---

## EVP_DigestVerifyUpdate()

Feeds firmware data into the SHA-256 computation.

Can be called multiple times for streaming large firmware images.

---

## EVP_DigestVerifyFinal()

Verifies the supplied signature.

Returns

- 1 → Signature valid
- 0 → Signature invalid
- <0 → OpenSSL error

---

# Build

```bash
cd bootloader

mkdir build

cd build

cmake ..

make
```

---

# Execute

```bash
./bootloader
```

Expected output

```
=== Secure Boot Bootloader ===

Firmware verified.

Booting application...
```

---

# Tamper Test

Modify the firmware.

```bash
echo "Hacked!" >> ../../firmware/firmware.bin
```

Execute again.

Expected output

```
Firmware verification FAILED.
```

---

# Binary Inspection

Determine executable type.

```bash
file bootloader
```

Display ELF header.

```bash
readelf -h bootloader
```

Display section headers.

```bash
readelf -S bootloader
```

Display symbols.

```bash
nm bootloader
```

Disassemble executable.

```bash
objdump -d bootloader
```

Display printable strings.

```bash
strings bootloader
```

Display dynamic library dependencies.

```bash
ldd bootloader
```

Display executable size.

```bash
size bootloader
```

---

# Exercises

1. Sign a new firmware image and verify it.
2. Replace the signature with a random file and observe the result.
3. Replace the public key with another key and verify the failure.
4. Inspect the executable using `readelf`, `nm`, and `objdump`.
5. Identify the OpenSSL functions imported by the executable.

---

# Learning Outcome

After completing this lab, you should understand:

- Secure Boot verification flow
- OpenSSL signature verification APIs
- Building with OpenSSL and CMake
- Firmware authentication
- Basic firmware binary inspection using Linux development tools
