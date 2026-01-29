# TODO
from cs50 import get_int

d = 0
sum = 0
while True:
    card = get_int("Number: ")
    if card > 0:
        break

if len(str(card)) not in range(13, 17):
    print("INVALID")

# save first digits of card
new_card = str(card)

amex = new_card[0] + new_card[1]
master = new_card[0] + new_card[1]
visa = new_card[0]

# checksum

while card > 0:
    y = card % 10
    card //= 10
    d += 1

    if d % 2 == 0:
        y *= 2
        if y > 9:
            y -= 9
    sum += y


# check if is card or invalid
if sum % 10 == 0:
    if int(amex) == 34 or int(amex) == 37:
        print("AMEX")
    elif int(master) in range(51, 56):
        print("MASTERCARD")
    elif int(visa) == 4:
        print("VISA")
    else:
        print("INVALID")
else:
    print("INVALID")
