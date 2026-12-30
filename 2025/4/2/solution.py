
# rows is the outer array; columns is the inner array

def load_initial_state():
    infile = open('input.txt')
    rows = []
    for rec in infile:
        rec = rec.strip()

        columns = []
        rows.append(columns)

        for pos_char in rec:
            if pos_char == '.':
                columns.append(0)
            elif pos_char == '@':
                columns.append(1)
            else:
                raise ValueError('unknown cell')
    return rows

# find rolls which can be accessed
def find_accessible(rows):
    accessible = [0] * len(rows)
    rolls_accessible = 0

    for row_ix in range(0, len(rows)):
        accessible[row_ix] = [0] * len(rows[0])
        for col_ix in range(0, len(rows[0])):
            curr_val = rows[row_ix][col_ix]

            if curr_val == 0:
                continue

            #print(f'checking cell {row_ix},{col_ix} with value {curr_val}')

            # count values in adjacent cells; iff we don't blow the array dimensions
            row_ixs = set([max(row_ix-1,0), row_ix, min(row_ix+1, len(rows)-1)])
            col_ixs = set([max(col_ix-1,0), col_ix, min(col_ix+1, len(rows[row_ix])-1)])

            #print(f'row ixs to check {row_ixs}, col ixs to check {col_ixs}')
        
            neighbouring_rolls = 0
            for neigh_row_ix in row_ixs:
                for neigh_col_ix in col_ixs:
                    if neigh_row_ix == row_ix and neigh_col_ix == col_ix:
                        continue
                    val_to_check = rows[neigh_row_ix][neigh_col_ix]
                    #print(f'value of cell to check {neigh_row_ix},{neigh_col_ix}: {val_to_check}')
                    if val_to_check == 1:
                        neighbouring_rolls+=1
            if neighbouring_rolls < 4:
                rolls_accessible+=1
                accessible[row_ix][col_ix] = 1
            else:
                accessible[row_ix][col_ix] = 0

    return (accessible, rolls_accessible)

def visualise(accessible):
    for r in range(0, len(accessible)):
        for c in range(0, len(accessible[0])):
            val = accessible[r][c]
            if val == 0:
                print('.', end="")
            elif val == 1:
                print('x', end="")
        print()

def update_state(rows, accessible):
    for row_ix in range(0, len(rows)):
        for col_ix in range(0, len(rows[0])):
            if accessible[row_ix][col_ix] == 1:
                rows[row_ix][col_ix] = '.'
    return rows


rows = load_initial_state()
(accessible, rolls_accessible) = find_accessible(rows)
print(f'{rolls_accessible} rolls accessible')
visualise(accessible)

prev_rolls_accessible = None
while prev_rolls_accessible != rolls_accessible:
    rows = update_state(rows, accessible)
    prev_rolls_accessible = rolls_accessible
    (accessible, rolls_accessible) = find_accessible(rows)
    print(f'{rolls_accessible} rolls accessible')

    visualise(accessible)

print(f'result: {rolls_accessible} rolls can be removed')

