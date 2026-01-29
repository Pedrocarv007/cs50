def main():
        class Jar:
            def __init__(self, capacity=12):

                self.j = 0
                self._capacity = int(input("Capacity: "))
                if self.capacity < 0:
                    raise ValueError("Number must be positive")
                if self.capacity > 12:
                    raise ValueError("to many cookies")



            def __str__(self):
                return ("🍪" * self.j)

            def deposit(self, n):
                self.j += n
                if self.j > self.capacity:
                    raise ValueError("To many cokies")

            def withdraw(self, n):
                if self.j >= n:
                        self.j -= n
                elif self.j < n:
                    raise ValueError("Not enough cookies")
            @property
            def capacity(self):
                return self._capacity

            @property
            def size(self):
                return self.j


        Jar = Jar()

        Jar.deposit(5)
        Jar.withdraw(0)

        print(str(Jar))
main()