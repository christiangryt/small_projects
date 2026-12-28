#include <stdio.h>

struct Tuple {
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
struct Tuple get_line_length(FILE *fp) {

  struct Tuple ut;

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
int get_character(FILE *fp, struct posisjon pos, int char_len, int faktisk_len) {

  // regne ut hvilken BYTE vi skal ha
  long offset = pos.rad * faktisk_len + pos.kolonne;

  // read from the file
  int c = fgetc(fp);

  // og ikke minst resette pekeren
  rewind(fp);

  return c;

}

int main(void) {

  // åpner filen i byte mode
  FILE *fp = fopen("easy.txt", "rb");
  if (!fp) {
    printf("Oops her det gikk det gærent");
    return 0;
  }

  struct Tuple tet = get_line_length(fp);
  printf("Linjen er %d bytes lang men har %d brukbare.\n", tet.faktisk_len, tet.char_len);

  struct posisjon tt = { .rad = 16, .kolonne = 0 };
  int dd = get_character(fp, tt, tet.char_len, tet.faktisk_len);
  printf("På kolonne %d og rad %d ligger karakteren %c\n", tt.kolonne, tt.rad, dd);

}
