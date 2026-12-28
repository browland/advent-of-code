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
  struct Vector offset;
};

union OpPayload {
  struct AddOp addOp;
  struct BetweenOp betweenOp;
  struct EqualOp equalOp;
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

void pushOp(struct OpVec *opVec, struct Op *op) {
  if (opVec->size == opVec->cap) {
    size_t newCap = opVec->cap * 2;
    opVec->op = realloc(opVec->op, sizeof(struct Op)*newCap);
    opVec->cap = newCap;
  }

  memcpy(opVec + opVec->size, op, sizeof(struct Op));
  opVec->size++;
}

int main() {
  FILE *fp = fopen("input.txt", "r");
  char buff[1024];
  char *out = fgets(buff, 1024, fp);
  while (out != NULL) {
    enum OpType opType = parseOp(buff);
    out = fgets(buff, 1024, fp);
  }

  // QD is +150,-70 from QSTC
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
  struct OpVec *opVec = malloc(10 * sizeof(struct Op));

  pushOp(opVec, &op);

  return 0;
}
