f = open('input.txt')

def load():
    ingredient_ids = []
    fresh_ranges = []

    for rec in f:
        rec = rec.strip()

        if rec == "":
            continue

        fields = rec.split('-')

        if len(fields) == 1:
            # ingredient id
            ingredient_ids.append(rec)
        else:
            # fresh range
            start_id = fields[0]
            end_id = fields[1]
            fresh_ranges.append((start_id, end_id))

    return (ingredient_ids, fresh_ranges)

def is_fresh(ingredient_id, fresh_ranges):
    for fresh_range in fresh_ranges:
        start = int(fresh_range[0])
        end = int(fresh_range[1])
        
        if int(ingredient_id) >= start and int(ingredient_id) <= end:
            return True

    return False

(ingredient_ids, fresh_ranges) = load()

count_fresh = 0
for ingredient_id in ingredient_ids:
    if is_fresh(ingredient_id, fresh_ranges):
        count_fresh+=1

print(count_fresh)







