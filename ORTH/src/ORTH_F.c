#include "ORTH.h"
#include <stdio.h>

int32_t i32ReadInputAndCheckValidity(void)
{
  char chTempArray[NUMBER_OF_VARIABLES + 1]; // Array zum Verarbeiten der Eingabe

  for (int i = 0; i < NUMBER_OF_ADDENDS; i++)
  {
    printf("String %d eingeben (genau %d Zeichen): ", i + 1, NUMBER_OF_VARIABLES);

    // Eingabe durch Nutzer
    fgets(chTempArray, sizeof chTempArray, stdin);

    // Abbruch wenn Eingabe nicht genug Zeichen hat
    for (int j = 0; j < NUMBER_OF_VARIABLES; j++)
    {
      if (chTempArray[j] == '\n') 
      {
        return 1;
      }
    }

    // Evtl. zu viel eingegebene Zeichen entfernen
    scanf("%*[^\n]");

    // Abbruch wenn Eingabe andere Zeichen als 0, 1 und - enthaelt
    for (int j = 0; (j < NUMBER_OF_VARIABLES && chTempArray[j] != '\0' && chTempArray[j] != '\n'); j++) 
    {
      if (chTempArray[j] != '0' && chTempArray[j] != '1' &&chTempArray[j] != '-')
      {
        getchar();
        return 2;
      }
      else
      {
        chInputArray[i][j] = chTempArray[j];
      }
    }
    getchar();  // Enter nach den vier Zeichen aufnehmen
  }

  return 0;
}

void ConvertStringsToTVL(TVL_STR arOut[NUMBER_OF_ADDENDS], const char arIn[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1])
{
  // Fuer alle Summanden
  for(int i = 0; i < NUMBER_OF_ADDENDS; i++)
  {
    // Fuer alle Stellen
    for (int j = 0; j < NUMBER_OF_VARIABLES; j++)
    {
      if (arIn[i][j] == '1')
      {
        // Carebit und Valuebit am jeweiligen Bit auf 1 setzen
        arOut[i].u32Care |= (1 << (NUMBER_OF_VARIABLES - 1 - j));
        arOut[i].u32Value |= (1 << (NUMBER_OF_VARIABLES - 1 - j));
      }
      else if(arIn[i][j] == '0')
      {
        // Carebit auf 1 setzen, Valuebit auf 0 belassen
        arOut[i].u32Care |= (1 << (NUMBER_OF_VARIABLES - 1 - j));
      }
      else
      {
        // arIn[i][j] steht auf -, daher Care- und Valuebit beide auf 0 belassen

        // Anzahl dont cares in Zeile mitzaehlen
        u32NbDontCaresInTVLRaw[i]++;
      }
    }
    // Anzahl Zeilen expandierte TVL, um eine Zeile mit - darzustellen, ist 2^(Anzahl - in der Zeile)
    u32NbLinesTVLExpanded += (1 << u32NbDontCaresInTVLRaw[i]);
  }
}

// TVL mit - zu einer Darstellung ohne - erweitern
void ExpandTVL(TVL_STR *arOut, TVL_STR *arIn)
{
  uint32_t u32LineCounterExpTVL = 0U;   // Summandenuebergreifender Zeilenzaehler. Gibt an wieviele Zeilen der erweiterten TVL schon beschrieben sind.

  // Fuer alle Summanden
  for (uint32_t i = 0; i < NUMBER_OF_ADDENDS; i++)
  {
    // Bit-Maske fuer die dont care Stellen initialisieren
    uint32_t u32DontCareMask = ONES_MASK & ~arIn[i].u32Care;

    // Wenn keine dont cares in der Zeile, Wert einfach kopieren
    if (!u32DontCareMask)
    {
      arOut[u32LineCounterExpTVL] = arIn[i];
    }
    else
    {
      // Wert aus Array mit Rohdaten holen
      arOut[u32LineCounterExpTVL] = arIn[i];

      // Fuer alle Dont-Care-Stellen der Zeile (von rechts nach links)
      for (uint32_t j = 0; j < u32NbDontCaresInTVLRaw[i]; j++)
      {
        // Am weitesten rechts liegendes dont care Bit finden
        uint32_t u32DontCareBit = u32DontCareMask & -u32DontCareMask;
        // Bit fuer naechsten Durchlauf schonmal aus Dont-Care-Maske entfernen
        u32DontCareMask &= ~u32DontCareBit;

        uint32_t u32NbLinesForCurAddendSoFar = 1U << j; // Anzahl Zeilen, die der aktuelle Summand in der TVL bisher beansprucht.

        for (uint32_t k = 0; k < u32NbLinesForCurAddendSoFar; k++)
        { 
          // Bisherige dem Summanden zugehoerige Zeilen aufspalten, indem am aktuellen - in eine Zeile mit 0 und eine mit 1 aufgespalten wird.
          // Zuerst ins Expanded TVL Array reinkopieren, dann dort Care-Bit auf 1 setzen. Ergebnis in naechste Zeile kopieren.
          // Dort dann noch Value-Bit auf 1 setzen, sodass man beide Moeglichkeiten hat.

          // Bei vorhandenen Zeilen an der aktuellen dont care Stelle das - durch 0 ersetzen
          arOut[u32LineCounterExpTVL + k].u32Care |= u32DontCareBit;
          arOut[u32LineCounterExpTVL + k].u32Value &= ~u32DontCareBit; // Wert (sicherheitshalber) auf 0 setzen
          
          // Structs mit genulltem Dont-Care-Bit kopieren und dann noch u32Value auf 1 setzen
          arOut[u32LineCounterExpTVL + u32NbLinesForCurAddendSoFar + k] = arOut[u32LineCounterExpTVL + k];
          arOut[u32LineCounterExpTVL + u32NbLinesForCurAddendSoFar + k].u32Value |= u32DontCareBit; // Wert auf 1 setzen
        }
      }
    } // Ende else

    u32LineCounterExpTVL += (1U << u32NbDontCaresInTVLRaw[i]); // Zaehler hochzaehlen
  } // Ende Fuer alle Summanden
}


void CheckCoverage(uint32_t *arOut, TVL_STR *arIn, uint32_t u32ArrayLength)
{
  // Fuer alle Summanden
  for (uint32_t i = 0; i < u32ArrayLength; i++)
  {
    // Die Abdeckung des jeweiligen Feldes hochzaehlen
    arOut[arIn[i].u32Value]++;
  }
}

// Funktion gibt die Summanden, die in chTVLDataAsChar stehen, sowie die Daten aus der erweiterten TVL arTVLExp aus.
// Der Summand i (der in der Ein- bzw. Ausgabe in Zeile i+1 steht) hat dabei jeweils arNbDontCaresInTVL[i] dont cares.
// Beim Aufruf muessen die drei Funktionsargumente zueinanderpassen. 
void PrintInputAndCoverage(TVL_STR *arTVLExp, uint32_t *arNbDontCaresInTVL, char chTVLDataAsChar[][NUMBER_OF_VARIABLES + 1])
{
  fprintf(stdout, "\nTVL eingegebene Werte und jeweils abgedeckte Felder:\n");
  uint32_t u32LineCounter = 0U;
  // Fuer alle Summanden
  for (int i = 0; i < NUMBER_OF_ADDENDS; i++) 
  {
    // Ausgabe des Summanden und aller Felder, die der Summand abdeckt, in einer Zeile
    
    uint32_t u32NbLinesOfAddend = 1U << arNbDontCaresInTVL[i]; // Anzahl Zeilen in erweiterter TVL fuer aktuellen Summanden der originalen TVL
    fprintf(stdout, "Zeile %u: %s bedeckt ", (i+1), chTVLDataAsChar[i]);
    for (int j = 0; j < u32NbLinesOfAddend; j++)
    {
      fprintf(stdout, "%u", arTVLExp[u32LineCounter + j].u32Value);

      // Komma ausser beim letzten Wert des Summanden 
      if (j < (u32NbLinesOfAddend - 1))
      {
        fprintf(stdout, ", ");
      }
    }
    fprintf(stdout, "\n");
    u32LineCounter += u32NbLinesOfAddend;
  }
  fprintf(stdout, "\n");
}