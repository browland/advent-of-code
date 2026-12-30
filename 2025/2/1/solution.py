f = open('input.txt')

invalid_nums = set()

def isValid(thisId):
    strThisId = str(thisId)
    strLen = len(strThisId)

    # if length is odd then this id must be valid (cannot be any repeating sequence)
    if len(strThisId) % 2 == 1:
        return True

    # If first and second half are identical, then this is an invalid id
    firstHalf = strThisId[0:int(strLen/2)]
    secondHalf = strThisId[int(strLen/2):strLen]
    #print(f'for str {strThisId} first half {firstHalf} second half {secondHalf}')

    return firstHalf != secondHalf

# only expect one line in input.txt
line = None
for l in f:
    line = l

ranges = line.split(',')
for rng in ranges:
    firstAndLast = rng.split('-')
    firstId = int(firstAndLast[0])
    lastId = int(firstAndLast[1])

    #print(f'start: {firstId}, end: {lastId}')

    for thisId in range(firstId, lastId+1):
        valid = isValid(thisId)
        #print(f'this id: {thisId} is valid: {valid}')
        if not valid:
            invalid_nums.add(thisId)

#print(f'invalid nums: {invalid_nums}')
print(f'sum: {sum(invalid_nums)}')
