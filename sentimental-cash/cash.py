# TODO
from cs50 import get_float


def main():
    # get change is owed
    change = get_cents()

    # calculate the quarters of client
    quarters = calculate_quarters(change)
    change = change - (quarters * (25 / 100))
    change = round(change, 2)

    # calculate the dimes of client
    dimes = calculate_dimes(change)
    change = change - (dimes * (10 / 100))
    change = round(change, 2)

    # calculate the dimes of client
    nickels = calculate_nickels(change)
    change = change - (nickels * (5 / 100))
    change = round(change, 2)

    # calculate the dimes of client
    pennies = calculate_pennies(change)
    change = change - (pennies * (1 / 100))

    # print number of coins
    coins = quarters + dimes + nickels + pennies

    print(f"{coins}")


def get_cents():
    while True:
        c = get_float("Change owed: ")
        if c > 0:
            return c


def calculate_quarters(change):
    quar = 25 / 100
    q = 0
    while quar <= change:
        change -= quar
        q += 1
    return q


def calculate_dimes(change):
    dim = 10 / 100
    d = 0
    while dim <= change:
        change -= dim
        d += 1
    return d


def calculate_nickels(change):
    nic = 5 / 100
    n = 0
    while nic <= change:
        change -= nic
        n += 1
    return n


def calculate_pennies(change):
    pen = 1 / 100
    p = 0
    while pen <= change:
        change -= pen
        p += 1
    return p


main()
