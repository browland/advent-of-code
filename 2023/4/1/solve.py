infile = open('input.txt')
total_score = 0

for line in infile:
    line = line.strip()
    id_and_details = line.split(':')
    details = id_and_details[1].strip()

    winners_and_actual = details.split('|')
    winners = set(filter(lambda x: x!='', winners_and_actual[0].split(' ')))
    actual = set(filter(lambda x: x!='', winners_and_actual[1].split(' ')))

    matches = winners.intersection(actual)

    score = 0 if len(matches) == 0 else 2**(len(matches)-1)
    total_score+=score

print(total_score)
