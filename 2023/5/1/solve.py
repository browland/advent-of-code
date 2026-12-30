infile = open('input.txt')

seeds = []

proc_state = 0
mappers = []
for i in range(0, 7):
    mappers.append([])

"""
proc_state:
processing_seed_to_soil = 1
processing_soil_to_fertilizer = 2
processing_fertilizer_to_water = 3
processing_water_to_light = 4
processing_light_to_temperature = 5
processing_temperature_to_humidity = 6
processing_humidity_to_location = 7
"""

for line in infile:
    line = line.strip()
    if line == '':
        continue
    if line.startswith('seeds:'):
        seeds = list(map(lambda x: int(x), line.split(':')[1].strip().split(' ')))
        print(seeds)
    elif line == 'seed-to-soil map:':
        proc_state = 1
        mappers[0] = []
        continue
    elif line == 'soil-to-fertilizer map:':
        proc_state = 2
        mappers[1] = []
        continue
    elif line == 'fertilizer-to-water map:':
        proc_state = 3
        mappers[2] = []
        continue
    elif line == 'water-to-light map:':
        proc_state = 4
        mappers[3] = []
        continue
    elif line == 'light-to-temperature map:':
        proc_state = 5
        mappers[4] = []
        continue
    elif line == 'temperature-to-humidity map:':
        proc_state = 6
        mappers[5] = []
        continue
    elif line == 'humidity-to-location map:':
        proc_state = 7
        mappers[6] = []
        continue
    elif proc_state > 0:
        vals = line.split(' ')
        if proc_state == 1:
            mappers[0].append((int(vals[0]), int(vals[1]), int(vals[2])))
        elif proc_state == 2:
            mappers[1].append((int(vals[0]), int(vals[1]), int(vals[2])))
        elif proc_state == 3: 
            mappers[2].append((int(vals[0]), int(vals[1]), int(vals[2])))
        elif proc_state == 4:
            mappers[3].append((int(vals[0]), int(vals[1]), int(vals[2])))
        elif proc_state == 5:
            mappers[4].append((int(vals[0]), int(vals[1]), int(vals[2])))
        elif proc_state == 6:
            mappers[5].append((int(vals[0]), int(vals[1]), int(vals[2])))
        elif proc_state == 7:
            mappers[6].append((int(vals[0]), int(vals[1]), int(vals[2])))

def lookup(source_val, level):
    #print('source val', source_val, 'level', level)
    dest_res = None
    for entry in mappers[level]:
        source = entry[1]
        dest = entry[0]
        rang = entry[2]
        #print('checking entry with source', source, 'dest', dest, 'range', rang)
        if source <= source_val <= source+rang:
            #print('found matching mapping', entry)
            dest_res = (dest-source)+source_val
            #print('resulting dest', dest_res)
            break

    if dest_res == None:
        dest_res = source_val

    if level == 6:
        return dest_res
    else:
        return lookup(dest_res, level+1)

location_nums = []
for seed in seeds:
    location_nums.append(lookup(seed, 0))

print(min(location_nums))


"""
second line is wrong - I get 36 but should be 43
"""
