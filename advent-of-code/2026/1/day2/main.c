#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdint.h>

#define MAX_VAL 256

const char waypoints[] = { 'r', 'o', 'y', 'g', 'b', 'v' };

// Given list of waypoints, finds distance to from current to destination with indexes and modulus.
//
// waypoints [ptr to char array]
//  Liste med waypoints som enkelte chars
//
// current_char [char]
//  Hvor robotten står akkuratt nå
//
// destination_char [char]
//  Hvor robotten skal
//
int distance_between_waypoints(const char waypoints[], char current_char, char destination_char) {

  // Finn index til current og destination
  int current_index = -1;
  int destination_index = -1;
  int i;
  for (i = 0; i < 6; i++) {

    char way = waypoints[i];
    //printf("plass %d har bokstav %c\n", i, way);

    // if equal to current waypoint
    if (way == current_char) {
      //printf("%c = %c\n", way, current_char);
      current_index = i;
    }

    // if equal to destination waypoint
    if (way == destination_char) {
      //printf("%c = %c\n", way, destination_char);
      destination_index = i;
    }
  }

  //printf("current index: %d. destination index: %d\n", current_index, destination_index);

  // Trekk destination_index fra current_index
  // Bare anta at de er satt
  int difference = destination_index - current_index;

  //printf("%d\n", difference);

  if (destination_index < 0) {
    difference = 0;
  } else if (difference < 0) {
    difference = (difference + 6) % 6;
  } else if (difference == 0) {
    difference = 6;
  }

  // slags sjekk for om bokstaven er inni listen
  // Hacky løsning, sett output til 0 i etterkant

  //printf("%d\n", difference);

  return difference;
}

void count_occurances(FILE *fptr, int *occurances) {



}

int main(void) {

  // Get challenge input
  FILE *fptr;
  char fil[] = "easy.txt";

  // Open in read
  fptr = fopen(fil, "r");

  // sjekk om åpnet riktig
  if (fptr == NULL) {
    printf("Noe gikk galt.");
  }

  // Masse vars for fil greiene
  int c;
  size_t n = 0;
  char *code;
  struct stat buffer;
  int status;

  // Henter ut fil informasjon
  status = stat(fil, &buffer);

  // Henter ut størrelsen på filen i Bytes.
  long size = (intmax_t)buffer.st_size;

  // Alloker minne for filen
  code = malloc(size);

  //printf("%jd\n", size);

  // start på rød
  char current = 'r';

  // total sum
  int sum = 0;

  // Les ut en og en bokstav
  while ((c = fgetc(fptr)) != EOF) {
    int diff = distance_between_waypoints(waypoints, current, c);
    //printf("%c og %c har %d\n", current, c, diff);
    printf("%d\n", c);
    current = c;
    sum += diff;
  }

  //int diff = distance_between_waypoints(waypoints, 'v', 'b');

  printf("Summen er %d\n", sum);
}
