# Pharmacy Projects

Projects built around one MySQL database, `pharmacy_db`, from my Smart Pharmacy Management System.

## Smart Pharmacy Management System (C++ / Windows Forms + MySQL)
Desktop app for a pharmacy: login and registration with hashed passwords (SHA-256 with a random salt), user management with roles, medicine and batch inventory, purchase orders, and a dashboard with reports. The form code is in `smart-pharmacy-cpp/` (`MyForm.h`, `Dashboard.h`, `ManageUsers.h`, `PurchaseOrder.h`).

Note: this folder has only the form header files. The .cpp files and the Visual Studio project files are not uploaded yet, so the project cannot be built from this repo alone.

## Pharmacy Analytics (Python + SQL)
`pharmacy-analytics/`: Python script that reads the database and prints the number of medicines, the low-stock list and the top 5 sellers.

## Low Stock Alert (n8n + MySQL + Telegram)
`low-stock-alert-n8n/`: n8n workflow that sends the low-stock list to Telegram every day.

## Database note
The code connects with the local default MySQL account (`root`, no password, `localhost`). This is for local development only. Set your own database user and password before using it anywhere else.
