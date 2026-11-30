// n8n Code node: turns the MySQL rows into one Telegram message
const lines = $input.all().map(i => `- ${i.json.name}: ${i.json.quantity} left (min ${i.json.min_stock})`);
return [{ json: { message: "Low stock alert:\n" + lines.join("\n") } }];
