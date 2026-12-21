#include <stdint.h>
#include <stdbool.h>

#define INPUT_FILE_NAME "Input.txt"
#define MANUAL_INPUT 0         // 1 um Matrix aus Textdatei auszulesen, 0 um Matrix manuell einzugeben

#define STRINGIFY_INPUT(x) #x                           // Gibt Input als String zurueck
#define VALUE_OF_MACRO_AS_STRING(x) STRINGIFY_INPUT(x)  // Gibt Wert des Makros als String zurueck

#define NUMBER_OF_VARIABLES 4U // Anzahl Eingaenge der Funktion
#define NUMBER_OF_ADDENDS 4U   // Max. Anzahl Ausdruecke, die verodert werden
#define NUMBER_OF_FIELDS (1U << NUMBER_OF_VARIABLES)

#define ONES_MASK ((1U << NUMBER_OF_VARIABLES) - 1) // Bit-Maske mit NUMBER_OF_VARIABLES Bits mit jeweils Wert 1

#define NAME_ORIG_TVL "TVL Eingabe"
#define NAME_ORTH_TVL "TVL orthogonalisiert" 

typedef struct TVL_STRUCT
{
  uint32_t u32Care;
  uint32_t u32Value;
} TVL_STR;


// Daten der eingegebenen TVL
extern char chInputArray[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1]; // Array fuer Input als Char
extern TVL_STR arTVLRaw[NUMBER_OF_ADDENDS];                           // Array fuer Input als TVL (roh)
extern uint32_t u32NbDontCaresInTVLRaw[NUMBER_OF_ADDENDS];            // Array Anzahl Dont-Cares in der jeweiligen Zeile der _urspruenglichen_ TVL
extern uint32_t u32NbLinesTVLOrigExp;                                 // Anzahl benoetigte Zeilen um urspruengliche TVL ohne Dont-Cares darzustellen

extern uint32_t arCoverageNumbersOrig[NUMBER_OF_FIELDS];              // Anzahl Abdeckungen der Felder der urspr. TVL. Index i entspricht Feld i, zB Index 8 entspricht binaer 1000 bei vier Variablen

// Daten der orthogonalisierten TVL
// TVL_STR arTVLOrth[];               // Array-Groesse zur Laufzeit -> lokal       // Array orthogonalisierte TVL im internen Format
extern uint32_t u32NbAddendsTVLOrth;                                               // Anzahl Summanden der _orthogonalisierten_ TVL
// uint32_t u32NbDontCaresInTVLOrth[]; // Array-Groesse zur Laufzeit -> lokal      // Array Anzahl Dont-Cares in der jeweiligen Zeile der _orthogonalisierten_ TVL
extern uint32_t u32NbLinesTVLOrthExp;                                              // Anzahl benoetigte Summanden, um _orthogonalisierte_ TVL ohne Dont-Cares darzustellen

extern uint32_t arCoverageNumbersOrth[NUMBER_OF_FIELDS];              // Anzahl Abdeckungen der Felder der orth. TVL. Index i entspricht Feld i, zB Index 8 entspricht binaer 1000 bei vier Variablen


/************************************************************************************************
*                       Funktionsdeklarationen Funktionen fuer Eingabe                          *
************************************************************************************************/
// Hilfsfunktion fuer manuelle Eingabe der Werte.
int32_t i32ReadInputAndCheckValidity(char archInput[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1]);

// Funktion zum Verarbeiten der eingegeben Werte bei manueller Eingabe.
void GetManualInput(char chInputArray [NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1]);

// Funktion zum Verarbeiten der eingegeben Werte bei Eingabe ueber Textdatei.
void GetInputFromTextFile(char chInputArray [NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1]);

// Funktion zum Konvertieren einer TVL von String-Array in TVL_STR-Array
void ConvertTVLFromStringToTVLStruct(TVL_STR *arOut, const char arIn[][NUMBER_OF_VARIABLES + 1], uint32_t u32LengthOfArIn);

/************************************************************************************************
*                  Funktionsdeklarationen Funktionen fuer Orthogonalisierung                    *
************************************************************************************************/
// Funktion zum Ueberpruefen ob ein Wert durch den anderen absorbiert wird
bool boCheckAbsorption(TVL_STR strAbsorbing, TVL_STR strAbsorbed);

// Funktion zum Ueberpruefen, welche Werte der TVL absorbiert werden
void FindAbsorptionFrame(bool *arboAddendAbsorbed, TVL_STR *arTVLIn);

// Funktion zum Berechnen der orthogonalisierten TVL
void CalcOrthTVL(TVL_STR *arTVLOrth, uint32_t *pu32OrthLength, TVL_STR *arTVLIn);

/************************************************************************************************
*                   Funktionsdeklarationen Funktionen fuer Check und Ausgabe                    *
************************************************************************************************/
// Funktion berechnet Anzahl benoetigter Zeilen, um TVL ohne dont cares darzustellen, sowie Anzahl Dont-Cares in jeder Zeile der eingegebenen TVL
void GetInfoForTVLExp(uint32_t *u32NbLinesForTVLExp, uint32_t *aru32NbDontCaresInTVLRaw, TVL_STR *arTVLIn, uint32_t u32LengthOfTVLIn);

// Funktion zum Umwandeln der TVL-Rohdaten in eine Form, in der keine Dont-Cares mehr vorkommen
void ExpandTVL(TVL_STR *arOut, TVL_STR *arIn, uint32_t u32NumberOfAddends);

// Funktion zur Ausgabe einer TVL und der Felder, die die einzelnen Summanden jeweils abdecken
void PrintTVLAndCoverage(TVL_STR *arTVLExp, uint32_t *arNbDontCaresInTVL, uint32_t u32LengthOfTVL, char chTVLDataAsChar[][NUMBER_OF_VARIABLES + 1], const char *u32TVLName);

// Funktion zum Ueberpruefen, welche Felder wie oft abgedeckt sind. Darf nur mit erweiterter TVL ohne Dont-Cares gefuettert werden
void PrintNumbersOfCoverage(uint32_t *arOut, TVL_STR *arIn, uint32_t u32ArrayLength, const char *u32TVLName);

// Funktion zur Ausgabe einer TVL als String
void TVL_ToString(const TVL_STR *v, uint32_t n, char *out);

// Funktion zum Ueberpruefen, ob beide TVL die gleichen Felder abdecken
void CoverageCheck(const uint32_t *arOrigCovExp, const uint32_t *arOrthCovExp);

// Funktion zum Ueberpruefen, ob es keine Ueberdeckung zwischen den Summanden der orthogonalisierten TVL gibt
void NoIntersectionCheck(const uint32_t *arOrthCovExp);