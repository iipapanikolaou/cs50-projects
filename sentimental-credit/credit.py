import re

def main():

    creditCardNo = input("Your card number: ")

    numberIsValid = re.search("^\\d{13,16}$",creditCardNo)

    if not(numberIsValid):
        print("INVALID")
        return


    # Get every-other digit of creditCard starting from the end by adding a buffer " " on right and removing it right after ([1:])
    weightedDigits = ((creditCardNo + " ")[::-2])[1:]

    # Get the string representation of the sumproducts of the weightedDigits
    weightedDigitsEdited = ""

    for i in weightedDigits:

        weightedDigitsEdited += str(int(i) * 2)

    # Get the sum of the string representation
    sumOfWeightedDigits = sumOfDigits(weightedDigitsEdited)

    # extract the remaining digits of the credit card number
    nonWeightedDigits = creditCardNo[::-2]

    # Get the sum of those digits
    sumOfNonWeightedDigits = sumOfDigits(nonWeightedDigits)

    # Get the summation of the two sums calculated above
    totalSum = sumOfNonWeightedDigits + sumOfWeightedDigits

    # Check if the totalSum ends with a zero by calculating the Base10 modulo
    if not(totalSum % 10 == 0):
        print("INVALID")
        return

    if re.search("^3(4|7)\\d{13}$",creditCardNo):
        print("AMEX")
        return

    if re.search("^5[1-5]\\d{14}$",creditCardNo):
        print("MASTERCARD")
        return

    if re.search("^4(\\d{12}|\\d{15})$",creditCardNo):
        print("VISA")
        return

    print("INVALID")
    return



def sumOfDigits(numberTxt):

    sumValue = 0
    for i in numberTxt:
        sumValue += int(i)

    return sumValue





main()
