import mysql.connector

# Connect to the pharmacy database (XAMPP MySQL, default settings).
# If your MySQL has a password, type it in password="" below.
conn = mysql.connector.connect(host="localhost", port=3306, user="root", password="", database="pharmacy_db")
cur = conn.cursor()

# 1. How many medicines are in the system
cur.execute("SELECT COUNT(*) FROM medicines")
print("Total medicines:", cur.fetchone()[0])

# 2. Medicines whose quantity is at or below their minimum stock
cur.execute("SELECT name, quantity FROM medicines WHERE quantity <= min_stock")
print("Low stock:")
for name, qty in cur.fetchall():
    print(" -", name, qty)

# 3. Top 5 best selling medicines (sum of quantity sold, biggest first)
cur.execute("SELECT medicine_name, SUM(quantity_sold) AS total FROM sales GROUP BY medicine_name ORDER BY total DESC LIMIT 5")
print("Top sellers:")
for name, total in cur.fetchall():
    print(" -", name, total)

cur.close()
conn.close()
