#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

enum OpType {
  EQUALS,
  ADD,
  BETWEEN
};

struct Vector {
  int x;
  int y;
};

struct AddOp {
  size_t type;
  char *targetSymbol;
  struct Vector offset;
  char *fromSymbol;
};

struct BetweenOp {
  size_t type;
  char *targetSymbol;
  char *leftSymbol;
  char *rightSymbol;
};

struct EqualOp {
  size_t type;
  char *targetSymbol;
  struct Vector *offset;
};

union OpPayload {
  struct AddOp *addOp;
  struct BetweenOp *betweenOp;
  struct EqualOp *equalOp;
};

struct Op {
  enum OpType opType;
  union OpPayload payload;
};

struct OpVec {
  struct Op *op;
  size_t size;
  size_t cap;
};

enum OpType parseOp(char *line) {
  char *matchPtr;
  matchPtr = strstr(line, "from");
  if (matchPtr != NULL) {
    return ADD;
  }

  matchPtr = strstr(line, "between");
  if (matchPtr != NULL) {
    return BETWEEN;
  }
  
  matchPtr = strstr(line, "at");
  if (matchPtr != NULL) {
    return EQUALS;
  }

  printf("Couldn't parse %s\n", line);
  exit(-1);
}

struct Vector *parseVector(char *vectorStr) {
  printf("parsing vector from string %s\n", vectorStr);

  // E.g. "20512,17353"
  size_t strLen = strlen(vectorStr);
  char *commaPos = strstr(vectorStr, ",");

  size_t xLen = commaPos - vectorStr;
  size_t yLen = strLen - xLen - 1;
  
  printf("allocating %lu bytes\n", (xLen+1) * sizeof(char));
  char *xStr = malloc((xLen+1) * sizeof(char));
  char *yStr = malloc((yLen+1) * sizeof(char));

  memcpy(xStr, vectorStr, xLen);
  xStr[xLen] = '\0';

  memcpy(yStr, commaPos+1, yLen);
  yStr[yLen] = '\0';

  printf("parsed x coord: %s\n", xStr);
  printf("parsed y coord: %s\n", yStr);

  int x = strtol(xStr, NULL, 10);
  int y = strtol(yStr, NULL, 10);

  struct Vector *vec = malloc(sizeof(struct Vector));
  vec->x = x;
  vec->y = y;

  return vec;
}

struct EqualOp *parseEqualsLine(char *line) {
  struct EqualOp *equalOp = malloc(sizeof(struct EqualOp));
  // type, targetSymbol, offset
  // SKPSCW is at 20512,17353
  // find location of target symbol
  char *firstSpaceIx = strstr(line, " ");
  size_t targetSymbolLen = firstSpaceIx - line;
  char *targetSymbol = malloc((targetSymbolLen + 1) * sizeof(char));
  memcpy(targetSymbol, line, targetSymbolLen);
  targetSymbol[targetSymbolLen] = '\0';
  printf("parsed target sym %s\n", targetSymbol);

  char *offsetOfAt = strstr(line, "at");
  size_t vecOffset = (offsetOfAt-line) + 3;
  size_t vecLen = strlen(line)-vecOffset;
  char *vecStr = malloc(vecLen+1);
  memcpy(vecStr, line+vecOffset, vecLen);
  vecStr[vecLen] = '\0';
  
  struct Vector *vec = parseVector(vecStr);

  equalOp->type = EQUALS;
  equalOp->targetSymbol = targetSymbol;
  equalOp->offset = vec;

  return equalOp;
}

void pushOp(struct OpVec *opVec, struct Op op) {
  if (opVec->size == opVec->cap) {
    size_t newCap = opVec->cap * 2;
    size_t newBytes = (sizeof(struct Op))*newCap;
    printf("realloc, new cap: %zu, bytes allocated: %zu\n", newCap, newBytes);
    opVec->op = realloc(opVec->op, (sizeof(struct Op))*newCap);
    opVec->cap = newCap;
  }

  memcpy(opVec->op + opVec->size, &op, sizeof(struct Op));
  opVec->size++;
}

int main() {
  FILE *fp = fopen("input.txt", "r");
  char buff[1024];
  char *out = fgets(buff, 1024, fp);

  struct Op *opArr = malloc(10 * sizeof(struct Op));
  struct OpVec *opVec = malloc(sizeof(struct OpVec));
  opVec->size = 0;
  opVec->cap = 10;
  opVec->op = opArr;

  while (out != NULL) {
    enum OpType opType = parseOp(buff);
    switch(opType) {
    case EQUALS:
      struct EqualOp *equalOp = parseEqualsLine(buff);
      struct Op op = {
          .opType = EQUALS,
          .payload.equalOp = equalOp,
      };
      pushOp(opVec, op);
      break;
    case ADD:
      // TODO
      break;
    case BETWEEN:
      // TODO
      break;
    default:
      printf("Unknown op %d\n", opType);
      exit(-1);
    }

    out = fgets(buff, 1024, fp);
  }

  // QD is +150,-70 from QSTC
  /*
  struct Vector vec;
  vec.x = 150;
  vec.y = -70;

  struct AddOp addOp = {
    .type = ADD,
    .targetSymbol = "QD",
    .offset = vec,
    .fromSymbol = "QSTC"
  };

  struct Op op = {.opType = ADD, .payload = {addOp}};
  opVec->size = 0;
  opVec->cap = 10;

  pushOp(opVec, &op);
  */

  return 0;
}
