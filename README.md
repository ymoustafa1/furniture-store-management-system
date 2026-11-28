# Group 08 Furniture Store Management System

A C++ project for managing furniture inventory, customer accounts, and orders. Team deadline is **Sunday, 6 December 2026**.

| Folder | Scope |
| --- | --- |
| [include/store/](include/store/) | Shared records, feature declarations, and interfaces for parallel work |
| [src/](src/) | Kenzy's inventory, Ali's accounts, Youssef's purchases, Malek's returns, and Amira's delivery status and reports |
| [data/](data/) | Four pipe-delimited files with fictional starter records |
| [examples/](examples/) | Small in-memory inventory example for checking a feature interface independently |
| [docs/](docs/) | Team task plan and file format |

Run `make` with a C++17 compiler, then run `./build/furniture-store` from the repository root. The executable starts with a placeholder entry point. The five module files are ready for individual implementation. Run `make solo` to build and run the in-memory interface example.

For solo development, include `store/features.hpp` in your test driver. Implement in-memory substitutes for the interfaces your module uses, then compile the driver with your module only. For example, a returns driver can use `g++ -std=c++17 -Iinclude returns_driver.cpp src/returns.cpp -o returns-check`.

The account files contain fictional classroom credentials. For example, the customer username `customer1` uses `DemoCustomer1`, and the admin username `admin1` uses `DemoAdmin1`.

See the [team task plan](docs/Group_08_Task_Plan.pdf) for method ownership, independent test cases, and the shared save/load format.
