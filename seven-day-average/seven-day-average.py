import csv
import requests
import sys


def main():
    # Read NYTimes Covid Database
    download = requests.get(
        "https://raw.githubusercontent.com/nytimes/covid-19-data/master/us-states.csv"
    )
    decoded_content = download.content.decode("utf-8")
    file = decoded_content.splitlines()
    reader = csv.DictReader(file)

    # Construct 14 day lists of new cases for each states
    new_cases = calculate(reader)

    # Create a list to store selected states
    states = []
    print("Choose one or more states to view average COVID cases.")
    print("Press enter when done.\n")

    while True:
        state = input("State: ")
        if state in new_cases:
            states.append(state)
        if len(state) == 0:
            break

    print(f"\nSeven-Day Averages")

    # Print out 7-day averages for this week vs last week
    comparative_averages(new_cases, states)


# TODO: Create a dictionary to store 14 most recent days of new cases by state
def calculate(reader):
    new_cases = {}
    for entry in reader:
        state = entry["state"]
        cases = int(entry["cases"])
        if state in new_cases:
            if len(new_cases[state]) > 14:
                new_cases[state].pop(0)
            new_cases[state].append(cases - new_cases[state][-1])
        else:
            new_cases[state] = list()
            new_cases[state].append(cases)
    return new_cases


# TODO: Calculate and print out seven day average for given state
def comparative_averages(new_cases, states):
    for state in states:
        if state in new_cases:
            seven_day_average = sum(new_cases[state][-7:]) / 7
            seven_day_average_p = sum(new_cases[state][0:7]) / 7
            try:
                x = (
                    (seven_day_average - seven_day_average_p) / seven_day_average_p
                ) * 100
            except ZeroDivisionError:
                sys.exit(1)
            if x > 0:
                print(
                    f"{state} had a 7-days average of {seven_day_average:.2f} and an increase of {abs(x):.2f}%"
                )
            else:
                print(
                    f"{state} had a 7-days average of {seven_day_average:.2f} and a increase of {abs(x):.2f}%"
                )


main()
