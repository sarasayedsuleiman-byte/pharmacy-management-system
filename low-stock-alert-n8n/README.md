# Low Stock Alert (n8n + MySQL + Telegram)

An n8n workflow that checks the pharmacy database every day and sends the list of low-stock medicines to Telegram, so the pharmacist knows what is running out without opening the program.

## Workflow (4 nodes)
1. **Schedule Trigger**: runs once a day (9:00).
2. **MySQL**: reads `pharmacy_db` and runs:
   `SELECT name, quantity, min_stock FROM medicines WHERE quantity <= min_stock;`
3. **Code (JavaScript)**: builds one message from all the rows. The code is in `code-node.js`.
4. **Telegram**: a bot made with BotFather sends the message to my chat.

Example message:
```
Low stock alert:
- Amoxicillin: 3 left (min 10)
```

## Run it
- XAMPP (MySQL) and n8n must be running.
- Create a Telegram bot with BotFather and add its token as an n8n credential.
- Use your own Telegram chat ID as the Chat ID (get it from @userinfobot).
- Add a MySQL credential for `pharmacy_db`.

## Tech
n8n, MySQL, JavaScript, Telegram Bot API
