from cs50 import get_int

# TODO
while True:
    height = get_int("Height: ")
    if height > 0 and height <= 8:
        break

s = height - 1
g = -1
for i in range(height):
    for j in range(s):
        print(" ", end="")
    for g in range(i + 1):
        print("#", end="")

    s -= 1
    print(" " * 2, end="")

    for g in range(i + 1):
        print("#", end="")

    print()
