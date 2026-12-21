#include "ORTH.h"
#include <stdio.h>

// Definition Variablen Eingabe-Array
char chInputArray[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1];
TVL_STR arTVLRaw[NUMBER_OF_ADDENDS];
uint32_t u32NbDontCaresInTVLRaw[NUMBER_OF_ADDENDS];
uint32_t u32NbLinesTVLOrigExp;
uint32_t arCoverageNumbersOrig[NUMBER_OF_FIELDS] = {0};

// Definition Variablen orthogonalisiertes Array (weitere sind lokal in der main-Funktion deklariert)
uint32_t u32NbAddendsTVLOrth = 0U;
uint32_t u32NbLinesTVLOrthExp = 0U;
uint32_t arCoverageNumbersOrth[NUMBER_OF_FIELDS] = {0};

int main(void) 
{
  /************************************************************************************************
  *                                          Eingabe                                              *
  ************************************************************************************************/ 
  // Einlesen der Werte in chInputArray
  #if MANUAL_INPUT
    GetManualInput(chInputArray);
  #else
    GetInputFromTextFile(chInputArray);
  #endif

  // Eingelesenes Array in arTVLRaw schreiben (internes TVL-Format) 
  ConvertTVLFromStringToTVLStruct(arTVLRaw, chInputArray, NUMBER_OF_ADDENDS);

  /************************************************************************************************
  *                                     Orthogonalisierung                                        *
  ************************************************************************************************/                             
  TVL_STR arTVLOrth[NUMBER_OF_FIELDS]; // Array fuer orthogonalisierte TVL, ToDo: Elegantere Loesung der Array-Groesse
  CalcOrthTVL(arTVLOrth, &u32NbAddendsTVLOrth, arTVLRaw);

  /************************************************************************************************                        
  *            Hilfsfunktionen fuer Check: In beiden TVL alle Dont-Cares aufspalten               *
  ************************************************************************************************/
  // Anzahl benoetigter Zeilen, um es ohne Dont-Cares darzustellen, wird berechnet in u32NbLinesTVLOrigExp geschrieben
  GetInfoForTVLExp(&u32NbLinesTVLOrigExp, u32NbDontCaresInTVLRaw, arTVLRaw, NUMBER_OF_ADDENDS);

  // Erweitertes eingegebenes Array berechnen, in welchem alle Dont-Care-Stellen aufgespalten sind.
  // Ergebnis wird in arTVLOrigExpanded geschrieben
  TVL_STR arTVLOrigExpanded[u32NbLinesTVLOrigExp]; // Array mit so vielen Zeilen wie benoetigt
  ExpandTVL(arTVLOrigExpanded, arTVLRaw, NUMBER_OF_ADDENDS);

  // Das Gleiche nun fuer die orthogonalisierte TVL

  // Die orth. TVL als Char darstellen
  char chOrthTVL[u32NbAddendsTVLOrth][NUMBER_OF_VARIABLES + 1]; // orthogonalisierte TVL als char-Array
  for (uint32_t i = 0; i < u32NbAddendsTVLOrth; i++)
  {
    TVL_ToString(&arTVLOrth[i], NUMBER_OF_VARIABLES, chOrthTVL[i]);
  }

  // Fuer orth. TVL: Berechnung der
  // - Anzahl benoetigter Zeilen, um TVL ohne Dont-Cares darzustellen
  // - Anzahl Dont-Care-Stellen in jeder Zeile
  uint32_t aru32NbDontCaresInTVLOrth[u32NbAddendsTVLOrth]; 
  GetInfoForTVLExp(&u32NbLinesTVLOrthExp, aru32NbDontCaresInTVLOrth, arTVLOrth, u32NbAddendsTVLOrth);

  // Erweitertes orthogonalisiertes Array berechnen, in welchem alle Dont-Care-Stellen aufgespalten sind.
  // Ergebnis wird in arTVLOrthExpanded geschrieben
  TVL_STR arTVLOrthExpanded[u32NbLinesTVLOrthExp];
  ExpandTVL(arTVLOrthExpanded, arTVLOrth, u32NbAddendsTVLOrth);

  /************************************************************************************************
  *                   Berechnung und Ausgabe Check Abdeckung und Ueberdeckung                     *
  ************************************************************************************************/
  // Ausgabe der eingegebenen Summanden und der Felder, die sie jeweils abdecken
  PrintTVLAndCoverage(arTVLOrigExpanded, u32NbDontCaresInTVLRaw, NUMBER_OF_ADDENDS, chInputArray, NAME_ORIG_TVL);  // bei der eingegebenen TVL
  PrintTVLAndCoverage(arTVLOrthExpanded, aru32NbDontCaresInTVLOrth, u32NbAddendsTVLOrth, chOrthTVL, NAME_ORTH_TVL); // bei der orthogonalisierten TVL

  // Berechnung und Ausgabe der Anzahl an Ueberdeckungen auf jedem Feld
  PrintNumbersOfCoverage(arCoverageNumbersOrig, arTVLOrigExpanded, u32NbLinesTVLOrigExp, NAME_ORIG_TVL);  // bei der eingegebenen TVL
  PrintNumbersOfCoverage(arCoverageNumbersOrth, arTVLOrthExpanded, u32NbLinesTVLOrthExp, NAME_ORTH_TVL);  // bei der orthogonalisierten TVL

  /************************************************************************************************
  *                          Checks Abdeckung und keine Ueberdeckung                              *
  ************************************************************************************************/
  // Sind exakt die gleichen Felder abgedeckt?
  CoverageCheck(arCoverageNumbersOrig, arCoverageNumbersOrth);

  // Weisen die ternaeren Vektoren der orthogonalisierten TVL keine Ueberdeckungen auf?
  NoIntersectionCheck(arCoverageNumbersOrth);

  // ToDo:
  // Effizientere aber robuste Loesung fuer die Groesse des Arrays bei der Orthogonalisierungsfunktion
  // Orth.-Funktion mit verschiedenen Belegungen durchtesten -> bisher nur fuer eine einzige gemacht da Vergleich bisher noch manuell
  
  // Warten auf Eingabe zum Beenden
  fprintf(stdout, "\nZum Beenden Enter druecken");
  getchar();

  return 0;
}