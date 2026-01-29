# TODO
from cs50 import get_string


def main():
    text = get_string("Text: ")

    letters = count_letters(text)
    words = count_words(text)
    sentence = count_sentence(text)

    cal = 0.0588 * (letters / words * 100) - 0.296 * (sentence / words * 100) - 15.8
    round_cal = round(cal)

    if round_cal < 1:
        print("Before Grade 1")

    elif round_cal >= 16:
        print("Grade 16+")

    elif round_cal > 1:
        print(f"Grade {round_cal}")


def count_letters(text):
    a = 0
    for i in range(len(text)):
        if text[i] >= "a" and text[i] <= "z" or text[i] >= "A" and text[i] <= "Z":
            a += 1

    return a


def count_words(text):
    b = 1
    for i in range(len(text)):
        if text[i] == " ":
            b += 1

    return b


def count_sentence(text):
    c = 0
    for i in range(len(text)):
        if text[i] == "." or text[i] == "!" or text[i] == "?":
            c += 1

    return c


main()
