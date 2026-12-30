f = open('input.txt')

def prune_range(this_range, intersection_start_id, intersection_end_id):
    #print(f'prune range {this_range} {intersection_start_id}, {intersection_end_id}')
    # can return more than one range if this range is been cut into two; otherwise returns single range
    this_start_id = this_range[0]
    this_end_id = this_range[1]

    # complete intersection
    if intersection_start_id == this_start_id and intersection_end_id == this_end_id:
        #print(f'full intersection')
        return []

    # lhs intersection
    if intersection_start_id == this_start_id:
        #print(f'lhs intersection')
        return [(intersection_end_id+1, this_end_id)]

    # rhs intersection
    if intersection_end_id == this_end_id:
        #print(f'rhs intersection')
        return [(this_start_id, intersection_start_id-1)]

    # inner intersection - results in two new ranges
    new_range_1 = (this_start_id, intersection_start_id-1)
    new_range_2 = (intersection_end_id+1, this_end_id)
    return [new_range_1, new_range_2]


def prune_range_if_elsewhere(this_range, remaining_ranges):
    #print(f'prune range if elsewhere {this_range}, {remaining_ranges}')
    this_start_id = this_range[0]
    this_end_id = this_range[1]
    new_ranges = []
    intersection_exists = False

    for other_range in remaining_ranges:
        other_start_id = other_range[0]
        other_end_id = other_range[1]

        # if entirely above or below this range then there's no overlap
        if other_start_id > this_end_id or other_end_id < this_start_id:
            continue

        #print(f'overlap to deal with - other start {other_start_id} other end id {other_end_id}')
        intersection_exists = True
        # there's overlap to deal with
        # if you draw the possible cases, it;s easy to see there are only 2 possibilities for each of start and end id
        intersection_start_id = other_start_id if other_start_id >= this_start_id else this_start_id
        intersection_end_id = other_end_id if other_end_id <= this_end_id else this_end_id

        #print(f'pruning {this_range} with isi {intersection_start_id} and iei {intersection_end_id}')
        new_ranges_for_other_range = prune_range(this_range, intersection_start_id, intersection_end_id)
        #print(f'prune range done')
        for new_range in new_ranges_for_other_range:
            new_ranges.append(new_range)
        #print(f'append new ranges done')

    #print(f'returning new ranges with length {len(new_ranges)}')
    return new_ranges if intersection_exists else [this_range]


def load():
    ranges = []
    for rec in f:
        rec = rec.strip()

        if rec == "":
            continue

        fields = rec.split('-')
        if len(fields) == 1:
            continue

        # fresh range
        start_id = int(fields[0])
        end_id = int(fields[1])

        this_range = (start_id, end_id)
        ranges.append(this_range)

    return ranges

def handle_ranges(ranges):
    pruned_ranges = []
    #print(f'start no. of ranges {len(ranges)}')
    for ix in range(0, len(ranges)):
        #print(f'dealing with range ix {ix} with start {ranges[ix][0]} end {ranges[ix][1]}')
        this_range = ranges[ix]
        remaining_ranges = ranges[ix+1:len(ranges)]
        #print(f'no. of remaining ranges {len(remaining_ranges)}')

        current_pruned_ranges = prune_range_if_elsewhere(this_range, remaining_ranges)
        #print(f'pruned ranges from this one {current_pruned_ranges}')
        for current_pruned_range in current_pruned_ranges:
            #print(f'in for loop working on {pruned_range}')
            pruned_ranges.append(current_pruned_range)

    #print(f'we started with {len(ranges)} ranges and we now have {len(pruned_ranges)} non-disjoint ranges')

    total_ids = 0
    for pr in pruned_ranges:
        len_pr = pr[1]-pr[0]+1
        total_ids+=len_pr
    print(total_ids)
    #print(pruned_ranges)
    return pruned_ranges

ranges = load()

for i in range (0, 10):
    ranges = handle_ranges(ranges)


