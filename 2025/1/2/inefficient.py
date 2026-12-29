infile = open("input.txt")

# Inefficient approach as we do an operation for each click
def inefficient(pos, sign, magnitude):
    count_zero_clicks = 0
    for i in range(0,magnitude):
        if (pos == 99 and sign == 1):
            pos = 0
            count_zero_clicks+=1
        elif (pos == 0 and sign == -1):
            pos = 99
        else:
            pos += sign
            if pos == 0:
                count_zero_clicks+=1
    return (pos, count_zero_clicks, sign*magnitude)


pos = 50
tot_count_zero_clicks = 0

for line in infile:
    line = line.strip()
    direction_char = line[0]

    sign = 1 if direction_char == 'R' else -1

    magnitude = int(line[1:])

    (new_pos, count_zero_clicks, pos_change) = inefficient(pos, sign, magnitude)
    pos = new_pos

    print(f"{line},{pos_change},{new_pos},{count_zero_clicks}")
    tot_count_zero_clicks+=count_zero_clicks

print(tot_count_zero_clicks)



