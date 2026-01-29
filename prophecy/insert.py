from cs50 import SQL
import csv

students_and_ids = {}
house_and_head = {}
students_house = {}


with open("students.csv", "r") as file:
    reader = csv.DictReader(file)
    rows = list(reader)
    for row in rows:
        #get students name
        students = row["student_name"]
        students_id = int(row["id"])
        students_and_ids[students] = students_id

        #get house
        house = row["house"]
        head = row["head"]
        if house in house_and_head:
            continue
        else:
            house_and_head[house] = head

    for row in rows:
        #relacinar students com house
        students_id = int(row["id"])
        house = row["house"]
        students_house[students_id] = house


db = SQL("sqlite:///better.db")

for students, students_id in students_and_ids.items():
    db.execute("INSERT INTO students (id, students_name) VALUES (?, ?)", students_id, students)
for house, head in house_and_head.items():
    db.execute("INSERT INTO house (house_name, head) VALUES (?, ?)", house, head)
for students_id, house in students_house.items():
    db.execute("INSERT INTO house_assing (students_id, house) VALUES (?, ?)", students_id, house)

