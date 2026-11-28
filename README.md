# Group 08 Furniture Store Management System

A menu-driven C++17 project for managing furniture inventory, customer accounts, and orders. Team deadline is **Sunday, 6 December 2026**.

| Folder | Scope |
| --- | --- |
| [src/](src/) | One folder per team assignment, plus the shared menu |
| [data/](data/) | Starter records for products, customers, administrators, and orders |
| [include/store/](include/store/) | Shared project headers |

## Team ownership

| Member | Folder | Scope |
| --- | --- | --- |
| Kenzy | [inventory/](src/inventory/) | Add, edit, retire, and display furniture. Validate length, width, and height. Customers see active products in stock. Admins see all active products. Keep retired records for past orders and returns. |
| Ali | [accounts/](src/accounts/) | Register customers with unique usernames, authenticate customers and admins, and clear the session on logout. |
| Youssef | [purchases/](src/purchases/) | Check stock before purchasing, deduct stock, and save the order. Store the product name and unit price at purchase so receipts survive catalog edits. Show each customer their own purchases. |
| Malek | [returns/](src/returns/) | Verify the customer owns the order. Cap returns at the purchased quantity minus earlier returns, restore stock, and save the updated return total. |
| Amira | [delivery-and-reports/](src/delivery-and-reports/) | Let admins set delivery status and customers view the status of their own orders. Report active products strictly below a stock threshold and count orders for a valid customer, including orders with returns. |

Work in your assigned folder on a separate branch. Verify your part before connecting it to the shared menu in [menu-integration/](src/menu-integration/). Kenzy owns product storage, Ali owns account storage, and Youssef owns order storage. Purchases and returns update both inventory and orders. If either save fails, restore the prior values and report the failure.

## Data files

Use four singly linked lists, one per file. Load the lists before opening the menu. Each file contains one UTF-8 record per line, with pipe-separated fields and no header.

| File | Fields in order |
| --- | --- |
| [products.txt](data/products.txt) | id, name, pricePiastres, stock, lengthCm, widthCm, heightCm, active |
| [customers.txt](data/customers.txt) | id, name, username, password |
| [admins.txt](data/admins.txt) | id, username, password |
| [orders.txt](data/orders.txt) | id, customerId, productId, productName, unitPricePiastres, quantity, returnedQuantity, deliveryStatus |

Store prices in integer piastres and dimensions in positive whole centimetres. Use `1` for active products and `0` for retired ones. Orders start as `pending` and can be marked `delivered`. Start product, customer, and order IDs at `P0801`, `C0801`, and `O0801`. On restart, continue above the highest saved suffix for each list, including retired products.

## Build and team checks

Run `make` from the repository root with a C++17 compiler, then run `./build/furniture-store`. The shared menu is still to be implemented.

- **Inventory and accounts** — Check that invalid dimensions and duplicate usernames are rejected. Verify that a newly registered customer can sign in after restarting and that logout clears the session.
- **Purchases and returns** — Check that a purchase updates stock and appears in the customer’s receipt. Reject an over-stock purchase, an excessive return, and an attempted return on another customer’s order.
- **Delivery and reports** — Verify that a saved status change survives restart, that low-stock reports exclude items exactly at the threshold, and that a returned purchase still counts as one order.

For the team demo, show both user roles, an over-stock rejection, a return, furniture dimensions, delivery status, and persistence after restart. Prepare at least five valid orders across two fictional customers. Include the code, four data files, initial data and test evidence, member contributions, a class diagram, and the AI-use declaration in the submission.
