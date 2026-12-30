# 🔐 Encrypted Password Manager (C Language)

A simple console-based Password Manager developed in **C** as a Programming Fundamentals semester project. It allows users to securely manage their website credentials using a master password and basic XOR encryption.

## 📌 Features

- **Master Password Login:** Protects access with a master password and a maximum of 3 login attempts.
- **Add Accounts:** Save website names, usernames, and passwords.
- **View Accounts:** Display all saved credentials.
- **Search Accounts:** Find credentials using a website name.
- **Update Accounts:** Modify existing usernames and passwords.
- **Delete Accounts:** Remove saved credentials.
- **Change Master Password:** Update the master password.
- **Random Password Generator:** Generate random passwords.
- **Password Strength Checker:** Check password strength based on length and character types.
- **File Handling:** Save account records between program sessions.
- **XOR Encryption:** Encrypt and decrypt stored account records.

## 🛠️ Technologies Used

- **Language:** C
- **Compiler:** GCC
- **Editor:** Code::Blocks / VS Code / Dev-C++
- **Concepts:** Structures, Arrays, Strings, Functions, Loops, Switch Statements, File Handling, and Encryption.

## 🚀 How to Run

1. Clone this repository:

   ```bash
   git clone https://github.com/LuciferEH/PasswordManager.git
   ```

2. Open the project folder.

3. Compile the program:

   ```bash
   gcc password_manager.c -o password_manager
   ```

4. Run the program:

   **Windows:**
   ```bash
   password_manager.exe
   ```

   **Linux:**
   ```bash
   ./password_manager
   ```

## 📁 Files Created

| File | Description |
|---|---|
| `password_manager.c` | Main C source code |
| `accounts.dat` | Stores encrypted account records |
| `master.txt` | Stores the master password |

These data files are created automatically when the program runs.

## 🎓 Learning Objectives

This project demonstrates the practical use of fundamental C programming concepts, including:

- Structures and arrays
- Functions and modular programming
- String manipulation
- Conditional statements and loops
- File handling
- Basic encryption and decryption
- Random number generation

## ⚠️ Security Disclaimer

This project uses a basic XOR cipher for educational purposes. It is **not suitable for storing real or sensitive passwords**. The master password is currently stored in a plain-text file.

Professional password managers use stronger encryption standards, such as AES, alongside secure key management.

## 🔮 Future Improvements

- Implement AES encryption.
- Improve master password security.
- Add a graphical user interface.
- Add password
