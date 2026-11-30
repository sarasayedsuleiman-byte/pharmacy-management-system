# Pharmacy Analytics (Python + SQL)

A small Python script that connects to the pharmacy MySQL database (`pharmacy_db`, the same database used by the Smart Pharmacy Management System) and prints a stock and sales report.

## What it prints
- Total number of medicines (`medicines` table)
- Medicines with low stock: quantity is less than or equal to `min_stock`
- Top 5 best selling medicines: total `quantity_sold` per medicine from the `sales` table

## How it works
1. `mysql.connector` opens a connection to MySQL on localhost (port 3306).
2. A cursor runs three SQL queries: `COUNT(*)`, a `WHERE quantity <= min_stock` filter, and `SUM(...) GROUP BY ... ORDER BY ... DESC LIMIT 5`.
3. Python loops over the rows and prints them.
4. The cursor and connection are closed.

## Run it
```
py -m pip install mysql-connector-python
py analytics.py
```
MySQL (XAMPP) must be running and `pharmacy_db` must exist. If your MySQL user has a password, type it in `password=""` in the script.

## Tech
Python, MySQL, mysql-connector-python
