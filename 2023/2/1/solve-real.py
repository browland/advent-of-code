infile = open('input.txt')
possible_ids_sum = 0

for line in infile:
    line = line.strip()

    game_and_details = line.split(':')

    game_part = game_and_details[0].strip()
    game_id = int(game_part[5:])

    # Strip the Game x: part
    game = game_and_details[1].strip()

    max_blue = 0
    max_green = 0
    max_red = 0

    for game_part in game.split(';'):
        game_part = game_part.strip()

        colour_counts = game_part.split(',')
        for colour_count in colour_counts:
            print(colour_count)
            colour_count = colour_count.strip()
            colour_count_parts = colour_count.split(' ')
            count = int(colour_count_parts[0])
            colour = colour_count_parts[1]

            if colour == 'red':
                max_red = max(max_red, count)
            elif colour == 'green':
                max_green = max(max_green, count)
            elif colour == 'blue':
               max_blue = max(max_blue, count)

    if max_red <= 12 and max_green <=13 and max_blue <=14:
        possible_ids_sum+=game_id

print(possible_ids_sum)



         
