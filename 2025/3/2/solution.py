def find_next_char(result, substring, total_chars_to_find):
    #print(f'find next char result: {result}, substring: {substring}, total_chars_to_find: {total_chars_to_find}')
    for best_char in range(9, 0, -1):
        for ix in range(0, len(substring)-(total_chars_to_find-1)):
            if substring[ix] == str(best_char):
                result = result + substring[ix]
                if len(result) == 12:
                    return result
                new_substr = substring[ix+1:len(substring)]
                result = find_next_char(result, new_substr, total_chars_to_find-1)
                if len(result) == 12:
                    return result
                if result is None:
                    continue
    return None

f = open('input.txt')
sum_joltage = 0
for rec in f:
    rec = rec.strip()
    joltage = find_next_char('', rec, 12)
    sum_joltage+=int(joltage)

print(sum_joltage)




