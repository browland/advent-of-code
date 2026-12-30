f = open('input.txt')
field_len = 0
rows = []

# the transposed 2d array
cols = []


for rec in f:
    rec = rec.strip()
    fields = rec.split()
    field_len = len(fields)
    rows.append(fields)

cols = [0] * field_len
for i in range(0, len(cols)):
    cols[i] = [0] * len(rows)

for row_ix in range(0, len(rows)):
    for col_ix in range(0, len(rows[row_ix])):
        cols[col_ix][row_ix] = rows[row_ix][col_ix]

total = 0
for calc in cols:
    operation = calc[len(calc)-1]
    multiply_else_add = True if operation == '*' else False

    operands = calc[0:len(calc)-1]
    if multiply_else_add:
        product = 1
        for op in operands:
            product = product * int(op)
        total+=product
        print('cumulative total', total)
    else:
        the_sum = 0
        for op in operands:
            the_sum = the_sum + int(op)
        total+=the_sum
        print('cumulative total', total)





