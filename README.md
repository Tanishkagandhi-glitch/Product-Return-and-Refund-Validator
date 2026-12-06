# Product Return and Refund Validator

## About the Project

Product Return and Refund Validator is a C++ based console application that checks whether a product is eligible for return or not.

The program takes product and order details from the user and checks the return conditions. It approves eligible returns and rejects invalid requests with a proper reason.

It also saves all return records in a text file.

## Features

- Enter details of multiple products and orders.
- Check product return eligibility.
- Search orders using Order ID.
- Check the number of days since purchase.
- Check whether the product has been used.
- Approve or reject return requests.
- Display refund amount for approved returns.
- Save approved and rejected records in a text file.
- View previously saved return records.

## Technologies Used

- **Programming Language:** C++
- **Compiler:** GCC (G++)
- **File Handling:** fstream
- **Input and Output:** iostream
- **String Handling:** string

## C++ Concepts Used

- Classes and Objects
- Constructors
- Constant Data Members
- Arrays
- Exception Handling
- File Handling

## Classes Used

1. **Product:** Stores product name, category, price and return eligibility.
2. **Order:** Stores Order ID and return window.
3. **ReturnRequest:** Takes return request details from the user.
4. **ReturnException:** Handles return-related error messages.
5. **WindowExpired:** Handles expired return requests.
6. **NonReturnable:** Handles products that cannot be returned.
7. **ProductUsed:** Handles products that have already been used.
8. **ReturnDesk:** Checks return requests and manages records.

## Return Conditions

A product return is approved only when:

1. The product is allowed for return.
2. The days since purchase are within the return window.
3. The product is unused.

If any condition is not satisfied, the return request is rejected and the reason is displayed.

## How to Run the Project

**Step 1:** Install a C++ compiler such as GCC.

**Step 2:** Open the project folder in VS Code.

**Step 3:** Open the terminal and compile the program:

```bash
g++ "product return.cpp" -o main.exe
```

**Step 4:** Run the program:

```powershell
.\main.exe
```

## Menu Options

The program provides three options:

- **1. Check Return:** Checks whether a product can be returned.
- **2. View Records:** Displays saved return records.
- **3. Exit:** Closes the program.

## File Handling

The program automatically creates a file named `returns_log.txt`.

It stores:
- Approved return requests with refund amounts.
- Rejected return requests with rejection reasons.

Users can select the View Records option to see the saved information.

## Project Structure

```text
Product-Return-and-Refund-Validator/
│
├── product return.cpp
├── returns_log.txt
└── README.md
```

## Author

**Name:** Tanishka Gandhi  
**Branch:** B.Tech CSE (AI)
