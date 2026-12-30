infile = open('input.txt')

matches = []

for line in infile:
    line = line.strip()
    id_and_details = line.split(':')
    details = id_and_details[1].strip()

    winners_and_actual = details.split('|')
    winners = set(filter(lambda x: x!='', winners_and_actual[0].split(' ')))
    actual = set(filter(lambda x: x!='', winners_and_actual[1].split(' ')))

    matches.append(len(winners.intersection(actual)))

print('no. of original scratchcards', len(matches))

matches_with_copies = [(x, 0) for x in matches]
for ix, match_with_copy_count in enumerate(matches_with_copies):
    # need to ensure the no. of additional scratch cards is the min of score, and 'remaining cards'
    num_matches = match_with_copy_count[0]
    num_copies = match_with_copy_count[1]
    remaining_orig_cards = len(matches_with_copies)-ix-1
    additional_cards=min(num_matches, remaining_orig_cards)
    print('because card index', ix, 'has', num_matches, 'matches, we copy the next', num_matches, 'cards')
    for j in range(ix+1, ix+additional_cards+1):
        matches_with_copies[j] = (matches_with_copies[j][0], matches_with_copies[j][1]+1+num_copies)
        print('added', num_copies, 'to matches on card index', j, 'making it', matches_with_copies[j][1], 'in total now')
    #print('because card', ix, 'had', match_no, 'matches, and remaining cards is', remaining_orig_cards, 'incrementing additional by', additional_cards)

print(matches_with_copies)

sum_of_copies = sum([x[1] for x in matches_with_copies])
print('sum of copies', sum_of_copies)
print('total cards', len(matches)+sum_of_copies)

"""
1075 is too low (this was based on 879 copied cards)
Problem is we need to process each card x times where x is the no. of copies we have.
13,114,317 was the right answer.
"""



