f = open('input.txt')

invalid_nums = set()

def isValid(thisId):
    strThisId = str(thisId)
    if len(strThisId) == 1:
        return True

    # Check each possible chunk which could be repeated, from size 1 to half of the length of the id.
    # for odd length strings, ensure steps only go up to half the length minus 1
    for chunkSize in range(1, int(len(strThisId)/2)+1):
        # Ignore any chunk size which is not a factor of the length of the id (cannot be repeated to
        # equal the length of the id).
        if len(strThisId) % chunkSize != 0:
            continue

        # Process each possible chunk size.  For any size, if every chunk of that size is identical then
        # this id is invalid.
        numChunks = int(len(strThisId)/chunkSize)
        chunks = []
        for chunkNum in range(0, numChunks):
            chunkIx = chunkNum*chunkSize
            chunks.append(strThisId[chunkIx:chunkIx+chunkSize])
        chunksSet = set(chunks)
        #print(f'chunks {chunks} chunksSet {chunksSet}')
        if len(chunksSet) == 1:
            #print(f'invalid when chunkSize {chunkSize}, chunks {chunks}')
            return False
    return True
        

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
