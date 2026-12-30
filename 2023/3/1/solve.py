import sys
#infile = open('sample-input.txt')
#infile = open('input.txt')
infile = open(sys.argv[1])
symbol_locations = []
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
            symbol_locations.append((row_ix, char_ix))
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

valid_numbers = []
for number_with_location in number_with_locations:
    number = number_with_location[0]
    coords = number_with_location[1]
    number_len = len(str(number))
    min_row = max(coords[0]-1, 0)
    max_row = min(coords[0]+1, line_length)
    min_col = max(coords[1]-1, 0)
    max_col = min(coords[1]+number_len, line_length)

    #print('coords of number', number, 'is', coords)
    #print('min row', min_row, 'max row', max_row, 'min col', min_col, 'max col', max_col)

    for row in range(min_row, max_row+1):
        for col in range(min_col, max_col+1):
            if (row, col) in symbol_locations:
                valid_numbers.append(number)

print(valid_numbers)
print(sum(valid_numbers))


