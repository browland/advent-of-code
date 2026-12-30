import sys
from functools import reduce

print("Working on", sys.argv[1])
infile = open(sys.argv[1])

calibration_values = []
num_words = ['zero', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine']

# bug: last char is left over when there is only 1 char on the line

def find_first(line):
    for i in range(0, len(line)):
        # check for word number
        for ix in range(0, len(num_words)):
            if line[i:].startswith(num_words[ix]):
                return ix

        #print("char", c, "is", ord(c))
        ascii_val = ord(line[i])
        if ascii_val >= 48 and ascii_val <= 57:
            return int(line[i])

def find_last(line):
    for i in range(len(line)-1, 0, -1):
        # check for word number
        for ix in range(0, len(num_words)):
            if line[i:].startswith(num_words[ix]):
                return ix

        #print("char", c, "is", ord(c))
        ascii_val = ord(line[i])
        if ascii_val >= 48 and ascii_val <= 57:
            return int(line[i])


for line in infile:
    line = line.strip()
    
    first_digit = find_first(line)
    last_digit = find_last(line)
    if last_digit == None:
        last_digit = first_digit

    # Debug
    print('cvs for line', line, 'is', str(first_digit) + str(last_digit))

    calibration_values.append(str(first_digit) + str(last_digit))

#print(calibration_values)

running_total = 0
for cv in calibration_values:
    running_total+=int(cv)
    print('running total after including', cv, 'is', str(running_total))

sum_cv = reduce(lambda x,y: int(x)+int(y), calibration_values)
print('Sum is ' + str(sum_cv))
