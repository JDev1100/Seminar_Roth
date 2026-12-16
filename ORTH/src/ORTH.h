#include <stdint.h>
#include <stdbool.h>

#define INPUT_FILE_NAME "Input.txt"
#define MANUAL_INPUT 0        // 1 um Matrix aus Textdatei auszulesen, 0 um Matrix manuell einzugeben 

#define NUMBER_OF_VARIABLES 4U // Anzahl Eingaenge der Funktion
#define NUMBER_OF_ADDENDS 4U   // Max. Anzahl Ausdruecke, die verodert werden

#define ONES_MASK ((1U << NUMBER_OF_VARIABLES) - 1) // Bit-Maske der Laenge NUMBER_OF_VARIABLES mit Einsen

typedef struct TVL_STRUCT
{
  uint32_t u32Care;
  uint32_t u32Value;
} TVL_STR;


extern char chInputArray[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1]; // Array fuer Input als Char
extern TVL_STR strTVLRaw[NUMBER_OF_ADDENDS];                          // Array fuer Input als TVL (roh)
extern uint32_t u32NbDontCaresInTVLRaw[NUMBER_OF_ADDENDS];            // Array Anzahl dont cares in der jeweiligen Zeile der rohen TVL
extern uint32_t u32NbLinesTVLExpanded;                                // Anzahl Zeilen fuer expandierte TVL (d.h. TVL in Darstellung ohne -)
extern TVL_STR strTVLExpanded[NUMBER_OF_ADDENDS];                     // Array Input als TVL (dont cares sind auf jeweils zwei Ausdruecke erweitert)

extern uint32_t arCoverageNumbers[1 << NUMBER_OF_VARIABLES];

extern TVL_STR strTVLOrthogonalized[NUMBER_OF_ADDENDS];

extern TVL_STR strCleanedTVL[NUMBER_OF_ADDENDS];

// Funktion fuer Eingabe der Werte. Beschreibt globale Variable, Return-Wert ist ein Fehlercode.
int32_t i32ReadInputAndCheckValidity(void);

// Funktion zum Konvertieren des Arrays mit den Strings in ein Array mit TVL_STR
void ConvertStringsToTVL(TVL_STR arOut[NUMBER_OF_ADDENDS], const char arIn[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1]);

// Funktion zum Umwandeln der TVL-Rohdaten in eine Form, in der keine dont cares mehr vorkommen
void ExpandTVL(TVL_STR *arOut, TVL_STR *arIn, uint32_t u32NumberOfAddends);

// Funktion zum Ueberpruefen, welche Felder wie oft abgedeckt sind. Darf nur mit erweiterter TVL ohne dont cares gefuettert werden
void PrintNumbersOfCoverage(uint32_t *arOut, TVL_STR *arIn, uint32_t u32ArrayLength);

// Funktion zur Ausgabe der Summanden und der Felder, die sie jeweils abdecken
void PrintInputAndCoverage(TVL_STR *arTVLExp, uint32_t *arNbDontCaresInTVL, char chTVLDataAsChar[][NUMBER_OF_VARIABLES + 1]);

// Funktion zum Ueberpruefen ob ein Wert durch den anderen absorbiert wird
bool boCheckAbsorption(TVL_STR strAbsorbing, TVL_STR strAbsorbed);

// Funktion zum Ueberpruefen, welche Werte der TVL absorbiert werden
void FindAbsorptionFrame(bool *arboAddendAbsorbed, TVL_STR *arTVLIn);

// Funktion zum Berechnen der orthogonalisierten TVL
void CalcOrthTVL(TVL_STR *arTVLOrth, uint32_t *pu32OrthLength, TVL_STR *arTVLIn);

// Funktion zur Ausgabe einer TVL als String
void TVL_ToString(const TVL_STR *v, uint32_t n, char *out);