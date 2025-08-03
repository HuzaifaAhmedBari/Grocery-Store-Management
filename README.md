# 🛒 Grocery Store Management System (CLI-based)

A console-based Grocery Store Management System implemented in C. It features separate **Admin** and **Customer** panels with login systems, product inventory management, shopping cart functionality, and bill generation — all in a colorful, interactive command-line interface.

---

## 🔐 Login System

### Admin Panel
- **Username**: `Admin`
- **Password**: `ahmed123`
- Credentials are hardcoded and **cannot be changed**.
- Only a **single admin** login is supported.

### Customer Panel
- Customers can:
  - Create new accounts.
  - Log in with their own credentials.
  - Each customer maintains a separate shopping cart.

---

## 👨‍💼 Admin Functionalities

Admin can manage products stored in `products.txt`:

- ➕ **Add Product**
- 📝 **Update Product**
- ❌ **Remove Product**

The `products.txt` file maintains product inventory, including product names, quantities, and prices.

---

## 🧑‍💻 Customer Functionalities

Customers can manage their cart and generate bills:

- 🛒 **Add Product to Cart**
- 🧺 **Update Quantity in Cart** (only if the product is available in inventory)
- ❌ **Remove Product from Cart**
- 🧾 **Generate Bill**
  - Displays total cost.
  - Deducts purchased quantity from `products.txt`.

Each action includes colored terminal output for better CLI user experience.

---

## 📁 Files and Storage

- `products.txt`  
  Stores the current product inventory.
  
- `customers.txt` *(if implemented)*  
  Stores registered customer accounts.

- Cart data is handled in-memory during the session.

---

## 🎨 CLI Interface

- The system uses **colored text output** to differentiate:
  - Admin panel
  - Customer panel
  - Success/Error messages
  - Prompts and bill details

Colors are implemented using ANSI escape sequences for Linux/macOS, or `SetConsoleTextAttribute()` for Windows.

---

