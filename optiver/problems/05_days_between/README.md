# Days Between — Date Arithmetic

Recommended time: **30–45 minutes**  
Difficulty: **Optiver SWE OA implementation problem**  
Language: C++20

This is a practice reconstruction of a reported Optiver SWE HackerRank question. It is a date-arithmetic problem in the style of LeetCode 1360. The goal is careful parsing and boundary handling, not use of a date library.

## Problem

Implement the required method in `daysbetween.cpp`.

You are given two valid calendar dates as strings in the format:

```text
YYYY-MM-DD
```

Return the absolute number of calendar days between the two dates.

Do not use `std::chrono`, `std::tm`, a date class, or any external date library. Perform the arithmetic yourself using the month-length table below and the Gregorian leap-year rule.

## Calendar rules

The ordinary number of days in each month is:

```text
January    31
February   28
March      31
April      30
May        31
June       30
July       31
August     31
September  30
October    31
November   30
December   31
```

February has 29 days exactly when the year is a leap year:

```text
year % 400 == 0
    or
(year % 4 == 0 and year % 100 != 0)
```

The input dates are guaranteed to be valid and fall within the supported year range. You do not need to design an error protocol for malformed dates.

## Required behavior

- Parse the year, month, and day from each string.
- Return `0` when the dates are equal.
- The result must be non-negative regardless of the argument order.
- Dates may cross month boundaries, year boundaries, and leap days.
- Do not convert the input into a library date object.

## Examples

```text
daysBetweenDates("2019-06-29", "2019-06-30") = 1
daysBetweenDates("2020-01-15", "2019-12-31") = 15
daysBetweenDates("2020-02-28", "2020-03-01") = 2
daysBetweenDates("2019-03-01", "2020-03-01") = 366
daysBetweenDates("2021-05-10", "2021-05-10") = 0
```

## Constraints

```text
1971 <= year <= 2100
date strings always have length 10
format is always YYYY-MM-DD
all input dates are valid Gregorian dates
```

## Hidden-test targets

- Same date
- Dates supplied in reverse order
- Two dates in the same month
- Adjacent months with different month lengths
- February 28 to March 1 in a non-leap year
- February 28 to February 29 to March 1 in a leap year
- A century year such as 2100, which is not a leap year
- A year divisible by 400, if included by the test range
- Dates on January 1 and December 31
- Crossing multiple years

Keep the implementation small, deterministic, and independent of platform date formatting.

