import sys
#infile = open('sample-input.txt')
#infile = open('input.txt')
infile = open(sys.argv[1])
symbol_with_locations = []
number_with_locations = []
line_length = None

def is_numeric(string):
    for c in string:
        if not (ord(c) >= 48 and ord(c) <= 57):
            return False
    return True

row_ix = 0
for line in infile:
    line = line.strip()

    if line_length == None:
        line_length = len(line)

    # Find symbols
    char_ix = 0
    for c in line:
        if c != '.' and not (ord(c) >= 48 and ord(c) <= 57):
            symbol_with_locations.append((c, (row_ix, char_ix)))
        char_ix+=1

    # Find numbers
    on_digit = False
    start_ix = None
    for c_ix in range(0, len(line)):
        if is_numeric(line[c_ix]):
            if on_digit == False:
                digit_buff = line[c_ix]
                on_digit = True
                start_ix = c_ix
            else:
                digit_buff+=line[c_ix]

            if c_ix == len(line)-1:
                number_with_locations.append((int(digit_buff),(row_ix, start_ix)))

        else:
            if on_digit == True:
                on_digit = False
                number_with_locations.append((int(digit_buff),(row_ix, start_ix)))
                
    row_ix+=1

# number 806 at 2,2 is found as n of * at 1,6
star_with_neighbouring_numbers = {}
for symbol_with_location in symbol_with_locations:
    symbol = symbol_with_location[0]
    symbol_location = symbol_with_location[1]
    if symbol == '*':
        #print('is a * at', symbol_location)
        # Find neighbouring numbers
        for number_with_location in number_with_locations:
            number = number_with_location[0]
            number_location = number_with_location[1]
            #print('checking number', number)
            min_row = max(number_location[0]-1, 0)
            max_row = min(number_location[0]+1, row_ix)
            #print(number_location)
            min_col = max(number_location[1]-1, 0)
            max_col = min(number_location[1]+len(str(number)), line_length-1)
            #print('min col', min_col, 'max col', max_col)
            if symbol_location[0] >= min_row and symbol_location[0] <= max_row \
                and symbol_location[1] >= min_col and symbol_location[1] <= max_col:
                    #print('Found one near a star', number)
                    if symbol_location in star_with_neighbouring_numbers:
                        star_with_neighbouring_numbers[symbol_location].append(number)
                    else:
                        star_with_neighbouring_numbers[symbol_location] = [number]

print(star_with_neighbouring_numbers)

gear_ratios = []
for candidate in star_with_neighbouring_numbers:
    neighbour_ns = star_with_neighbouring_numbers[candidate]
    if len(neighbour_ns) == 2:
        gear_ratios.append(neighbour_ns[0] * neighbour_ns[1])

print(sum(gear_ratios))




