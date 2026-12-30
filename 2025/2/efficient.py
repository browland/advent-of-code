infile = open('input.txt')

# Should get 6768

# Efficient because we do a single calculation rather than evaluating each click
def efficient(pos, sign, magnitude):
    # find no. of full-circle sweeps - if > 0 then we increment no. clicks by this
    # we'll naturally discard the fractional component, essentially a floor operation
    count_zero_clicks = int(magnitude/100)

    # Now consider whether we encountered a zero-click for the remaining pos change
    # residue can be 1-99
    residue = magnitude % 100
    if residue != 0 and pos != 0:
        new_pos = (pos + (sign * residue)) % 100
        if sign == 1 and new_pos < pos:
            count_zero_clicks+=1
        elif sign == -1 and new_pos > pos:
            count_zero_clicks+=1
        elif new_pos == 0:
            count_zero_clicks+=1

    pos_change = sign * magnitude
    return ((pos + pos_change) % 100, count_zero_clicks, pos_change)

pos = 50
tot_count_zero_clicks = 0

print(f'line,pos_change,pos,count_zero_clicks')

for line in infile:
    line = line.strip()
    direction_char = line[0]

    sign = 1 if direction_char == 'R' else -1

    magnitude = int(line[1:])

    (new_pos, count_zero_clicks, pos_change) = efficient(pos, sign, magnitude)
    pos = new_pos

    print(f'{line},{pos_change},{new_pos},{count_zero_clicks}')
    tot_count_zero_clicks+=count_zero_clicks

print(tot_count_zero_clicks)



