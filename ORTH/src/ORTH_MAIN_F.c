#include "ORTH.h"
#include <stdio.h>
#include <stdlib.h>

char chInputArray[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1];
TVL_STR strTVLRaw[NUMBER_OF_ADDENDS];
uint32_t u32NbDontCaresInTVLRaw[NUMBER_OF_ADDENDS];
uint32_t u32NbLinesTVLExpanded;
TVL_STR strTVLExpanded[NUMBER_OF_ADDENDS];

int main(void) 
{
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

  // Ausgabe des eingelesenen Arrays
  fprintf(stdout, "\nFolgende Werte wurden eingelesen:\n");
  for (int i = 0; i < NUMBER_OF_ADDENDS; i++) 
  {
    fprintf(stdout, "%s\n", chInputArray[i]);
  }

  // Eingelesenes Array ins interne TVL-Format umwandeln
  ConvertStringsToTVL(strTVLRaw, chInputArray);
  // Nur zum Debuggen, ob Konvertierung ins interne TVL-Format klappt
  // fprintf(stdout, "\nErster Summand im TVL-Format:\n%d\n%d\n\n", strTVLRaw->u32Care, strTVLRaw->u32Value);

  fprintf(stdout, "\nAnzahl Zeilen in erweiterter Darstellung: %u\n", u32NbLinesTVLExpanded);

  // Aus TVL-Rohdaten in eine Form ueberfuehren, in dem keine - mehr vorkommen.
  TVL_STR strTVLExpanded[u32NbLinesTVLExpanded]; // Array mit so vielen Zeilen wie benoetigt
  ExpandTVL(strTVLExpanded, strTVLRaw); // Todo: Funktoiniert bisher nur fuer ein - pro Zeile

  fprintf(stdout, "\nTVL in erweiterter Darstellung:\n\n");
  for (int i = 0; i < u32NbLinesTVLExpanded; i++) 
  {
    fprintf(stdout, "%u\n", strTVLExpanded[i].u32Care);
    fprintf(stdout, "%u\n\n", strTVLExpanded[i].u32Value);
  }


  uint32_t arCheckResult[1 << NUMBER_OF_VARIABLES] = {0};
  CheckCoverage(arCheckResult, strTVLExpanded, u32NbLinesTVLExpanded);

  // Checkresults ausgeben
  for (int i = 0; i < (1 << NUMBER_OF_VARIABLES); i++)
  {
    fprintf(stdout, "Abdeckung Original, Feld %d: %u\n", i, arCheckResult[i]);
  }

  
  // Warten auf Eingabe zum Beenden
  fprintf(stdout, "\nZum Beenden Enter druecken");
  getchar();

  return 0;
}