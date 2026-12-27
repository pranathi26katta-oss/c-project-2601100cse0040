#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define CURRENCY_COUNT 6
#define MAX_ITEMS 50

struct CurrencyRate
{
    char code[5];
    char currencyName[25];
    float rateToBase;
};

/* Compare currency codes without considering letter case. */
int sameCode(const char first[], const char second[])
{
    int i = 0;

    while (first[i] != '\0' && second[i] != '\0')
    {
        if (toupper((unsigned char)first[i]) !=
            toupper((unsigned char)second[i]))
        {
            return 0;
        }
        i++;
    }

    return first[i] == '\0' && second[i] == '\0';
}

/* Find a currency and return its array position, or -1 if not found. */
int findCurrency(struct CurrencyRate currencies[], int count,
                 const char code[])
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (sameCode(currencies[i].code, code))
        {
            return i;
        }
    }

    return -1;
}

void displayCurrencies(struct CurrencyRate currencies[], int count)
{
    int i;

    printf("\nAvailable currencies (rates are INR per 1 unit):\n");
    printf("%-8s %-20s %s\n", "Code", "Currency", "Rate to INR");

    for (i = 0; i < count; i++)
    {
        printf("%-8s %-20s %.4f\n",
               currencies[i].code,
               currencies[i].currencyName,
               currencies[i].rateToBase);
    }
}

void updateRate(struct CurrencyRate currencies[], int count)
{
    char code[20];
    float newRate;
    int index;

    printf("\nEnter currency code to update: ");
    if (scanf("%19s", code) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    index = findCurrency(currencies, count, code);

    if (index == -1)
    {
        printf("Currency code not found.\n");
        return;
    }

    if (sameCode(currencies[index].code, "INR"))
    {
        printf("INR is the base currency, so its rate must remain 1.0.\n");
        return;
    }

    printf("Enter new rate (INR per 1 %s): ", currencies[index].code);

    if (scanf("%f", &newRate) != 1 ||
        !isfinite(newRate) || newRate <= 0.0f)
    {
        printf("Invalid rate. The exchange rate must be a positive number.\n");
        return;
    }

    currencies[index].rateToBase = newRate;
    printf("Exchange rate updated successfully.\n");
}

void convertAmount(struct CurrencyRate currencies[], int count)
{
    char fromCode[20], toCode[20];
    float amount, convertedAmount;
    int fromIndex, toIndex;

    printf("\nEnter source currency code: ");
    if (scanf("%19s", fromCode) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    printf("Enter target currency code: ");
    if (scanf("%19s", toCode) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    fromIndex = findCurrency(currencies, count, fromCode);
    toIndex = findCurrency(currencies, count, toCode);

    if (fromIndex == -1 || toIndex == -1)
    {
        printf("Invalid currency code. Please choose a listed currency.\n");
        return;
    }

    printf("Enter amount: ");
    if (scanf("%f", &amount) != 1 ||
        !isfinite(amount) || amount < 0.0f)
    {
        printf("Invalid amount. Enter a non-negative number.\n");
        return;
    }

    /*
       rateToBase means how many INR equal one unit of that currency.
       Convert source -> INR -> target.
    */
    convertedAmount = amount * currencies[fromIndex].rateToBase /
                      currencies[toIndex].rateToBase;

    printf("%.2f %s = %.2f %s\n",
           amount,
           currencies[fromIndex].code,
           convertedAmount,
           currencies[toIndex].code);
}

void convertPrices(struct CurrencyRate currencies[], int count)
{
    float prices[MAX_ITEMS];
    char targetCode[20];
    int itemCount, targetIndex, i;

    printf("\nEnter number of item prices (1-%d): ", MAX_ITEMS);
    if (scanf("%d", &itemCount) != 1 ||
        itemCount < 1 || itemCount > MAX_ITEMS)
    {
        printf("Invalid number of items.\n");
        return;
    }

    printf("Enter the item prices in INR:\n");

    for (i = 0; i < itemCount; i++)
    {
        printf("Price %d: ", i + 1);

        if (scanf("%f", &prices[i]) != 1 ||
            !isfinite(prices[i]) || prices[i] < 0.0f)
        {
            printf("Invalid price. Enter a non-negative number.\n");
            return;
        }
    }

    printf("Enter target currency code: ");
    if (scanf("%19s", targetCode) != 1)
    {
        printf("Invalid input.\n");
        return;
    }

    targetIndex = findCurrency(currencies, count, targetCode);

    if (targetIndex == -1)
    {
        printf("Currency code not found.\n");
        return;
    }

    printf("\nConverted prices:\n");
    for (i = 0; i < itemCount; i++)
    {
        printf("%.2f INR = %.2f %s\n",
               prices[i],
               prices[i] / currencies[targetIndex].rateToBase,
               currencies[targetIndex].code);
    }
}

int main(void)
{
    /*
       Illustrative sample rates only.
       rateToBase = INR value of one unit of the currency.
       INR is the base currency, so its rate is always 1.0.
    */
    struct CurrencyRate currencies[CURRENCY_COUNT] =
    {
        {"INR", "Indian Rupee", 1.0f},
        {"USD", "US Dollar", 90.0f},
        {"EUR", "Euro", 95.0f},
        {"GBP", "British Pound", 110.0f},
        {"JPY", "Japanese Yen", 0.60f},
        {"AED", "UAE Dirham", 24.50f}
    };

    int choice;

    do
    {
        printf("\n===== MULTI-CURRENCY CONVERTER =====\n");
        printf("1. Display currencies and exchange rates\n");
        printf("2. Update an exchange rate\n");
        printf("3. Convert an amount between currencies\n");
        printf("4. Convert multiple item prices from INR\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a menu number.\n");
            return 1;
        }

        switch (choice)
        {
            case 1:
                displayCurrencies(currencies, CURRENCY_COUNT);
                break;

            case 2:
                updateRate(currencies, CURRENCY_COUNT);
                break;

            case 3:
                convertAmount(currencies, CURRENCY_COUNT);
                break;

            case 4:
                convertPrices(currencies, CURRENCY_COUNT);
                break;

            case 5:
                printf("Thank you for using the currency converter!\n");
                break;

            default:
                printf("Invalid choice. Please select 1 to 5.\n");
        }

    } while (choice != 5);

    return 0;
}
