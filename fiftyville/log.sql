-- Keep a log of any SQL queries you execute as you solve the mystery.
    -- find if someone saw the thief
    SELECT description FROM crime_scene_reports WHERE year = 2021 AND month = 'July' AND day = 28 AND street = 'Humphrey Street';

        -- see the transcript of interviews
    SELECT transcript FROM interviews WHERE year = 2021 AND month = 7 AND day = 28;

    -- see if the security of the bakery capture something
    SELECT *, people.name  FROM bakery_security_logs JOIN people ON bakery_security_logs.license_plate = people.license_plate WHERE year = 2021 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND minute <= 25;

    -- now look for the transaction on atm
    SELECT name FROM people
    JOIN bank_accounts ON people.id = bank_accounts.person_id
    JOIN atm_transactions ON bank_accounts.account_number = atm_transactions.account_number
    WHERE atm_transactions.year = 2021
    AND atm_transactions.month = 7
    AND atm_transactions.day = 28
    AND atm_transactions.atm_location = "Leggett Street"
    AND atm_transactions.transaction_type = "withdraw";

    -- look on the phone_call
    SELECT p1.name AS caller, p2.name AS receiver
    FROM phone_calls
    JOIN people p1 ON phone_calls.caller = p1.phone_number
    JOIN people p2 ON phone_calls.receiver = p2.phone_number
    WHERE year = 2021 AND month = 7 AND day = 28 AND duration < 60;

    -- look for fiftyville airport id
    SELECT id FROM airports WHERE city = "Fiftyville";

    -- look fo flights leaving fiftyville on the day 29
    SELECT * FROM flights WHERE origin_airport_id = 8 AND day = 29;

    --find the destination
    SELECT city FROM airports WHERE id = (SELECT destination_airport_id FROM flights WHERE day = 29 and hour = 8);

    --find the seat
    SELECT seat FROM passengers WHERE flight_id = 36;

    --link number to passegers
    SELECT flights.destination_airport_id, name, phone_number, license_plate FROM people
    JOIN passengers ON people.passport_number = passengers.passport_number
    JOIN flights ON flights.id = passengers.flight_id
    WHERE flights.id = 36
    ORDER BY flights.hour ASC;

    --Find the theif
    SELECT name FROM people WHERE phone_number IN (
        SELECT caller FROM phone_calls
        WHERE year = 2021
        AND month = 7
        AND day = 28
        AND duration < 60
    )
    AND passport_number IN (
        SELECT passport_number FROM passengers WHERE flight_id = 36
    )
    AND license_plate IN (
        SELECT bakery_security_logs.license_plate FROM bakery_security_logs
        WHERE year = 2021
        AND month = 7
        AND day = 28
        AND hour = 10
        AND minute >= 15
        AND minute <= 25
    )
    AND name IN ( SELECT name FROM people
    JOIN bank_accounts ON people.id = bank_accounts.person_id
    JOIN atm_transactions ON bank_accounts.account_number = atm_transactions.account_number
    WHERE atm_transactions.year = 2021
    AND atm_transactions.month = 7
    AND atm_transactions.day = 28
    AND atm_transactions.atm_location = "Leggett Street"
    AND atm_transactions.transaction_type = "withdraw"
    );

    --Find the ACCOMPLICE
    SELECT receiver FROM phone_calls WHERE caller = (SELECT phone_number FROM people WHERE name = "Bruce") AND year = 2021 AND month = 7 AND day = 28 AND duration < 60;

    --PRINT HIS NAME
    SELECT name FROM people WHERE phone_number = "(375) 555-8161";









