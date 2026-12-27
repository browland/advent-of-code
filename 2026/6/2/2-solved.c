#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define TOP_ROW 1
#define RIGHTMOST_COL 2
#define BOTTOM_ROW 3
#define LEFTMOST_COL 4

#define LIGHTS_PER_ROW 41

struct Light {
  int id;
  int numConnections;
  int *connections;
  int connectionsCapacity;
};

// vector of Light objects
struct Lights {
  size_t size;
  size_t capacity;
  struct Light **lights;
};

struct Path {
  size_t size;
  size_t capacity;
  struct Light **lights;
};

struct Lights *mkLights() {
  size_t lightsCapacity = 1024;
  struct Lights *lights = malloc(sizeof(struct Lights));
  struct Light **lightsArray = malloc(lightsCapacity * sizeof(struct Light*));
  lights->size = 0;
  lights->lights = lightsArray;
  lights->capacity = lightsCapacity;
  return lights;
}

struct Light *mkLight(int id) {
  struct Light *light = malloc(sizeof(struct Light));
  light->id = id;
  light->numConnections = 0;
  light->connectionsCapacity = 10;
  light->connections = malloc(light->connectionsCapacity * sizeof(int)); 
  return light;
}

void addLight(struct Lights *lights, struct Light *light) {
  if (lights->size == lights->capacity) {
    size_t newCap = lights->capacity * 2;
    lights->lights = realloc(lights->lights, newCap * sizeof(struct Light*));
    lights->capacity = newCap;
  }

  (lights->lights)[lights->size] = light;
  lights->size = lights->size + 1;
}

bool containsLight(struct Lights *lights, int lightId) {
  for (int ix = 0; ix<lights->size; ix++) {
    struct Light *light = lights->lights[ix];
    if (light->id == lightId) {
      return true;
    }
  }
  return false;
}

bool pathContainsLight(struct Path *path, int lightId, size_t limitIx) {
  for (int ix = 0; ix<path->size && ix<limitIx; ix++) {
    struct Light *light = path->lights[ix];
    if (light->id == lightId) {
      return true;
    }
  }
  return false;
}

bool hasConnection(struct Light *light, int connectedLightId) {
  for (size_t connIx = 0; connIx < light->numConnections; connIx++) {
    if (light->connections[connIx] == connectedLightId) {
      return true;
    }
  }
  return false;
}

struct Light* getLight(struct Lights *lights, int lightId) {
  for (size_t ix = 0; ix<lights->size; ix++) {
    struct Light *light = lights->lights[ix];
    if (light->id == lightId) {
      return light;
    }
  }
  printf("ERROR: No light exists: %d\n", lightId);
  exit(-1);
}

void addConnection(struct Lights *lights, struct Light *light, int connectedLightId) {
  if (hasConnection(light, connectedLightId)) {
    return;
  }

  light->numConnections++;

  if (light->numConnections >= light->connectionsCapacity) {
    size_t newCapacity = light->connectionsCapacity*2;
    light->connectionsCapacity = newCapacity;
    light->connections = realloc(light->connections, newCapacity * sizeof(int)); 
  }

  light->connections[light->numConnections-1] = connectedLightId;

  // Deal with reverse connection
  struct Light *connectedLight;
  if (! containsLight(lights, connectedLightId)) {
    connectedLight = mkLight(connectedLightId);
    addLight(lights, connectedLight);
  }
  else {
    connectedLight = getLight(lights, connectedLightId);
  }

  addConnection(lights, connectedLight, light->id);
}

int getLightId(char *line) {
  char *dash = strstr(line, "-");
  int dashPos = dash - line;
  char *lightIdChars = malloc(dashPos * sizeof(char*) + 1); 
  memcpy(lightIdChars, line, dashPos);
  lightIdChars[dashPos] = '\0';
  return (int)strtol(lightIdChars, NULL, 10);
}

void printLights(struct Lights *lights) {
  for (int i=0; i<lights->size; i++) {
    struct Light *light = lights->lights[i];
    printf("Light id %d, with %d connections\n", light->id, light->numConnections);
  }
}

struct Light *createLight(char *line, struct Lights *lights, int lightId) {
  char *dash = strstr(line, "-");
  int dashPos = dash - line;
  char digitBuff[1024];
  int digitPos = 0;

  struct Light *light;
  if (! containsLight(lights, lightId)) {
    light = mkLight(lightId);
    addLight(lights, light);
  }
  else {
    light = getLight(lights, lightId);
  }

  for (int i=dashPos+1; i<strlen(line); i++) {
    char c = line[i];
    if (c != ',') {
      digitBuff[digitPos++] = c;
    }
    else {
      digitBuff[digitPos] = '\0';
      int connId = (int)strtol(digitBuff, NULL, 10);
      addConnection(lights, light, connId);
      digitPos = 0;
    }
  }

  // remaining digit after last comma
  if (digitPos > 0) {
    digitBuff[digitPos] = '\0';
    int connId = (int)strtol(digitBuff, NULL, 10);
    addConnection(lights, light, connId);
  }

  return light;
}

struct Lights *readLights() {
  FILE *fp = fopen("input.txt", "r");
  char buff[1024];
  char *res = fgets(buff, 1024, fp);

  struct Lights *lights = mkLights();
  do {
    int lightId = getLightId(buff);
    struct Light *light = createLight(buff, lights, lightId);

    res = fgets(buff, 1024, fp);
  } while (res != NULL);

  return lights;
}

bool isCorner(size_t rowIx, size_t colIx) {
  return ((rowIx == 0 && colIx == 0) || (rowIx == LIGHTS_PER_ROW-1 && colIx == 0)
     || (rowIx == 0 && colIx == LIGHTS_PER_ROW-1) || (rowIx == LIGHTS_PER_ROW-1 && colIx == LIGHTS_PER_ROW-1));
}

bool fitsCorner(struct Light *candidateLight, size_t rowIx, size_t colIx) {
  if (! isCorner(rowIx, colIx)) {
    return false;
  }

  return candidateLight->numConnections == 2;
}

int isBoundary(size_t rowIx, size_t colIx) {
  if (isCorner(rowIx, colIx)) {
    return -1;
  }

  // check for inner cell
  if (rowIx > 0 && rowIx < LIGHTS_PER_ROW-1 && colIx > 0 && colIx < LIGHTS_PER_ROW-1) {
    return -1;
  }

  if (rowIx == 0) {
    return TOP_ROW;
  } else if (colIx == 0) {
    return LEFTMOST_COL;
  } else if (rowIx == LIGHTS_PER_ROW-1) {
    return BOTTOM_ROW;
  } else if (colIx == LIGHTS_PER_ROW-1) {
    return RIGHTMOST_COL;
  } else {
    return -1;
  }
}

bool fitsBoundary(struct Light *candidateLight, size_t rowIx, size_t colIx, int **grid) {
  if (isCorner(rowIx, colIx)) {
    return false;
  }

  int edge = isBoundary(rowIx, colIx);
  if (edge == -1) {
    return false;
  }

  if (candidateLight->numConnections != 3) {
    return false;
  }

  // Check for a matching connection to the left or above (grid filled in
  // this direction)
  for (size_t connIx = 0; connIx<3; connIx++) {
    int connectionId = candidateLight->connections[connIx];
    
    switch(edge) {
      case TOP_ROW:
        if (grid[rowIx][colIx-1] == connectionId) {
          return true;
        }
        continue;
      case LEFTMOST_COL:
        if (grid[rowIx-1][colIx] == connectionId) {
          return true;
        }
        continue;
      case RIGHTMOST_COL:
        if (grid[rowIx-1][colIx] == connectionId) {
          return true;
        }
        continue;
      case BOTTOM_ROW:
        if (grid[rowIx][colIx-1] == connectionId) {
          return true;
        }
        continue;
    }
  }
  return false;
}

bool fitsInner(struct Light *candidateLight, size_t rowIx, size_t colIx, int **grid) {
  if (isCorner(rowIx, colIx)) {
    return false;
  }

  if (isBoundary(rowIx, colIx) != -1) {
    return false;
  }

  if (candidateLight->numConnections != 4) {
    return false;
  }


  // Check for a matching connection to the left AND above (grid filled in
  // this direction)
  size_t numConnectionsFound = 0;
  for (size_t connIx = 0; connIx<4; connIx++) {
    int connectionId = candidateLight->connections[connIx];
    
    if (grid[rowIx][colIx-1] == connectionId || grid[rowIx-1][colIx] == connectionId) {
      numConnectionsFound++;
    }
  }
  return numConnectionsFound == 2;
}

void placeLight(struct Path *path, struct Light *light, int *gridRow, size_t colIx) {
  if (path->size == path->capacity) {
    size_t newCap = path->capacity * 2;
    path->lights = realloc(path->lights, newCap*sizeof(struct Light*));
    path->capacity = newCap;
  }

  path->lights[path->size] = light;
  path->size++;
  gridRow[colIx] = light->id;
}

char *connectionsToString(int numConnections, int *connections) {
  char *buff = malloc(250 * sizeof(char));
  if (numConnections == 0) {
    printf("ERROR 0 connxns\n");
    exit(-1);
  }
  else if (numConnections == 1) {
    sprintf(buff, "%d", connections[0]); 
  } else if (numConnections == 2) {
    sprintf(buff, "%d, %d", connections[0], connections[1]); 
  } else if (numConnections == 3) {
    sprintf(buff, "%d, %d, %d", connections[0], connections[1], connections[2]);  
  } else if (numConnections == 4) {
    sprintf(buff, "%d, %d, %d, %d", connections[0], connections[1], connections[2], connections[3]);  
  } else {
    printf("ERROR unknown connxns %d\n", numConnections);
    exit(-1);
  }
  return buff;
}

void dumpLights(struct Lights *lights) {
  size_t numLights = lights->size;
  for (size_t i=0; i<numLights; i++) {
    struct Light *light = lights->lights[i];
    char *connectionsStr = connectionsToString(light->numConnections, light->connections);
    printf("Light %d with numConnections %d and connections %s\n", light->id, light->numConnections, connectionsStr);
  }
}

void dumpPath(struct Path *path) {
  size_t numCompleteRows = path->size / LIGHTS_PER_ROW;
  size_t numColsOnLastRow = path->size - (numCompleteRows * LIGHTS_PER_ROW);
  printf("Complete rows: %d, cols on current row: %d\n", numCompleteRows, numColsOnLastRow);

  printf("PATH: [");
  size_t numLights = path->size;
  for (size_t i=0; i<numLights; i++) {
    struct Light *light = path->lights[i];
    printf("%d,", light->id);
  }
  printf("]\n");
}

// Returns -1 if the current path cannot continue
size_t nextCell(struct Lights *lights, struct Path *path, size_t rowIx, size_t colIx, int **grid, int depth) {
  if (rowIx == -1 || colIx == -1) {
    return 0;
  }

  // Report progress as we're within expensive recursion
  printf("\r\33[2KFitting grid ... completed %d lights out of %d", depth, LIGHTS_PER_ROW*LIGHTS_PER_ROW);
  fflush(stdout);

  //dumpPath(path);

  // Work out next row, col ready for recursion
  int nextRowIx = 0;
  if (colIx == LIGHTS_PER_ROW-1) {
    if (rowIx == LIGHTS_PER_ROW-1) {
      nextRowIx = -1;
    }
    else {
      nextRowIx = rowIx+1;
    }
  }
  else {
    nextRowIx = rowIx;
  }

  int nextColIx = 0;
  if (colIx == LIGHTS_PER_ROW-1) {
    if (rowIx == LIGHTS_PER_ROW-1) {
      nextColIx = -1;
    }
    else {
      nextColIx = 0;
    }
  }
  else {
    nextColIx = colIx+1;
  }

  // Loop through available lights and place light iff it fits here
  struct Light **lightArr = lights->lights;
  for (size_t lightIx = 0; lightIx<lights->size; lightIx++) {
    struct Light *candidateLight = lightArr[lightIx];
    if (! pathContainsLight(path, candidateLight->id, depth)) {
      if (fitsCorner(candidateLight, rowIx, colIx)) {
        placeLight(path, candidateLight, grid[rowIx], colIx);
        size_t furtherPathAvail = nextCell(lights, path, nextRowIx, nextColIx, grid, depth+1);
        if (furtherPathAvail == 0) {
          return 0;
        }
        else {
          // recursed path from here could not be satisfied; try next
          continue;
        }
      }
      else if (fitsBoundary(candidateLight, rowIx, colIx, grid)) {
        placeLight(path, candidateLight, grid[rowIx], colIx);
        size_t furtherPathAvail = nextCell(lights, path, nextRowIx, nextColIx, grid, depth+1);
        if (furtherPathAvail == 0) {
          return 0;
        }
        else {
          continue;
        }
      }
      else if (fitsInner(candidateLight, rowIx, colIx, grid)) {
        placeLight(path, candidateLight, grid[rowIx], colIx);
        size_t furtherPathAvail = nextCell(lights, path, nextRowIx, nextColIx, grid, depth+1);
        if (furtherPathAvail == 0) {
          return 0;
        }
        else {
          continue;
        }
      }
   }
  }
  path->size = path->size-1;
  return -1;
}

struct Path *mkPath() {
  struct Path *path = malloc(sizeof(struct Path));
  size_t pathCap = 25;
  struct Light **lightsPath = malloc(25 * sizeof(struct Light*));
  path->lights = lightsPath;
  path->size = 0;
  path->capacity = pathCap;
  return path;
}

int **fitToGridRecurse(struct Lights *lights) {
  struct Path *path = mkPath();

  // 41 lights on each row; 41 rows
  int **grid = malloc(LIGHTS_PER_ROW * sizeof(int*));

  for (size_t rowIx = 0; rowIx<LIGHTS_PER_ROW; rowIx++) {
    int *row = malloc(LIGHTS_PER_ROW * sizeof(int));
    grid[rowIx] = row;
  }

  // Original array of lights to place
  struct Light **lightArr = lights->lights;

  nextCell(lights, path, 0, 0, grid, 0);
  printf("\n");  // clear line used for progress within nextCell()
  return grid;
}

struct Coords {
  size_t row;
  size_t col;
};

struct Coords *rotate(struct Coords *coords, size_t rotateTimes) {
  // rotations = 90 degree clockwise rotations

  struct Coords *tempCoords = coords;
  size_t newRow;
  size_t newCol;
  tempCoords = malloc(sizeof(struct Coords)); 

  switch(rotateTimes) {
    case 0:
      tempCoords->row = coords->row;
      tempCoords->col = coords->col;
      break;
    case 1:
      tempCoords->row = coords->col;
      tempCoords->col = LIGHTS_PER_ROW - (coords->row) - 1;
      break;
    case 2:
      tempCoords->row = LIGHTS_PER_ROW - (coords->row) - 1;
      tempCoords->col = LIGHTS_PER_ROW - (coords->col) - 1;
      break;
    case 3:
      tempCoords->row = LIGHTS_PER_ROW - (coords->col) - 1;
      tempCoords->col = coords->row;
      break;
  }
  return tempCoords;
}

struct Coords *doFlip(struct Coords *coords) {
  size_t newRow = coords->row;
  size_t newCol = LIGHTS_PER_ROW - (coords->col) - 1;

  struct Coords *newCoords = malloc(sizeof(struct Coords)); 
  newCoords->row = newRow;
  newCoords->col = newCol;

  return newCoords;
}

void checkTranslation(int **grid, size_t rotateTimes, bool flip) {
  printf("Trying rotations: %d and flip: %b\n", rotateTimes, flip);
  for (size_t rowIx=0; rowIx<LIGHTS_PER_ROW; rowIx++) {
    for (size_t colIx=0; colIx<LIGHTS_PER_ROW; colIx++) {
      struct Coords coords;
      coords.col = colIx;
      coords.row = rowIx;
      struct Coords *translatedCoords;
      if (flip) {
        translatedCoords = doFlip(&coords);
      }
      else {
        translatedCoords = &coords;
      }
      translatedCoords = rotate(translatedCoords, rotateTimes);

      size_t transRow = translatedCoords->row;
      size_t transCol = translatedCoords->col;
      
      int lightId = grid[rowIx][colIx];
      if (lightId == 1 || lightId == 2 || lightId == 3) {
        printf("Light id %d is at (%d,%d)\n", lightId, transRow, transCol);
      }
    }
  }
}

int main() {
  struct Lights *lights = readLights();
  //dumpLights(lights);

  printf("original lights size %d\n", lights->size);
  int **grid = fitToGridRecurse(lights);

  // grid is now complete but we need to find the correct rotation to
  // satisfy:
  // light 1 is at 47,30
  // light 2 is at 29,59
  // light 3 is at 56,35
  // First just print co-ords of where these are.
  checkTranslation(grid, 0, true);
  checkTranslation(grid, 1, true);
  checkTranslation(grid, 2, true);
  checkTranslation(grid, 3, true);
  checkTranslation(grid, 0, false);
  checkTranslation(grid, 1, false);
  checkTranslation(grid, 2, false);
  checkTranslation(grid, 3, false);

  // By inspection, the grid we fitted only needs a translation operation
  for (size_t rowIx=0; rowIx<LIGHTS_PER_ROW; rowIx++) {
    for (size_t colIx=0; colIx<LIGHTS_PER_ROW; colIx++) {
      int lightId = grid[rowIx][colIx];
      if (lightId == 2026) {
        printf("light 2026 has coords (%d,%d) so solution should be (%d,%d)\n", rowIx, colIx, rowIx+20, colIx+26);
      }
    }
  }

  return 0;
}

