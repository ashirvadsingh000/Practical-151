# Cybersecurity & System Security Toolkit in C

A foundational collection of six C programs demonstrating core cybersecurity concepts—authentication, credential validation, persistent record management, file integrity monitoring, signature-based scanning, and behavioral anomaly detection.

---

## Project Objective

The objective of this project is to implement and demonstrate essential information security mechanisms using standard C libraries, covering:
- **Credential Security:** Evaluating password strength against complexity rules.
- **Authentication:** Verifying user identity before granting access.
- **Data & Access Management:** Storing, viewing, and searching structured user records in binary files.
- **Integrity Verification:** Detecting unauthorized file tampering using checksums.
- **Threat Detection:** Identifying suspicious patterns in text files (signature-based detection).
- **Behavioral Monitoring:** Detecting ransomware-like bulk file modifications using threshold-based anomaly analysis.

---

## Project Modules

| # | File Name | Module | Description |
| :- | :--- | :--- | :--- |
| 1 | `password.c` | **Password Strength Analyzer** | Checks password length, uppercase, lowercase, digits, and special characters to rate strength (`Weak`, `Moderate`, `Strong`). |
| 2 | `login.c` | **User Login System** | Authenticates a user against stored credentials (`admin` / `Admin@123`) using `struct` and `strcmp`. |
| 3 | `records.c` | **User Record Manager** | Menu-driven system to add, display, and search user profiles (ID, Name, Role) stored in a binary file (`users.dat`). |
| 4 | `integrity.c` | **File Integrity Monitor** | Computes an FNV-1a checksum for a target file, saves a baseline (`baseline.dat`), and alerts if the file is modified. |
| 5 | `scanner.c` | **File Signature Scanner** | Scans text files line-by-line for predefined suspicious strings (`SUSPICIOUS_TEST_STRING`, `UNKNOWN_EXECUTION_COMMAND`, `UNSAFE_TEST_PAYLOAD`). |
| 6 | `ransomware_sim.c` | **Ransomware Behaviour Simulator** | Simulates bulk file modification activity and triggers an alert if the modification rate reaches `>= 70%`. |
| 6b | `real_monitor.c` *(Optional)* | **Real Folder Activity Monitor** | Read-only scanner that checks real files in the current directory modified within the last 10 minutes. |

---

## Prerequisites

- **VS Code** (or any C IDE / terminal)
- **GCC Compiler** (MinGW on Windows, Xcode Command Line Tools on macOS, or `build-essential` on Linux)

Verify GCC is installed by running:
```bash
gcc --version
