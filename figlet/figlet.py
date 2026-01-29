from  pyfiglet import Figlet
from sys import exit, argv
figlet = Figlet()

figlet.getFonts()

if len(argv) != 3:
    print("Missing comand-line-argument")
    exit(1)

ex = argv[1]

if ex != "-f" and ex != "--font":
    print("Invalid usage")
    exit(1)

f = argv[2]
try:
    figlet.setFont(font= f)
except pyfiglet.FontNotFound:
    print("invalid usage")

i = input("Input: ")
o = print("Output: ")
print(figlet.renderText(i))