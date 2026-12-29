#include <stdio.h>

struct line {
  int char_len;
  int faktisk_len;
};

// representere posisjon som rutenett
struct posisjon {
  int rad;
  int kolonne;
};

// Tar en file pointer, bruker en fgetc løkke til å finne første \n karakter og telle karakterer på vei dit. Returnerer et struct som inneholder faktiske karakterer og antall ekstra karaktere som ikke er "synlige"
//
// fp [FILE ptr]
//{
struct line get_line_length(FILE *fp) {

  struct line ut;

  // Morsom behaviour fra C er at disse ikke er zeroa
  // trenger derfor disse eller noe lignende
  // som struct Tuple ut = {0};
  ut.char_len = 0;
  ut.faktisk_len = 0;
  int c;

  while ((c = fgetc(fp)) != EOF) {

    ut.faktisk_len ++;

    // ved newline er man ferdig
    if (c == '\n') {
      break;
    }

    // ellers om det ikke er en annen tulle karakter
    // kanskje bare \r hvem vet
    if ( c < 128 && c != '\r') {
      //printf("fant %d\n", c);
      ut.char_len ++;
    }
  }

  // hemmelig funksjon som putter pekeren tilbake til 0 etter vi har flyttet den frem et par ganger
  rewind(fp);

  // Tuple ut igjen
  return ut;
}

// Ta en rad og kolonne og hent ut karakteren på det stedet. Unngår å lase hele filen inn i minne
//
// FILE [file ptr]
//
// pos [instance of posisjon]
//  representerer hva som skal hentes ut
//
// char_len [int]
//  antall relevant karakter i en linje
//
// faktisk_len [int]
//  antall karakterer + escape greier
//
int get_character(FILE *fp, struct posisjon pos, int faktisk_len) {

  // regne ut hvilken BYTE vi skal ha
  long offset = pos.rad * faktisk_len + pos.kolonne;

  // flytt peker
  if (fseek(fp, offset, SEEK_SET) != 0) {
    return EOF;
  }

  // read from the file
  int c = fgetc(fp);

  // og ikke minst resette pekeren
  rewind(fp);

  return c;

}

// Gitt en posisjon og et mellomrom, sjekk ned og diagonalt etter #. Om begge er sanne (siden den kalles ved funn av #) er det en firkant der. Enkel ass kode, sjekk den ene første den andre ikke no magi
//
// FILE [ptr]
//
// pos nåværende
//
// mellomrom side lengden til firkanten
//
// faktisk_len byte lengden
//
// return 1 om firkant 0 om ikke
//
int sjekk_firkant(
    FILE *fp,
    struct posisjon pos,
    int mellomrom,
    int faktisk_len
) {

  // finn karakter rett under pos
  struct posisjon temp = { .rad = (pos.rad + mellomrom), .kolonne = pos.kolonne };
  int c = get_character(fp, temp, faktisk_len);

  // hvis ikke # ikke mulig firkant
  if (c != '#') {
    return 0;
  }

  // finn diagonal
  // oppdater verdiene på samme linje #hacker
  temp.rad = (pos.rad + mellomrom), temp.kolonne = (pos.kolonne + mellomrom);
  c = get_character(fp, temp, faktisk_len); // smartere kode hadde jeg sluppet denne duplikaten

  // hvis ikke # ikke mulig firkant
  if (c != '#') {
    return 0;
  }

  // om testene er good return 1
  // firkanter økes med det som returneres
  return 1;

}

int main(void) {

  // åpner filen i byte mode
  FILE *fp = fopen("easy.txt", "rb");
  if (!fp) {
    printf("Oops her det gikk det gærent");
    return 0;
  }

  struct posisjon current = { .rad = 0, .kolonne = 0 };
  int mellomrom = 1;
  int firkant = 0;
  struct line linje_lengde = get_line_length(fp);
  struct posisjon candidate_pos = { 0 };

  printf("Linjen er %d bytes lang men har %d brukbare.\n", linje_lengde.faktisk_len, linje_lengde.char_len);

  // read character under pekeren
  int c;
  while ((c = get_character(fp, current, linje_lengde.faktisk_len)) != EOF ) {

    // bryr oss bare om #
    if (c == '#') {

      printf("# på (%d, %d)\n", current.rad, current.kolonne);

      // sjekker fremover til man treffer enden til linjen
      int nabo;
      while (current.kolonne + mellomrom < linje_lengde.char_len) {

        // Sett søkemål til riktig kolonne
        candidate_pos.rad = current.rad;
        candidate_pos.kolonne = current.kolonne + mellomrom;

        // hent ut symbolet
        nabo = get_character(fp, candidate_pos, linje_lengde.faktisk_len);

        // kan nå sjekke om det finnes en firkant ved å kalle firkant metoden
        // nettop fordi vi har nå en "lengde" på en av sidene
        if (nabo == '#') {

          printf("  Nabo %c\n", nabo);

          int debug = sjekk_firkant(fp, current, mellomrom, linje_lengde.faktisk_len);
          printf("  Her var det %d firkanter\n", debug);

          // 1 for firkant 0 for ikke så dette er klink
          firkant += debug;

        }

        // søk neste karakter bortenfor
        mellomrom ++;
      }
    }

    // flytt pekeren uavhengig om det er # der eller ikke
    current.kolonne ++;
    mellomrom = 1;

    // peker hadde pekt på linje endepunkt
    if (current.kolonne == linje_lengde.char_len) {

      // begynn på neste rad fra 0
      current.rad ++;
      current.kolonne = 0;
      

    }
  }

  //firkant = sjekk_firkant(fp, current, 1, linje_lengde.faktisk_len);
  printf("Det er %d firkanter", firkant);

}
