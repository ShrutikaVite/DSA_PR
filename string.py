def naive_string_match(text, pattern):
    n = len(text)
    m = len(pattern)
    result = []

    # Constraint check
    if m > n:
        print("Pattern length is greater than text length. No match.")
        return []

    # Naive pattern matching
    for i in range(n - m + 1):
        match = True
        for j in range(m):
            if text[i + j] != pattern[j]:
                match = False
                break

        if match:
            result.append(i)

    return result


# ========================= MAIN PROGRAM =========================

text = input("Enter text string: ")
pattern = input("Enter pattern to search: ")

matches = naive_string_match(text, pattern)

if matches:
    print("\nPattern found at indices:", matches)
else:
    print("\nPattern not found in text.")
