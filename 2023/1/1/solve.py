import sys
from functools import reduce

print("Working on", sys.argv[1])
infile = open(sys.argv[1])

calibration_values = []

# bug: last char is left over when there is only 1 char on the line

for line in infile:
    line = line.strip()
    
    # Find first digit
    for c in line:
        #print("char", c, "is", ord(c))
        ascii_val = ord(c)
        if ascii_val >= 48 and ascii_val <= 57:
            first_digit = int(c)
            break

    # Find last digit
    found = False
    for i in range(len(line)-1, 0, -1):
        #print(str(i) + "th", "char of", line, " is", line[i])
        if ord(line[i]) >= 48 and ord(line[i]) <= 57:
            found = True
            last_digit = int(line[i])
            break

    if not found:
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
