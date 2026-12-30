def find_digit(str_digits, char_digit):
    #print(f'find digit {char_digit}, str_digits {str_digits}')
    for ix in range(0, len(str_digits)):
        #print(f'trying ix {ix}')
        if str_digits[ix] == char_digit:
            #print(f'match for {char_digit} on ix {ix}')
            return ix

f = open('input.txt')
total_joltage = 0

for line in f:
    line = line.strip()

    # find best candidates for 'tens'.  This means considering every digit apart from the last one as there would then be no units
    # todo we're not considering 0 as in 01 etc
    tens_ix = None
    best_tens = None
    for tens in range(9, 0, -1):
        #print(f'trying {tens}')
        str_tens = str(tens)
        tens_ix = find_digit(line[0:-1], str_tens)
        #print(f'returned {tens_ix}')
        if tens_ix is not None:
            #print(f'for line {line} found best tens candidate {str_tens} at index {tens_ix}')
            best_tens = str_tens
            break

    # Now we find the largest digit in the remaining string
    largest_digit = None
    for ix in range(tens_ix+1, len(line)):
        curr_digit = line[ix]
        if largest_digit is None or int(curr_digit) > int(largest_digit):
            largest_digit = curr_digit

    #print(f'for line {line} found joltage {best_tens + largest_digit}')
    joltage = int(best_tens+largest_digit)
    total_joltage+=joltage

print(total_joltage)



