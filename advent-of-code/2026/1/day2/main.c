#include <stdio.h>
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

// Takes file reads CHAR for CHAR and increments value in integer array using ascii code (int) of the selected character
//
// fptr [file ptr]
// Ptr to opened text file
//
// occurances [ptr to int array]
//  Will use int value of read character to increment int at that location.
//
void count_occurances(FILE *fptr, int *occurances) {

  // fgetc returns an int and not a char
  int c;

  // mens det er fler chars å lese
  while ((c = fgetc(fptr)) != EOF) {
    printf("%d har\n", c);

    occurances[c] ++;

  }
}

// Returns index of char in waypoints list
// If not found return -1
//
// waypoints [constant array of chars]
//  contains waypoints in a list. the order of the list is important and is the source of truth.
//
// c [char]
//  the character we want the index of from waypoints
//
// len_waypoints [int]
//  Length of waypoints list, best of my knowledge this is becuase when passing an array as a function parameter we get something like pointer decay?? where no matter what it ends up as int ** or something. At which point it is not possible to retrieve the original value.
//
// returns [int]
//  if found return index, if not return -1
//
int index_waypoint_char(const char waypoints[], char c, int len_waypoints) {
  // Hvert mulig waypoint
  int i;
  for (i = 0; i < len_waypoints; i++) {

    // const fordi waypoints er definert som const
    // refererer til waypoints fordi vi ikke bruker den som en array og ikke en pointer. ish
    const char way = waypoints[i];

    // compare chars
    if (way == c) {
      return i;
    }
  }
  return -1;
}

// Function that modifies an index and ensures its within the length of the array
//
// index [int]
//  current position
//
// len_waypoints [int]
//   length of array we are working with
//
// amount [int]
// how much to add or subtract from index
//
int modulus_index_helper(int index, int len_waypoints, int amount) {
  return ((index + amount) + len_waypoints) % len_waypoints;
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

  char current = 'r'; // start på rød
  int sum = 0;
  int len_waypoints = sizeof(waypoints);

  printf("%d\n", len_waypoints);

  // Les ut en og en bokstav
  //while ((c = fgetc(fptr)) != EOF) {
  //  int diff = distance_between_waypoints(waypoints, current, c);
  //  //printf("%c og %c har %d\n", current, c, diff);
  //  printf("%d\n", c);
  //  current = c;
  //  sum += diff;
  //}

  // telle waypoints
  int occurances[256] = { [0 ... 255] = -1 };
  count_occurances(fptr, occurances);

  int waypoint_counter = index_waypoint_char(waypoints, 'c', len_waypoints);
  int waypoint_end = modulus_index_helper(waypoint_counter, len_waypoints, -1);

  while (waypoint_counter != waypoint_end) {

  }

  //printf("%zu\n", sizeof(waypoints));
}
