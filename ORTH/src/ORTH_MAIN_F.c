#include "ORTH.h"
#include <stdio.h>

// Definition Variablen Eingabe-Array
char chInputArray[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1];
TVL_STR strTVLRaw[NUMBER_OF_ADDENDS];
uint32_t u32NbDontCaresInTVLRaw[NUMBER_OF_ADDENDS];
uint32_t u32NbLinesTVLOrigExp;
uint32_t arCoverageNumbersOrig[1 << NUMBER_OF_VARIABLES] = {0};
uint32_t u32NbLinesPerAddendTVLExp[NUMBER_OF_ADDENDS];


// Definition Variablen orthogonalisiertes Array
TVL_STR strCleanedArray[NUMBER_OF_ADDENDS];
uint32_t u32LengthOfOrth = 0;
uint32_t u32NbLinesTVLOrthExp;

uint32_t arCoverageNumbersOrth[1 << NUMBER_OF_VARIABLES] = {0};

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

  // Eingelesenes Array in strTVLRaw schreiben (internes TVL-Format) 
  // Anzahl benoetigter Zeilen, um es ohne Dont-Cares darzustellen, wird berechnet in u32NbLinesTVLOrigExp geschrieben
  ConvertStringsToTVL(strTVLRaw, &u32NbLinesTVLOrigExp, u32NbDontCaresInTVLRaw, NUMBER_OF_ADDENDS, chInputArray);

  /************************************************************************************************
  *                               Orthogonalisierung                                              *
  ************************************************************************************************/                             
  TVL_STR strTVLOrth[1 << NUMBER_OF_ADDENDS]; // Array fuer orthogonalisierte TVL, ToDo: Elegantere Loesung der Array-Groesse
  CalcOrthTVL(strTVLOrth, &u32LengthOfOrth, strTVLRaw);

  /************************************************************************************************                        
  *        Hilfsfunktionen fuer Check: In beiden TVL alle Dont-Cares aufspalten                   *
  ************************************************************************************************/

  // Eingegebene TVL durch Aufspalten aller Dont-Care-Stellen erweitern. Ergebnis wird in strTVLOrigExpanded geschrieben
  TVL_STR strTVLOrigExpanded[u32NbLinesTVLOrigExp]; // Array mit so vielen Zeilen wie benoetigt
  ExpandTVL(strTVLOrigExpanded, strTVLRaw, NUMBER_OF_ADDENDS);

  // Das Gleiche nun fuer die orthogonalisierte TVL

  // ToDo: Hier wird es noch sehr umstaendlich umgesetzt:
  // Die TVL wird in char-Array gewandelt, damit man dann spaeter die Funktion ConvertStringsToTVL fuer die Berechnung
  // der Anzahl Dont-Cares etc. verwenden kann. s. Todo unten
  char chOrthTVL[u32LengthOfOrth][NUMBER_OF_VARIABLES + 1]; // orthogonalisierte TVL als char-Array
  for (uint32_t i = 0; i < u32LengthOfOrth; i++)
  {
    TVL_ToString(&strTVLOrth[i], NUMBER_OF_VARIABLES, chOrthTVL[i]);
  }

  // Anzahl Dont-Care-Stellen in jeder Zeile der orthogonalisierten TVL initialisieren
  uint32_t aru32NbDontCaresInTVLOrth[u32LengthOfOrth]; 
  for (uint32_t i = 0; i < u32LengthOfOrth; i++)
  {
    aru32NbDontCaresInTVLOrth[i] = 0U;
  }
  
  // ToDo: Das Berechnen der Zeilen der erweiterten TVL und der Dont Cares wird aktuell in der Funktion ConvertStringsToTVL mitgemacht
  // Diese wird schon fuer die originale TVL genutzt, wo man die Daten als Strings einliest. Geht ueber eine noch zu implementierende entsprechende Unterfunktion schoener 
  TVL_STR arDummyTVL[1 << NUMBER_OF_ADDENDS]; // Ergebnis der folgenden Zeile nicht fuer TVL nutzen, da man die bereits hat
  ConvertStringsToTVL(arDummyTVL, &u32NbLinesTVLOrthExp, aru32NbDontCaresInTVLOrth, u32LengthOfOrth, chOrthTVL); // u32NbLinesTVLOrthExp, u32NbDontCaresInTVLOrth berechnen

  // Erweitertes orthogonalisiertes Array berechnen, in welchem alle Dont-Care-Stellen aufgespalten sind.
  // Ergebnis wird in arTVLOrthExpanded geschrieben
  TVL_STR arTVLOrthExpanded[u32NbLinesTVLOrthExp];
  ExpandTVL(arTVLOrthExpanded, strTVLOrth, u32LengthOfOrth);

  /************************************************************************************************
  *                      Berechnung und Ausgabe Abdeckung und Ueberdeckung                        *
  ************************************************************************************************/

  // Ausgabe der eingegebenen Summanden und der Felder, die sie jeweils abdecken
  PrintInputAndCoverage(strTVLOrigExpanded, u32NbDontCaresInTVLRaw, NUMBER_OF_ADDENDS, chInputArray, NAME_ORIG_TVL); // bei der eingegebenen TVL
  PrintInputAndCoverage(arTVLOrthExpanded, aru32NbDontCaresInTVLOrth, u32LengthOfOrth, chOrthTVL, NAME_ORTH_TVL);    // bei der orthogonalisierten TVL

  // Berechnung und Ausgabe der Anzahl an Ueberdeckungen auf jedem Feld
  PrintNumbersOfCoverage(arCoverageNumbersOrig, strTVLOrigExpanded, u32NbLinesTVLOrigExp, NAME_ORIG_TVL);  // bei der eingegebenen TVL
  PrintNumbersOfCoverage(arCoverageNumbersOrth, arTVLOrthExpanded, u32NbLinesTVLOrthExp, NAME_ORTH_TVL);   // bei der orthogonalisierten TVL

  /************************************************************************************************
  *                          Checks Abdeckung und keine Ueberdeckung                              *
  ************************************************************************************************/
  // Sind exakt die gleichen Felder abgedeckt?
  CoverageCheck(arCoverageNumbersOrig, arCoverageNumbersOrth);

  // Weisen die ternaeren Vektoren der orthogonalisierten TVL keine Ueberdeckungen auf?
  NoOverlapCheck(arCoverageNumbersOrth);

  // ToDo:
  // Effiziente und robuste Loesung fuer die Groesse des Arrays bei der Orthogonalisierungsfunktion
  // Orth.-Funktion mit verschiedenen Belegungen durchtesten -> bisher nur fuer eine einzige gemacht da Vergleich bisher noch manuell
  
  // Warten auf Eingabe zum Beenden
  fprintf(stdout, "\nZum Beenden Enter druecken");
  getchar();

  return 0;
}