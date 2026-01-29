import csv
import sys


def main():
    # TODO: Check for command-line usage
    if len(sys.argv) != 3:
        sys.exit("Usage: python dna.py data.csv sequence.txt")

    # TODO: Read database file into a variable
    x = open(sys.argv[1], "r")
    reader = csv.DictReader(x)
    strs = reader.fieldnames[1:]
    r = list(reader)
    # TODO: Read DNA sequence file into a variable
    y = open(sys.argv[2], "r")
    read = y.read()

    str_count = {}

    for str in strs:
        str_count[str] = longest_match(read, str)

    for row in r:
        match = True
        for str in strs:
            if str_count[str] != int(row[str]):
                match = False
                break
        if match:
            print(row["name"])
            break
    if not match:
        print("No match")

    x.close()
    y.close()
    return


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):
        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:
            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seqeuence, return longest run found
    return longest_run


main()
