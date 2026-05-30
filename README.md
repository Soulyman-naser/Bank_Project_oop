🏦 Bank Management System (C++)

A professional console-based banking management system built with C++ using Object-Oriented Programming (OOP) principles.

This project simulates a real-world banking environment where administrators and employees can manage clients, perform financial transactions, manage users, track transfers, and handle currency exchange operations through an interactive terminal interface.

---

✨ Features

👤 Client Management

The system provides complete client management functionality:

- Add new clients
- Update existing client information
- Delete clients
- Search for clients
- Display all clients
- Store client data locally using text files

---

💰 Transaction System

Supports core banking operations including:

- Deposit money
- Withdraw money
- Transfer money between accounts
- Display total balances
- Transaction validation and balance checking
- Transfer logging system

---

🔐 User Management & Authentication

The project includes a user management module with authentication support:

- User login system
- Add new users
- Delete users
- Update user information
- Find users
- Display all users
- Login register/history tracking

---

💱 Currency Exchange Module

Integrated currency exchange functionality:

- Display all currencies
- Search for currencies
- Currency conversion calculator
- Update currency exchange rates

---

📂 File Management

The project uses local text files as a lightweight database system.

Included Data Files

File| Description
"Clients.txt"| Stores clients information
"User.txt"| Stores system users
"Transfer.txt"| Stores transfer records
"UserRegister.txt"| Stores login history
"Currencies.txt"| Stores currencies and exchange rates

---

🧠 OOP Concepts Used

This project demonstrates strong usage of Object-Oriented Programming concepts:

- Encapsulation
- Abstraction
- Inheritance
- Modular Design
- Static Methods
- Classes & Objects
- File Handling
- Validation Utilities

---

🗂️ Project Structure

Bank_Project/
│
├── clsBankClient.h
├── clsUser.h
├── clsTransactionClient.h
├── clsCurrency.h
├── clsMainScreen.h
├── clsScreen.h
├── clsInputValidate.h
├── clsString.h
├── clsDate.h
├── clsUtil.h
│
├── Clients.txt
├── User.txt
├── Transfer.txt
├── UserRegister.txt
├── Currencies.txt
│
├── MainScreen.cpp
├── CurrencyMain.cpp
│
└── build/

---

🖥️ Main Modules

🏠 Main Menu

The main menu gives access to:

1. Client List
2. Add Client
3. Delete Client
4. Update Client
5. Find Client
6. Transactions
7. User Management
8. Login Register
9. Currency Exchange
10. Logout

---

💳 Transactions Menu

Available operations:

- Deposit
- Withdraw
- Transfer
- Show Total Balances

---

👨‍💼 User Management Menu

Available operations:

- List Users
- Add User
- Delete User
- Update User
- Find User

---

🛠️ Technologies Used

- Language: C++
- Paradigm: Object-Oriented Programming (OOP)
- Storage: Text Files
- Environment: Console Application

---

🚀 How to Run

Using Visual Studio

1. Open the project in Visual Studio.
2. Build the solution.
3. Run the project.

---

Using g++

g++ MainScreen.cpp -o BankSystem
./BankSystem

---

📸 System Highlights

✔ Real banking workflow simulation
✔ Clean modular architecture
✔ Reusable utility classes
✔ File-based persistent storage
✔ Authentication system
✔ Currency exchange functionality
✔ Transaction logging
✔ Validation handling

---

📚 Learning Outcomes

This project is excellent for practicing:

- Advanced C++
- Object-Oriented Design
- File Handling
- Console UI Development
- System Architecture
- Real-world business logic implementation

---

👨‍💻 Author

Developed as part of an Object-Oriented Programming and Banking System simulation project using C++.

---

⭐ Future Improvements

Potential future enhancements:

- Database integration (MySQL / PostgreSQL)
- GUI version using Qt or C#
- Online banking API integration
- Encryption & security improvements
- Multi-user concurrent support
- Advanced reporting system

---

📄 License

This project is open for learning and educational purposes.