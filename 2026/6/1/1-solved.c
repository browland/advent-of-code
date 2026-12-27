#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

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

struct Lights *pruneEdgeLights(struct Lights *lights) {
  // Create new array of lights which will hold pruned ones
  struct Light **keepLightArr = malloc(lights->size * sizeof(struct Light*));
  struct Light **discardLightArr = malloc(lights->size * sizeof(struct Light*));

  size_t keepIx = 0;
  size_t discardIx = 0;
  for (int ix = 0; ix < lights->size; ix++) {
    struct Light *light = (lights->lights)[ix];
    if (light->numConnections != 4) {
      discardLightArr[discardIx] = light; 
      discardIx++;
    }
    else {
      // Keep this light as it's not at the edge
      keepLightArr[keepIx] = light;
      keepIx++;
    }
  }

  // Early exit if nothing done
  if (discardIx == 0 && keepIx == 0) {
    return NULL;
  }

  // Now go through kept lights and remove connections to the lights which were discarded
  for (int kIx=0; kIx<keepIx; kIx++) {
    struct Light *keptLight = keepLightArr[kIx];
    for (int connIx=0; connIx<(keptLight->numConnections); connIx++) {
      for (int dIx=0; dIx<discardIx; dIx++) {
        
        if (discardLightArr[dIx]->id == keptLight->connections[connIx]) {
          keptLight->numConnections--;
          keptLight->connections[connIx] = -1;
        }
      }
    }
  }
 
  struct Lights *keptLights = malloc(sizeof(struct Lights));
  keptLights->lights = keepLightArr;
  keptLights->size = keepIx+1;
  keptLights->capacity = lights->capacity;

  return keptLights;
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

int main() {
  FILE *fp = fopen("input.txt", "r");
  char buff[1024];
  fgets(buff, 1024, fp);
  char *res = fgets(buff, 1024, fp);

  struct Lights *lights = mkLights();
  do {
    int lightId = getLightId(buff);
    struct Light *light = createLight(buff, lights, lightId);

    res = fgets(buff, 1024, fp);
  } while (res != NULL);

  printf("original lights size %d\n", lights->size);
  struct Lights *prunedLights = pruneEdgeLights(lights);
  struct Lights *tempPrunedLights = prunedLights;
  while(tempPrunedLights->size > 1) {
    printf("new pruned lights size %d\n", tempPrunedLights->size);
    prunedLights = tempPrunedLights;
    tempPrunedLights = pruneEdgeLights(lights);
  }

  printf("central light: %d\n", prunedLights->lights[0]->id);

  return 0;
}

