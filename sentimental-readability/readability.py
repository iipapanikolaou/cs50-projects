import re
from cs50 import get_string


def main():

    txt = get_string("Dwse moy ena keimeno: ")

    totalChars = len(re.findall("[a-zA-Z]", txt))

    # Add spaces before and after the text so it can count first and last word
    txtWithBufferSpace = " " + txt + " "

    totalWords = len(re.findall("(?<=\\s)\\S+?(?=\\s)", txtWithBufferSpace))

    # Add period before and after the text to ensure regex will correctly detect senteces
    txtWithBufferPeriod = "." + txt + "."

    totalSentences = len(re.findall("(?<=[!.?])[a-zA-Z ].+?(?=[!.?])", txtWithBufferPeriod))

    averageChars = (totalChars/totalWords) * 100

    averageSentences = (totalSentences/totalWords) * 100

    colemanLiauIndex = 0.0588 * averageChars - 0.296 * averageSentences - 15.8

    colemanLiauIndexRounded = int(round(colemanLiauIndex, 0))

    if colemanLiauIndexRounded < 1:
        print("Before Grade 1")
        return

    if colemanLiauIndexRounded >= 16:
        print("Grade 16+")
        return

    print(f"Grade {colemanLiauIndexRounded}")
    return


main()
