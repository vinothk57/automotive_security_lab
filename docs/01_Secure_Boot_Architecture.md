# Lab 01 – Secure Boot Architecture

---

# Objective

The objective of this lab is to understand how an automotive ECU boots and how Secure Boot ensures that only trusted software is executed.

After completing this lab, you will be able to explain:

- The ECU boot sequence
- Boot ROM and Bootloader responsibilities
- Root of Trust (RoT)
- Chain of Trust
- Digital signature verification
- Public and private key usage
- Typical Secure Boot attack scenarios
- Mitigation techniques used in production ECUs

This lab is primarily theoretical and lays the foundation for the implementation labs that follow.

---

# Prerequisites

Before starting this lab, complete:

- Lab 00 – Cryptography Fundamentals and Environment Setup

You should already understand:

- SHA-256
- RSA
- Digital Signatures
- Public Key Cryptography

---

# Why Do We Need Secure Boot?

Every automotive ECU contains software (firmware) that controls critical vehicle functionality.

Examples include:

- Engine Control Unit (ECU)
- Brake Control Module
- Airbag Controller
- Battery Management System
- Infotainment System

When power is applied, the processor begins executing instructions.

Without verification, the processor cannot determine whether the firmware has been modified.

An attacker who replaces the firmware could execute arbitrary code.

Secure Boot prevents this by verifying the authenticity and integrity of firmware before execution.

---

# ECU Boot Process

A simplified automotive ECU startup sequence is shown below.

```
Power ON
    │
    ▼
CPU Reset
    │
    ▼
Boot ROM
    │
    ▼
Bootloader
    │
    ▼
Application Firmware
    │
    ▼
AUTOSAR Services
    │
    ▼
Vehicle Functions
```

Each stage verifies the next stage before transferring execution.

---

# Boot ROM

Boot ROM is the first software executed after reset.

Characteristics:

- Permanently programmed into the microcontroller
- Cannot normally be modified
- Starts automatically after reset
- Forms the Root of Trust
- May verify the bootloader before execution

Because Boot ROM cannot be modified by software, it becomes the first trusted component.

---

# Bootloader

The bootloader is stored in flash memory.

Typical responsibilities include:

- Initialize clocks
- Configure memory
- Initialize peripherals
- Configure watchdog
- Verify firmware signature
- Load firmware
- Transfer execution to the application

Unlike Boot ROM, the bootloader may be updated through a secure firmware update process.

---

# Root of Trust (RoT)

The Root of Trust is the first component that is inherently trusted.

A simplified Root of Trust looks like this:

```
Root of Trust
      │
      ▼
Boot ROM
      │
Verifies
      ▼
Bootloader
      │
Verifies
      ▼
Application
```

If the Root of Trust is compromised, every component that follows can also be compromised.

---

# Chain of Trust

The Chain of Trust ensures that every software component verifies the next component before execution.

```
Boot ROM
     │
     ▼
Bootloader
     │
     ▼
Application
     │
     ▼
Configuration
```

Each verification extends the trust established by the previous stage.

---

# Digital Signature Verification

During software development, the firmware is digitally signed.

```
Firmware
     │
SHA-256 Hash
     │
Private Key
     │
Generate Signature
```

Inside the ECU:

```
Firmware
     │
SHA-256 Hash
     │
Public Key
     │
Verify Signature
```

Only the holder of the private key can create a valid signature.

Anyone possessing the public key can verify the signature.

---

# Why Not Store Only a Hash?

Suppose the ECU stores:

```
Firmware
Expected SHA-256 Hash
```

During boot:

```
Calculate Hash
Compare
Boot
```

This approach has a weakness.

If an attacker replaces both:

- Firmware
- Stored hash

the verification still succeeds.

A digital signature cannot be forged without the private key.

Therefore Secure Boot uses digital signatures instead of hash comparison alone.

---

# Storage of Cryptographic Keys

| Key | Location | Secret |
|------|----------|--------|
| Private Key | Secure build server / HSM | Yes |
| Public Key | Boot ROM / Bootloader | No |

The private key should never be distributed with the firmware.

---

# Typical Secure Boot Sequence

```
Power ON
      │
      ▼
CPU Reset
      │
      ▼
Boot ROM
      │
Verify Bootloader
      │
      ▼
Bootloader
      │
Verify Firmware
      │
      ▼
Application Starts
```

If verification fails, execution must stop.

---

# Attack Scenarios and Mitigations

## Attack 1 – Firmware Replacement

### Description

An attacker replaces the original firmware with malicious firmware.

```
Original Firmware
        │
        ▼
Attacker Replaces Firmware
        │
        ▼
Modified Firmware Boots
```

### Risks

- Execute arbitrary code
- Disable safety mechanisms
- Leak sensitive data
- Permanently compromise the ECU

### Mitigation

- Digital signature verification
- Secure Boot
- Trusted public key
- Chain of Trust

---

## Attack 2 – Firmware Modification

### Description

Instead of replacing the firmware entirely, an attacker modifies a few bytes.

Examples:

- Disable authentication
- Skip safety checks
- Patch security routines

### Risks

Small changes may significantly alter ECU behavior while appearing difficult to detect without integrity checks.

### Mitigation

- SHA-256 integrity verification
- Digital signatures
- Reject execution if verification fails

---

## Attack 3 – Rollback Attack

### Description

An attacker installs an older firmware version that contains known vulnerabilities.

```
Version 5
      │
Replace with
      ▼
Version 2
```

The firmware is still signed and authentic but no longer secure.

### Mitigation

- Secure version counters
- Anti-rollback protection
- Monotonic firmware version numbers
- Secure Flash validation

---

## Attack 4 – Bootloader Replacement

### Description

An attacker replaces the bootloader with one that skips signature verification.

### Risks

The modified bootloader can execute arbitrary firmware.

### Mitigation

- Boot ROM verifies the bootloader
- Immutable Root of Trust
- Signed bootloader image
- Hardware-enforced verification

---

## Attack 5 – Public Key Replacement

### Description

An attacker replaces the stored public key with their own key.

The attacker can now sign malicious firmware using the matching private key.

### Mitigation

- Store the public key in Boot ROM
- Protect public keys using hardware security mechanisms
- Secure provisioning during manufacturing

---

## Attack 6 – Private Key Theft

### Description

An attacker steals the manufacturer's private signing key.

### Risks

The attacker can generate valid firmware signatures.

### Mitigation

- Hardware Security Modules (HSMs)
- Offline signing infrastructure
- Restricted access controls
- Key rotation procedures
- Certificate revocation

---

## Attack 7 – Flash Memory Tampering

### Description

An attacker directly modifies flash memory using physical access.

### Mitigation

- Secure Boot verification
- Secure Flash
- Flash integrity verification
- Physical tamper protection

---

## Attack 8 – Debug Interface Abuse

### Description

An attacker uses JTAG, SWD, UART, or another debug interface to modify firmware or inspect memory.

### Mitigation

- Disable debug interfaces in production
- Password-protected debug access
- Secure debug authentication
- Device lifecycle management

---

## Attack 9 – Fault Injection

### Description

The attacker intentionally introduces voltage, clock, electromagnetic, or laser faults to bypass security checks.

### Mitigation

- Redundant signature verification
- Voltage monitoring
- Clock monitoring
- Fault detection hardware
- Secure state transitions

---

## Attack 10 – Side-Channel Attack

### Description

The attacker attempts to recover secret keys by observing:

- Power consumption
- Electromagnetic emissions
- Timing information

### Mitigation

- Hardware Security Modules
- Constant-time cryptographic implementations
- Random masking techniques
- Noise generation
- Shielded hardware

---

# Secure Boot vs Secure Flash

| Secure Boot | Secure Flash |
|--------------|--------------|
| Executes during every startup | Executes during firmware update |
| Verifies firmware before execution | Verifies firmware before programming |
| Prevents execution of modified firmware | Prevents installation of modified firmware |
| Protects runtime startup | Protects update process |

---

# Summary

After completing this lab, you should understand:

- Why Secure Boot is required
- The ECU startup sequence
- The responsibilities of Boot ROM
- The responsibilities of the Bootloader
- The concept of Root of Trust
- How the Chain of Trust is established
- Why digital signatures are preferred over simple hashes
- Common Secure Boot attack scenarios
- Typical mitigation techniques used in production automotive ECUs

The next lab will implement a simple Secure Boot bootloader in C that verifies a digitally signed firmware image before allowing it to execute.
