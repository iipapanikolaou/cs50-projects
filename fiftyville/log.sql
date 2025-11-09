-- Keep a log of any SQL queries you execute as you solve the mystery.
--Check crime scene reports of the day that the theft took palce to get a general understanding of what to look for next. Put a large number in limit to get all available info.
SELECT *
FROM crime_scene_reports
WHERE year = 2024
    AND month = 7
    and day = 28
LIMIT 30;
--Based on the reports, there were three witness on the crime scene. Next step is to check what these witnessess told on their interviews.
SELECT *
FROM interviews
WHERE year = 2024
    AND month = 7
    and day = 28
LIMIT 30;
--Check the licence plates of the cars that exited the parking lot of the bakery, in the time frame between 10:10 to 10:30
SELECT *
FROM bakery_security_logs
WHERE year = 2024
    AND month = 7
    AND day = 28
    AND hour = 10
    AND minute > 10
    AND minute < 30
    AND activity = 'exit';
--We know from the second interview that the thief was spotted the same day in the morning, withdrawing money from an ATM on the Leggett Street. Our next step is to gather information about the transactions of the afformentioned ATM that happend the morning of that day.
SELECT *
FROM atm_transactions
WHERE atm_location = 'Leggett Street'
    AND transaction_type = 'withdraw'
    AND month = 7
    AND day = 28;
--8 withdrawls happened that day. We could possibly try to narrow down the results by adding knowledge gathered from the previous query, that is, to exclude the persons who did not leave the parking lot the time after the crime.
--Our query will join tables: atm_transcations, bank_accounts,people,bakery_security_logs
SELECT p.id,
    p.name
FROM atm_transactions atm
    JOIN bank_accounts bank ON atm.account_number = bank.account_number
    JOIN people p ON bank.person_id = p.id
    JOIN bakery_security_logs bslogs ON p.license_plate = bslogs.license_plate
WHERE bslogs.year = 2024
    AND bslogs.month = 7
    AND bslogs.day = 28
    AND bslogs.hour = 10
    AND bslogs.minute > 10
    AND bslogs.minute < 30
    AND bslogs.activity = 'exit'
    AND atm.transaction_type = 'withdraw'
    AND atm.atm_location = 'Leggett Street'
    AND atm.year = 2024
    AND atm.month = 7
    AND atm.day = 28;
--Performing the above query we narrowed down the suspects from 8 to 4.
--Lets check phone calls, happened slightly after the crime. From the interviews we know that the call did not exceed 60 seconds.
SELECT *
FROM phone_calls
WHERE year = 2024
    AND month = 7
    AND day = 28
    AND duration < 61;
--Results returned a table of 10 rows. We could possibly narrow down the list by filtering columns caller and receiver based on the phone number of the main suspects.
--Phone numbers of the main suspects are:
SELECT p.phone_number
FROM atm_transactions atm
    JOIN bank_accounts bank ON atm.account_number = bank.account_number
    JOIN people p ON bank.person_id = p.id
    JOIN bakery_security_logs bslogs ON p.license_plate = bslogs.license_plate
WHERE bslogs.year = 2024
    AND bslogs.month = 7
    AND bslogs.day = 28
    AND bslogs.hour = 10
    AND bslogs.minute > 10
    AND bslogs.minute < 30
    AND bslogs.activity = 'exit'
    AND atm.transaction_type = 'withdraw'
    AND atm.atm_location = 'Leggett Street'
    AND atm.year = 2024
    AND atm.month = 7
    AND atm.day = 28;
--sSo lets filter based on these phone numbers:
SELECT *
FROM phone_calls
WHERE year = 2024
    AND month = 7
    AND day = 28
    AND duration < 61
    AND caller IN (
        SELECT p.phone_number
        FROM atm_transactions atm
            JOIN bank_accounts bank ON atm.account_number = bank.account_number
            JOIN people p ON bank.person_id = p.id
            JOIN bakery_security_logs bslogs ON p.license_plate = bslogs.license_plate
        WHERE bslogs.year = 2024
            AND bslogs.month = 7
            AND bslogs.day = 28
            AND bslogs.hour = 10
            AND bslogs.minute > 10
            AND bslogs.minute < 30
            AND bslogs.activity = 'exit'
            AND atm.transaction_type = 'withdraw'
            AND atm.atm_location = 'Leggett Street'
            AND atm.year = 2024
            AND atm.month = 7
            AND atm.day = 28
    );
--If we filter by caller the list narrows down to 2 suspects.
--One of these two people should also have a flight booked for the next day morning as said in the interviews.
--FIrst lets check the flights that took place on 29th of July '24
SELECT *
FROM flights f
    JOIN airports a ON f.origin_airport_id = a.id
WHERE f.year = 2024
    AND f.month = 7
    AND f.day = 29
    AND a.city = 'Fiftyville'
ORDER BY f.hour ASC
LIMIT 1;
--Based on the results the earliest flight was on 29th of July 2024 at 08:20 WITH ID 36.
--Now lets check the passengers of the flight.
SELECT passport_number
FROM passengers
WHERE flight_id IN (
        SELECT f.id
        FROM flights f
            JOIN airports a ON f.origin_airport_id = a.id
        WHERE f.year = 2024
            AND f.month = 7
            AND f.day = 29
            AND a.city = 'Fiftyville'
        ORDER BY f.hour ASC
        LIMIT 1
    );
--Now lets filter based on the list of callers the night of the crime.
SELECT passport_number
FROM passengers
WHERE flight_id IN (
        SELECT f.id
        FROM flights f
            JOIN airports a ON f.origin_airport_id = a.id
        WHERE f.year = 2024
            AND f.month = 7
            AND f.day = 29
            AND a.city = 'Fiftyville'
        ORDER BY f.hour ASC
        LIMIT 1
    );
--Now if we apply all the knowledge gathered from above.We can possibly narrow down our suspects down to 1.
SELECT p.name
FROM flights f
    JOIN airports a ON f.origin_airport_id = a.id
    JOIN passengers pass ON f.id = pass.flight_id
    JOIN people p ON pass.passport_number = p.passport_number
WHERE f.year = 2024
    AND f.month = 7
    AND f.day = 29
    AND a.city = 'Fiftyville'
    AND f.hour = 8
    AND f.minute = 20
    AND p.phone_number IN (
        SELECT caller
        FROM phone_calls
        WHERE year = 2024
            AND month = 7
            AND day = 28
            AND duration < 61
            AND caller IN (
                SELECT p.phone_number
                FROM atm_transactions atm
                    JOIN bank_accounts bank ON atm.account_number = bank.account_number
                    JOIN people p ON bank.person_id = p.id
                    JOIN bakery_security_logs bslogs ON p.license_plate = bslogs.license_plate
                WHERE bslogs.year = 2024
                    AND bslogs.month = 7
                    AND bslogs.day = 28
                    AND bslogs.hour = 10
                    AND bslogs.minute > 10
                    AND bslogs.minute < 30
                    AND bslogs.activity = 'exit'
                    AND atm.transaction_type = 'withdraw'
                    AND atm.atm_location = 'Leggett Street'
                    AND atm.year = 2024
                    AND atm.month = 7
                    AND atm.day = 28
            )
    );
--After running the query we get one result pointing out Bruce.
--Now lets search for the destination of the flight
SELECT *
FROM flights f
    JOIN airports a ON f.origin_airport_id = a.id
WHERE f.id = 36;
--The destination airport is 4
SELECT city
FROM airports
WHERE id = 4;
--And the destination of the flight was to New York City
--Now lets gather information about the person who assisted Bruce on escaping Fiftyville.
--First gather info about Bruce again.
SELECT p.id,
    p.name,
    p.phone_number
FROM flights f
    JOIN airports a ON f.origin_airport_id = a.id
    JOIN passengers pass ON f.id = pass.flight_id
    JOIN people p ON pass.passport_number = p.passport_number
WHERE f.year = 2024
    AND f.month = 7
    AND f.day = 29
    AND a.city = 'Fiftyville'
    AND f.hour = 8
    AND f.minute = 20
    AND p.phone_number IN (
        SELECT caller
        FROM phone_calls
        WHERE year = 2024
            AND month = 7
            AND day = 28
            AND duration < 61
            AND caller IN (
                SELECT p.phone_number
                FROM atm_transactions atm
                    JOIN bank_accounts bank ON atm.account_number = bank.account_number
                    JOIN people p ON bank.person_id = p.id
                    JOIN bakery_security_logs bslogs ON p.license_plate = bslogs.license_plate
                WHERE bslogs.year = 2024
                    AND bslogs.month = 7
                    AND bslogs.day = 28
                    AND bslogs.hour = 10
                    AND bslogs.minute > 10
                    AND bslogs.minute < 30
                    AND bslogs.activity = 'exit'
                    AND atm.transaction_type = 'withdraw'
                    AND atm.atm_location = 'Leggett Street'
                    AND atm.year = 2024
                    AND atm.month = 7
                    AND atm.day = 28
            )
    );
--Bruce's info are:
--+--------+-------+----------------+
--|   id   | name  |  phone_number  |
--+--------+-------+----------------+
--| 686048 | Bruce | (367) 555-5533 |
--+--------+-------+----------------+
SELECT *
FROM phone_calls
WHERE year = 2024
    AND month = 7
    AND day = 28
    AND duration < 61
    AND caller = '(367) 555-5533';
--The phone call info of that night was :
--+-----+----------------+----------------+------+-------+-----+----------+
--| id  |     caller     |    receiver    | year | month | day | duration |
--+-----+----------------+----------------+------+-------+-----+----------+
--| 233 | (367) 555-5533 | (375) 555-8161 | 2024 | 7     | 28  | 45       |
--+-----+----------------+----------------+------+-------+-----+----------+
--Now lets find the person who assisted Bruce
SELECT id,name
FROM people
WHERE phone_number IN (
        SELECT receiver
        FROM phone_calls
        WHERE year = 2024
            AND month = 7
            AND day = 28
            AND duration < 61
            AND caller = '(367) 555-5533'
    );

--He's name is Robin
