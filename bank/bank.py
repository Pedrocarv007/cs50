word = input("Greeting: ")

h = "hello"
words = word.split()

how = "How you doing?"
y = how.capitalize()

what = "what's"


if h.lower() in (word.lower() for word in words) or h.capitalize() in word.capitalize():
    print("$0")

elif word.capitalize() == y:
    print("$20")

elif what.lower() in (word.lower() for word in words):
    print("$100")
