#include <cs50.h>
#include <math.h>
#include <stdio.h>

int getLength(long number);
bool isCardNumberValid(long number, int numberLength);
string typeOfCard(int number, int numberLength);

int main(void)
{
    // Ensure correct input from the user (i.e. Positive non-string number)
    long cardNumber;
    do
    {
        cardNumber = get_long("Card number: ");
    }
    while (cardNumber < 1);

    // Retrieve the length of the card number
    int cardNumberLength = getLength(cardNumber);

    // Check if card number at least 13 digits long
    if (cardNumberLength < 13)
    {
        printf("INVALID\n");
        return 0;
    }

    // Check if card number is valid (Luhn algorithm)
    if (!isCardNumberValid(cardNumber, cardNumberLength))
    {
        printf("INVALID\n");
        return 0;
    }

    // Retrieve card's first two digits
    int firstTwoDigits = cardNumber / (pow(10, (cardNumberLength - 2)));

    // Outputs to the user the issuer of the card if it invalid, else outputs INVALID
    printf("%s", typeOfCard(firstTwoDigits, cardNumberLength));
}

int getLength(long number)
{
    int numberLength = 0;
    do
    {
        number = number / 10;
        numberLength += 1;
    }
    while (number > 0);

    return numberLength;
}

bool isCardNumberValid(long number, int numberLength)
{
    int sumWeightedByTwo = 0;
    int sumWeightedByOne = 0;
    int LastDigit;
    int lastDigitDoubled;
    for (int i = 0; i < numberLength; i += 2)
    {
        LastDigit = number % 10;
        sumWeightedByOne += LastDigit;
        number /= 10;

        lastDigitDoubled = (number % 10) * 2;
        sumWeightedByTwo += (lastDigitDoubled / 10) + (lastDigitDoubled % 10);
        number /=10;
    }

    int totalSum = sumWeightedByOne + sumWeightedByTwo;

    return ((totalSum % 10) == 0);
}

string typeOfCard(int number, int numberLength)
{
    if ((numberLength == 13 || numberLength == 16) &&
        (number >= 40 && number <= 49))
    {
        return "VISA\n";
    }

    if ((numberLength == 16) &&
        (number >= 51 && number <= 55))
    {
        return "MASTERCARD\n";
    }

    if ((numberLength == 15) &&
        (number == 34 || number == 37))
    {
        return "AMEX\n";
    }

    return "INVALID\n";
}
