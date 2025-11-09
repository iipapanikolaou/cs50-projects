def main():

    while True:
        try:
            pyramidSize = int(input("Size of block: "))
        except ValueError:
            print("Size of block should be an integer in the range [1-8]")
            print()
            continue

        if not (pyramidSize in range(1, 9)):
            print("Size of block should be an integer in the range [1-8]")
            print()
            continue

        break

    for i in range(pyramidSize):

        block = "#" * (i+1)
        leftBuffer = " " * ((pyramidSize - 1) - i)
        print(f"{leftBuffer}{block}  {block}")


main()
