#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Høyeste verdi i challenge set
#define MAX_VAL 1000
#define NUMBER_OF_CANDIDATES 3

//  funksjon sammenligner et tall med en array med 3 tall.
//  anta at 0 er tom (fordi jeg skipper 0)
//
// ID [int]
//  ID / index til tallet som skal sammenlignes
//
// candidate_table [ptr to int array]
//  array array_len antall elementer med hittil høyeste/laveste verdiene i lista
//
// occurances_table [ptr to int array]
//  array med index til antall occurances
//
void compare_to_array(int ID, int *candidate_table, int *occurances_table) {

  //loop over candidate array
  int i;
  for (i = 0; i < NUMBER_OF_CANDIDATES; i++) {

    // Hent occurances fra gitt ID
    // Hente hver loop siden man kan endre ID underveis
    int candidate_occurances_from_ID = occurances_table[ID];

    // Hent veriden fra plass i
    int plass_ID = candidate_table[i];
    int occurances_at_plass = 0;

    if (plass_ID >= 0) {
      occurances_at_plass = occurances_table[plass_ID];
    }

    printf("%d: ID is %d\n", i, plass_ID);

    printf("    %d < %d\n", occurances_at_plass, candidate_occurances_from_ID);

    // hvis ingen ID => ledig plass
    if (plass_ID == -1) {

      printf("Puttet %d inn på plass %d\n", ID, i);

      candidate_table[i] = ID;

      // finished
      return;

    }    // Hvis mulig verdi bedre enn laget verdi
    else if (candidate_occurances_from_ID < occurances_at_plass) {

      printf("Byttet %d med %d\n", plass_ID, ID);

      int prev = plass_ID;

      candidate_table[i] = ID;

      // endre verdien av { verdi } for mindre kode
      // Usikkert om det er nødvendig å ha lagre som prev
      ID = prev;
    }
    else {
      //printf("%d har %d\n", table[i], table_index[i]);
    }
  }
}

// merge sort implementasjon
//
// n [int]
//  hvor lang er listen
//
// X [array ptr]
//  liste med tall å sortere
//void merge(int n, int *X[]) {
//
//  // 2 elementer
//  if (n == 2) {
//
//    // i feil rekkefølge
//    if (X[0] > X[1]) {
//
//    }
//    int T = X[0];
//    
//
//  }
//
//}

// Given file pointer with challenge content and an array for writing IDs
// Uses MAX_VAL for length of occurances
void count_occurances(FILE *fptr, int *occurances) {

  // read data into this
  char line[256];

  // While file has more data
  while (fgets(line, sizeof(line), fptr) != NULL) {

    // Gjør om til int (long)
    long n = strtol(line, NULL, 10);

    // Increment
    occurances[n] ++;
  }
}

int main(void) {

  // Get challenge input
  FILE *fptr;

  // Open in read
  fptr = fopen("easy.txt", "r");

  // sjekk om åpnet riktig
  if (fptr == NULL) {
    printf("Noe gikk galt.");
  }

  // Aldri mer enn MAX_VAL unike elementer
  // Nullstill minne som ligger i table
  int table[MAX_VAL] = { [0 ... MAX_VAL-1] = 0};

  // int array og clear minne som er der
  // en array med count og en med faktisk ID?
  // 0 index høyest
  int topp[NUMBER_OF_CANDIDATES] = { [0 ... NUMBER_OF_CANDIDATES-1] = -1 };

  count_occurances(fptr, table);

  // Loop over innhold og finn største/minste
  // eventuelt sorterings algoritme om jeg gidder
  int i;
  for (i = 100; i < MAX_VAL; i++) {

    int var = table[i];
    printf("ID %d has %d\n", i, var);

    if (var > 0) {
      compare_to_array(i, topp, table);
    }
  }

  // printe topp array
  int output = 1;
  for (i = 0; i < NUMBER_OF_CANDIDATES; i++) {

    int pp = topp[i];
    int pp_verdi = table[pp];

    output = output * pp;

    printf("%d\n", output);
  }

  return 0;
}
