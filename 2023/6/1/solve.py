infile = open('input.txt')

for line in infile:
    if line.startswith('Time'):
        times = list(filter(lambda x: x!='', line.split(':')[1].strip().split(' ')))
    elif line.startswith('Distance'):
        distances = list(filter(lambda x: x!='', line.split(':')[1].strip().split(' ')))

all_num_ways = []
for i in range(0, len(times)):
    time = int(times[i])
    distance = int(distances[i])
    solutions = []

    # find possible solutions
    solutions = []
    for speed in range(1, time):
        remaining_time = time - speed
        solution_distance = speed * remaining_time
        solutions.append(solution_distance)

    # find any greater than 'distance'
    num_ways = len(list(filter(lambda x: x > distance, solutions)))
    print('ways to beat best for solution', i, 'is', )
    all_num_ways.append(num_ways)

solution = 1
for ways in all_num_ways:
    solution*=ways
print('solution', solution)


