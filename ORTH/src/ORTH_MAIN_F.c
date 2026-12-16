#include "ORTH.h"
#include <stdio.h>

char chInputArray[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1];
TVL_STR strTVLRaw[NUMBER_OF_ADDENDS];
uint32_t u32NbDontCaresInTVLRaw[NUMBER_OF_ADDENDS];
uint32_t u32NbLinesTVLExpanded;
TVL_STR strTVLExpanded[NUMBER_OF_ADDENDS];
uint32_t arCoverageNumbers[1 << NUMBER_OF_VARIABLES] = {0};
uint32_t u32NbLinesPerAddendTVLExp[NUMBER_OF_ADDENDS];
TVL_STR strTVLOrthogonalized[NUMBER_OF_ADDENDS];

TVL_STR strCleanedArray[NUMBER_OF_ADDENDS];

int main(void) 
{

#if MANUAL_INPUT  
  printf("Ausdruecke xk xk-1 ... x1 x0 eingeben, z.B. 110-\n\n");

  // Eingabe der Werte und Ueberpruefung ob Eingabe gueltig
  int32_t i32InputErrorCode = i32ReadInputAndCheckValidity();

  if (i32InputErrorCode == 2)
  {
    fprintf(stdout, "\nFehler bei der Eingabe, nur 0, 1 und - sind erlaubt. Zum Beenden Enter druecken");
    getchar();
    return 2;
  }
  else if (i32InputErrorCode == 1)
  {
    fprintf(stdout, "\nFehler bei der Eingabe, nicht genug Zeichen. Zum Beenden Enter druecken");
    getchar();
    return 1;
  }
#else
  // Werte aus .txt-File einlesen.
  FILE *f = fopen("..\\src\\Input.txt", "r");
  if (!f)
  {
    fprintf(stdout, "\nFehler .txt-file nicht gefunden. Zum Beenden Enter druecken");
    getchar();
    return 3;
  }

  // Daten ins Array kopieren
  for (int i = 0; i < NUMBER_OF_ADDENDS; i++)
  {
    if (NUMBER_OF_VARIABLES == 4)
    {
      fscanf(f, "%4s", chInputArray[i]);
    }
    else
    {
      fprintf(stdout, "\nFehler Auslesen aus Textfile geht nur wenn NUMBER_OF_VARIABLES auf 4 eingestellt. Zum Beenden Enter druecken");
      getchar();
      return 4;
    }
  }
#endif

  // Eingelesenes Array ins interne TVL-Format umwandeln
  ConvertStringsToTVL(strTVLRaw, chInputArray);

  // Aus TVL-Rohdaten in eine Form ueberfuehren, in dem keine - mehr vorkommen.
  TVL_STR strTVLExpanded[u32NbLinesTVLExpanded]; // Array mit so vielen Zeilen wie benoetigt
  ExpandTVL(strTVLExpanded, strTVLRaw, NUMBER_OF_ADDENDS);

  // Ausgabe der eingegebenen Summanden und der Felder, die sie jeweils abdecken
  PrintInputAndCoverage(strTVLExpanded, u32NbDontCaresInTVLRaw, chInputArray);

  // Ausgabe der Anzahl an Ueberdeckungen auf jedem Feld bei der eingegebenen TVL
  PrintNumbersOfCoverage(arCoverageNumbers, strTVLExpanded, u32NbLinesTVLExpanded);

  // Orthogonalisierung berechnen
  uint32_t u32LengthOfOrth = 0;
  CalcOrthTVL(strTVLOrthogonalized, &u32LengthOfOrth, strTVLRaw);

  // Ausgabe orthogonalisierte TVL
  char chOrthTVLOut[u32LengthOfOrth][NUMBER_OF_VARIABLES + 1];
  fprintf(stdout, "Orthogonalisierte TVL, Werte und jeweils abgedeckte Felder:\n");
  for (uint32_t i = 0; i < u32LengthOfOrth; i++)
  {
    TVL_ToString(&strTVLOrthogonalized[i], NUMBER_OF_VARIABLES, chOrthTVLOut[i]);
    fprintf(stdout, "Zeile %u: %s\n", (i+1), chOrthTVLOut[i]);
  }

  // todo:
  // Orth.-Funktion mit verschiedenen Belegungen durchtesten -> bisher nur fuer eine einzige gemacht da Vergleich bisher noch manuell
  // Checks fuer orthogonalisierte TVL. 
  // Die Funktionen ConvertStringsToTVL, ExpandTVL etc. muessen dazu ggf. noch leicht angepasst werden,
  // weil dort "hart" kodiert mit NUMBER_OF_ADDENDS gearbeitet wird  

  
  // Warten auf Eingabe zum Beenden
  fprintf(stdout, "\nZum Beenden Enter druecken");
  getchar();

  return 0;
}