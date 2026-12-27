# c-project-2601100cse0040
Multi-Currency Converter & Exchange Rate Table

1. Project Description

The Multi-Currency Converter is a C language project that allows users to convert amounts between different currencies using stored exchange rates.

The program supports multiple currencies, allows users to update exchange rates, converts amounts between currencies, and converts multiple item prices at once.

2. Features

- Display available currencies and their exchange rates.
- Update exchange rates whenever required.
- Convert amounts between any two supported currencies.
- Convert multiple item prices into a selected currency.
- Match currency codes without considering uppercase or lowercase letters.
- Validate currency codes and exchange rates.
- Interactive menu-driven interface.

3. Technologies Used

- Programming Language: C
- Concepts Used:
  - Structures
  - Arrays
  - Strings
  - Functions
  - Loops
  - Conditional Statements
  - String Handling

4. Supported Currencies

The program initially supports:

- USD – US Dollar
- EUR – Euro
- GBP – British Pound
- JPY – Japanese Yen
- AED – UAE Dirham
- INR – Indian Rupee (Base Currency)

Note: The exchange rates used in this project are illustrative values and can be updated by the user.

5. How to Compile and Run

Step 1: Save the source code as "currency_converter.c".

Step 2: Open the terminal in the project folder.

Step 3: Compile the program using GCC:

gcc currency_converter.c -o currency_converter

Step 4: Run the program:

./currency_converter

For Windows:

currency_converter.exe

6. Sample Input and Output

Sample Input:

Enter your choice: 3
Enter source currency code: USD
Enter target currency code: EUR
Enter amount: 100

Sample Output:

100.00 USD = 94.74 EUR

7. Menu Options

1. Display Currencies
2. Update Exchange Rate
3. Convert Amount
4. Convert Multiple Prices
5. Exit

8. Validation

- Currency codes are matched case-insensitively.
- Invalid currency codes are rejected.
- Exchange rates must be strictly positive.
- Negative amounts and prices are rejected.
- Invalid menu choices are handled.

9. Conclusion

This project demonstrates the use of fundamental C programming concepts to develop a practical currency conversion system. It provides an interactive way to manage exchange rates and perform single or multiple currency conversions.
