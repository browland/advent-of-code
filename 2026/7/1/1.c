#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "tok.h"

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
  struct Vector *offset;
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

  StringView xSv = token(vectorStr, 0, ",");
  size_t xLen = xSv.len;
  StringView ySv = token(vectorStr, 1, ",");
  size_t yLen = ySv.len;
  
  char *xStr = malloc((xLen+1) * sizeof(char));
  char *yStr = malloc((yLen+1) * sizeof(char));

  toCStr(xStr, xSv);
  toCStr(yStr, ySv);

  printf("parsed x coord: %s\n", xStr);
  printf("parsed y coord: %s\n", yStr);

  int x = strtol(xStr, NULL, 10);
  int y = strtol(yStr, NULL, 10);

  struct Vector *vec = malloc(sizeof(struct Vector));
  vec->x = x;
  vec->y = y;

  return vec;
}

char *parseTargetSymbol(char *line) {
  StringView sv = token(line, 0, " ");
  char *targetSymbol = malloc((sv.len + 1) * sizeof(char));
  toCStr(targetSymbol, sv);
  printf("parsed target sym %s\n", targetSymbol);
  return targetSymbol;
}

// E.g.: "SKPSCW is at 20512,17353"
struct EqualOp *parseEqualsLine(char *line) {
  // parse target symbol
  char *targetSymbol = parseTargetSymbol(line);

  // parse vector
  StringView sv = token(line, 3, " ");
  char *vecStr = malloc(sv.len+1);
  toCStr(vecStr, sv);
  
  struct Vector *vec = parseVector(vecStr);

  struct EqualOp *equalOp = malloc(sizeof(struct EqualOp));
  equalOp->type = EQUALS;
  equalOp->targetSymbol = targetSymbol;
  equalOp->offset = vec;

  printf("parsed equals line %s\n", line);

  return equalOp;
}

// E.g. "JD is -22,-60 from DRVKCS"
struct AddOp *parseAddLine(char *line) {
  // parse target symbol
  char *targetSymbol = parseTargetSymbol(line);

  // parse vector
  StringView vectorSv = token(line, 2, " ");
  char *vecStr = malloc(vectorSv.len+1);
  toCStr(vecStr, vectorSv);
  
  struct Vector *vec = parseVector(vecStr);

  // parse 'from' symbol
  StringView fromSv = token(line, 4, " ");
  char *fromSymbolStr = malloc(fromSv.len+1);
  toCStr(fromSymbolStr, fromSv);

  struct AddOp *addOp = malloc(sizeof(struct AddOp));
  addOp->type = ADD;
  addOp->targetSymbol = targetSymbol;
  addOp->offset = vec;
  addOp->fromSymbol = fromSymbolStr;

  printf("parsed add line %s target sym %s, from sym %s, vector x %d y %d\n", line, targetSymbol, fromSymbolStr, vec->x, vec->y);

  return addOp;
}

// E.g. "HKKD is between BRF and HWQR"
struct BetweenOp *parseBetweenLine(char *line) {
  // parse target symbol
  char *targetSymbol = parseTargetSymbol(line);

  // parse left symbol
  StringView leftSv = token(line, 3, " ");
  char *leftSymbolStr = malloc(leftSv.len+1);
  toCStr(leftSymbolStr, leftSv);

  // parse right symbol
  StringView rightSv = token(line, 5, " ");
  char *rightSymbolStr = malloc(rightSv.len+1);
  toCStr(rightSymbolStr, rightSv);

  struct BetweenOp *betweenOp = malloc(sizeof(struct BetweenOp));
  betweenOp->type = BETWEEN;
  betweenOp->targetSymbol = targetSymbol;
  betweenOp->leftSymbol = leftSymbolStr;
  betweenOp->rightSymbol = rightSymbolStr;

  printf("parsed between line %s target sym %s, left sym %s, right sym %s\n", line, targetSymbol, leftSymbolStr, rightSymbolStr);

  return betweenOp;
}

void pushOp(struct OpVec *opVec, struct Op op) {
  if (opVec->size == opVec->cap) {
    size_t newCap = opVec->cap * 2;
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
    struct Op op;
    switch(opType) {
    case EQUALS:
      struct EqualOp *equalOp = parseEqualsLine(buff);
      op = (struct Op){
          .opType = EQUALS,
          .payload.equalOp = equalOp
      };
      pushOp(opVec, op);
      break;
    case ADD:
      struct AddOp *addOp = parseAddLine(buff);
      op = (struct Op){
          .opType = ADD,
          .payload.addOp = addOp
      };
      pushOp(opVec, op);
      break;
    case BETWEEN:
      struct BetweenOp *betweenOp = parseBetweenLine(buff);
      op = (struct Op){
          .opType = BETWEEN,
          .payload.betweenOp = betweenOp
      };
      pushOp(opVec, op);
      break;
    default:
      printf("Unknown op %d\n", opType);
      exit(-1);
    }

    out = fgets(buff, 1024, fp);
  }

  return 0;
}
