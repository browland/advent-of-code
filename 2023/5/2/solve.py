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
        #print(seeds)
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


# New approach: collapse all rule levels into one level so it's a simple lookup table
# This will comprise ranges with the aggregated shift of all levels associated to each


# Sort rules at all levels by the source value
mappers_copy = mappers.copy()
for mapper in mappers_copy:
    mapper.sort(key=lambda x: x[1])

# Insert 'identity' rules to cover the gaps
# May still have bug where we don't cover the area after the last rule
for mapper in mappers_copy:
    for i in range(0, len(mapper)):
        if i == len(mapper)-1:
            break
        this_source = mapper[i][1]
        this_range = mapper[i][2]
        next_source = mapper[i+1][1]
        if this_source+this_range < next_source:
            #print('inserting', (this_source+this_range, this_source+this_range, next_source-this_source-this_range))
            mapper.insert(i+1, (this_source+this_range, this_source+this_range, next_source-this_source-this_range))

#print(mappers_copy)

# Extract seed ranges and sort them
seed_ranges = []
seed_start = 0
seed_range = 0
for ix, seed in enumerate(seeds):
    if ix%2 == 0:
        seed_start = seed
    else:
        seed_range = seed
        seed_ranges.append((seed_start, seed_range))

seed_ranges.sort(key=lambda x: x[0])


def find_intersection(start_1, end_1, start_2, end_2):
    # range 1 is completely within range 2
    #          [-------]
    #   [------------------------]
    if start_2 <= start_1 <= end_1 <= end_2:
        return (start_1, end_1)

    # range 1 overlaps only with lower end of range 2
        #   [-------]
        #      [------------------------]
    if start_1 <= start_2 <= end_1 <= end_2:
        return (start_2, end_1)

    # range 1 is partially within higher end of range 2
    #                           [-------]
    #      [------------------------]
    if start_2 <= start_1 <= end_2 <= end_1:
        return (start_1, end_2)

    # range 1 completely encompasses range 2
    #   [------------------------------]
    #      [------------------------]
    if start_1 <= start_2 <= end_2 <= end_1:
        return (start_2, end_2)


def find_locations(src_start, src_end, level=0):
    """Returns the locations accrued over the recursive calls"""
    mapper = mappers_copy[level]
    matched_locations = []
    for rule in mapper:
        print('Working at level', level, 'with rule', rule)
        rule_target = rule[0]
        rule_src_start = rule[1]
        rule_range = rule[2]
        rule_src_end = rule_src_start + rule_range - 1
        # if the rule matches (any overlap) then we have a hit at this level
        # if either start or end of inputs are within the range of source inputs then it's a match
        # THIS is wrong as one side could completely encompass the other side!
        intersection = find_intersection(src_start, src_end, rule_src_start, rule_src_end)
        if intersection:
            intersection_start = intersection[0]
            intersection_end = intersection[1]
            print('MATCH seed_start', seed_start, 'seed_end', seed_end, 'rule_src_start', rule_src_start, 'rule_src_end', rule_src_end) 
            print('INTERSECTION:', intersection_start, intersection_end)
            # apply the rule to get src start/end of next layer
            # NO we need to deal with only the supported sub-range
            rule_offset = rule_target - rule_src_start
            new_src_start = intersection_start + rule_offset
            new_src_end = intersection_end + rule_offset

            # Recurse or else wrap up results
            if level < 6:
                matched_locations.extend(find_locations(new_src_start, new_src_end, level+1))
            else:
                # calc locations (targets at level 6 for each value in intersection)
                #for i in range(new_src_start, new_src_end):
                # ONLY need to add the lowest location
                return [new_src_start]

    return matched_locations


# Next we need to do a DFS, starting from layer 1. Take first range of possible seed inputs, apply the transform for them at layer 1,
# then find ranges at layer 2 for those outputs, again DFS, until we get to locations.
# Then keep a lowest location value over this.

locations_found = []
for seed_range in seed_ranges:
    seed_start = seed_range[0]
    seed_end = seed_range[0]+seed_range[1]-1

    print('Working with seed range', seed_start, seed_end)

    locations_found.extend(find_locations(seed_start, seed_end))
    print('extended locations found to', len(locations_found))

print('LOWEST LOCATION', min(locations_found))
