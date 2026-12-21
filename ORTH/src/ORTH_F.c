#include "ORTH.h"
#include <stdio.h>

int32_t i32ReadInputAndCheckValidity(char archInput[NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1])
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
        archInput[i][j] = chTempArray[j];
      }
    }
    getchar();  // Enter nach den NUMBER_OF_VARIABLES Zeichen aufnehmen
  }

  return 0;
}

// Funktion liest manuelle Eingaben ein und speichert sie im uebergebenen Array.
void GetManualInput(char chInputArray [NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1])
{
  printf("Ausdruecke xk xk-1 ... x1 x0 eingeben, z.B. 110-\n\n");

  // Eingabe der Werte und Ueberpruefung ob Eingabe gueltig
  int32_t i32InputErrorCode = i32ReadInputAndCheckValidity(chInputArray);

  if (i32InputErrorCode == 2)
  {
    fprintf(stdout, "\nFehler bei der Eingabe, nur 0, 1 und - sind erlaubt. Zum Beenden Enter druecken");
    getchar();
  }
  else if (i32InputErrorCode == 1)
  {
    fprintf(stdout, "\nFehler bei der Eingabe, nicht genug Zeichen. Zum Beenden Enter druecken");
    getchar();
  }
}

void GetInputFromTextFile(char chInputArray [NUMBER_OF_ADDENDS][NUMBER_OF_VARIABLES + 1])
{
  // Werte aus .txt-File einlesen.
  FILE *f = fopen("..\\src\\Input.txt", "r");
  if (!f)
  {
    fprintf(stdout, "\nFehler .txt-file nicht gefunden. Zum Beenden Enter druecken");
    getchar();
  }

  // Daten ins Array kopieren
  char chForNbVariables[32];
  snprintf(chForNbVariables, sizeof chForNbVariables, "%%%us", (unsigned) NUMBER_OF_VARIABLES); // schreibt in chForNbVariables z.B. "%4s"
  for (int i = 0; i < NUMBER_OF_ADDENDS; i++)
  {
    fscanf(f, chForNbVariables, chInputArray[i]);
  }
}

// Funktion berechnet Anzahl benoetigter Zeilen, um TVL ohne dont cares darzustellen (wird ueber erstes Argument zurueckgegeben),
// sowie Anzahl Dont-Cares in jeder Zeile der eingegebenen TVL (wird ueber zweites Argument als Array zurueckgegeben).
// Die beiden anderen Argumente sind die TVL, fuer die die Berechnung erfolgt sowie deren Anzahl Zeilen
void GetInfoForTVLExp(uint32_t *u32NbLinesForTVLExp, uint32_t *aru32NbDontCaresInTVLRaw, TVL_STR *arTVLIn, uint32_t u32LengthOfTVL)
{
  *u32NbLinesForTVLExp = 0U;

    // Fuer alle Summanden (Zeilen)
  for(int i = 0; i < u32LengthOfTVL; i++)
  {
    // Aktuelle Zeile im Ausgangsarray erstmal mit Null initialisieren
    aru32NbDontCaresInTVLRaw[i] = 0U;

    // Fuer alle Stellen
    for (int j = 0; j < NUMBER_OF_VARIABLES; j++)
    {
      uint32_t u32CurrentBit = 1U << j; // uint32, nur das Bit an der Stelle j ist gesetzt
      
      uint32_t u32CareAtCurrentBit = arTVLIn[i].u32Care & u32CurrentBit;

      // Wenn arTVLIn[i] an der Stelle j ein Dont-Care hat, Zaehler erhoehen 
      if (!u32CareAtCurrentBit)
      {
        // Anzahl Dont-Cares in Zeile mitzaehlen
        aru32NbDontCaresInTVLRaw[i]++;
      }
    }
    // Um eine Zeile, die n Dont-Care-Stellen enthaelt, ohne Dont-Cares darzustellen, braucht man 2^n Zeilen
    *u32NbLinesForTVLExp += (1 << aru32NbDontCaresInTVLRaw[i]);
  }
}

// Funktion zum Konvertieren einer TVL von String-Array in TVL_STR-Array
void ConvertTVLFromStringToTVLStruct(TVL_STR *arOut, const char arIn[][NUMBER_OF_VARIABLES + 1], uint32_t u32LengthOfArIn)
{
  // Fuer alle Summanden
  for(int i = 0; i < u32LengthOfArIn; i++)
  {
    // Initialisierung Zeile des Ausgangs-Arrays mit Null
    arOut[i].u32Care = 0U;
    arOut[i].u32Value = 0U;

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
      }
    }
  }
}

// TVL mit - zu einer Darstellung ohne - erweitern
void ExpandTVL(TVL_STR *arOut, TVL_STR *arIn, uint32_t u32NumberOfAddends)
{
  uint32_t u32LineCounterExpTVL = 0U;   // Summandenuebergreifender Zeilenzaehler. Gibt an wieviele Zeilen der erweiterten TVL schon beschrieben sind.

  // Fuer alle Summanden
  for (uint32_t i = 0; i < u32NumberOfAddends; i++)
  {
    // Bit-Maske fuer die Dont-Care Stellen initialisieren
    uint32_t u32DontCareMask = ONES_MASK & ~arIn[i].u32Care;

    // Wenn keine Dont-Cares in der Zeile, Wert einfach kopieren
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
        // Am weitesten rechts liegendes Dont-Care Bit finden
        uint32_t u32DontCareBit = u32DontCareMask & -u32DontCareMask;
        // Bit fuer naechsten Durchlauf schonmal aus Dont-Care-Maske entfernen
        u32DontCareMask &= ~u32DontCareBit;

        uint32_t u32NbLinesForCurAddendSoFar = 1U << j; // Anzahl Zeilen, die der aktuelle Summand in der TVL bisher beansprucht.

        for (uint32_t k = 0; k < u32NbLinesForCurAddendSoFar; k++)
        { 
          // Bisherige dem Summanden zugehoerige Zeilen aufspalten, indem am aktuellen - in eine Zeile mit 0 und eine mit 1 aufgespalten wird.
          // Zuerst ins Expanded TVL Array reinkopieren, dann dort Care-Bit auf 1 setzen. Ergebnis in naechste Zeile kopieren.
          // Dort dann noch Value-Bit auf 1 setzen, sodass man beide Moeglichkeiten hat.

          // Bei vorhandenen Zeilen an der aktuellen Dont-Care Stelle das - durch 0 ersetzen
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

// Funktion zum Berechnen und Ausgeben der Anzahl an Ueberdeckungen fuer jedes Feld
// Als Eingangsarrays duerfen nur erweiterte TVL, d.h. ohne Dont-Cares, verwendet werden.
void PrintNumbersOfCoverage(uint32_t *arOut, TVL_STR *arIn, uint32_t u32ArrayLength, const char *u32TVLName)
{
  // Anzahl Abdeckungen fuer alle Felder mit Null initialisieren 
  for (uint32_t i = 0; i < u32ArrayLength; i++)
  {
    arOut[arIn[i].u32Value] = 0U;
  }

  // Fuer alle Summanden die Abdeckung des jeweiligen Feldes hochzaehlen
  for (uint32_t i = 0; i < u32ArrayLength; i++)
  {
    arOut[arIn[i].u32Value]++;
  }

  // Ausgabe
  fprintf(stdout, "\nAbdeckung %s\n", u32TVLName);
  for (uint32_t i = 0; i < NUMBER_OF_FIELDS; i++)
  {
    fprintf(stdout, "Feld %d: %u\n", i, arOut[i]);
  }
}

// Funktion gibt die Summanden, die in chTVLDataAsChar stehen, sowie die Daten aus der erweiterten TVL arTVLExp aus.
// Der Summand i (der in der Ein- bzw. Ausgabe in Zeile i+1 steht) hat dabei jeweils arNbDontCaresInTVL[i] Dont-Cares.
// Beim Aufruf muessen die Funktionsargumente zueinanderpassen. 
void PrintTVLAndCoverage(TVL_STR *arTVLExp, uint32_t *arNbDontCaresInTVL, uint32_t u32LengthOfTVL, char chTVLDataAsChar[][NUMBER_OF_VARIABLES + 1], const char *u32TVLName)
{
  fprintf(stdout, "\n%s, Werte und jeweils abgedeckte Felder:\n", u32TVLName);
  uint32_t u32LineCounter = 0U;
  // Fuer alle Summanden
  for (int i = 0; i < u32LengthOfTVL; i++) 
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

// Funktion prueft, ob strAbsorbed vollstaendig in strAbsorbing liegt, d.h. vollstaendig von strAbsorbing absorbiert wird
bool boCheckAbsorption(TVL_STR strAbsorbing, TVL_STR strAbsorbed)
{
  // Alle Dont-Care-Stellen in arTVLIn[j] muessen auch Dont-Care-Stellen in arTVLIn[i] sein
  bool boDontCareCondition = ((strAbsorbing.u32Care & ~strAbsorbed.u32Care) == 0U);
  
  // An den festgelegten Stellen von arTVLIn[i] darf es keine unterschiedlichen Werte (0/1-Paare) von arTVLIn[i] und arTVLIn[j] geben
  bool boSameValueCondition = ((strAbsorbing.u32Care & (strAbsorbing.u32Value ^ strAbsorbed.u32Value)) == 0U);

  if (boDontCareCondition && boSameValueCondition)
  {
    return true;
  }
  else
  {
    return false;
  }
}

// Funktion ueberprueft fuer alle Summanden der Eingangs-TVL, ob Summanden ueberfluessig sind (Duplikate oder direkt absorbiert)
void FindAbsorptionFrame(bool *arboAddendAbsorbed, TVL_STR *arTVLIn)
{
  // Fuer alle Summanden
  for (uint32_t i = 0; i < NUMBER_OF_ADDENDS; i++)
  {
    // Summand in arTVLIn[i] ist fest.
    for (uint32_t j = i+1; j < NUMBER_OF_ADDENDS; j++)
    {
      if (boCheckAbsorption(arTVLIn[j], arTVLIn[i])) // Wird der feste Summand in einem anderen absorbiert?
      {
        arboAddendAbsorbed[i] = true;
      }
      else if (boCheckAbsorption(arTVLIn[i], arTVLIn[j])) // Wird der andere Summand im festen Summanden absorbiert?
      {
        arboAddendAbsorbed[j] = true;             
      }
    }
  }
}

/************************************************************************************************
* // Funktion zur Orthogonalisierung
* 1. Pruefen, ob Summanden direkt absorbiert werden und ggf. ohne diese weiterrechnen
* 2. Einen Summanden festhalten, im naechsten Summanden, der mit diesem kein 0/1-Paar bildet, 
     das niederwertigste Dont-Care-Bit aufspalten.
* 3. Pruefen ob nun einer der beiden neuen Summanden in einem anderen Summanden absorbiert wird
* 4. Wiederholen bis es keine Summanden gemaess 2. mehr gibt
************************************************************************************************/
void CalcOrthTVL(TVL_STR *arTVLOrth, uint32_t *pu32OrthLength, TVL_STR *arTVLIn)
{
  bool boAddendAbsorbed[NUMBER_OF_ADDENDS] = {0}; // Gibt an ob der jeweilige Summand absorbiert wird

  // Doppelte und direkt absorbierte Summanden finden
  FindAbsorptionFrame(boAddendAbsorbed, arTVLIn);

  TVL_STR strCleanedTVL[NUMBER_OF_FIELDS]; // Bereinigte TVL (ohne die direkt absorbierten Summanden)
  uint32_t u32NbAddendsCleanedTVL = 0; // Anzahl Summanden in bereinigter TVL
  // Array mit der bereinigten TVL
  for (uint32_t i = 0; i < NUMBER_OF_ADDENDS; i++)
  {
    // Absorbierte Terme nicht beruecksichtigen
    if (!boAddendAbsorbed[i])
    {
      strCleanedTVL[u32NbAddendsCleanedTVL] = arTVLIn[i];
      u32NbAddendsCleanedTVL++;
    }
  }

  uint32_t u32CurrentLength; // Aktuelle Laenge der TVL (variiert waehrend Orthogonalisierung da immer wieder aufgespalten und absorbiert wird)
  u32CurrentLength = u32NbAddendsCleanedTVL;

  // Fuer alle Summanden der bereinigten TVL
  for (uint32_t i = 0; i < u32NbAddendsCleanedTVL; i++)
  {
    // Summand mit Index i ist fest

    // Nun fuer alle nachfolgenden Summanden mit Index j (Achtung, Summanden aendern sich)
    // Wenn 0/1-Paar der Summanden i und j, keine Ueberdeckung -> Summand mit Index j beibehalten
    // Sonst gibt es eine Ueberdeckung, dann iterativ aufspalten 
    for (uint32_t j = i+1; j < u32CurrentLength; j++)
    {
      // Nach 0/1-Paaren suchen
      uint32_t u32ZeroOnePairs = (strCleanedTVL[i].u32Value ^ strCleanedTVL[j].u32Value) & strCleanedTVL[i].u32Care & strCleanedTVL[j].u32Care;
      if (u32ZeroOnePairs)
      {
        // Es gibt mindestens ein 0/1-Paar -> Aufspalten bringt nichts, weil es zwischen den beiden sowieso keine Ueberdeckung gibt
        continue;
      }
      else
      {
        // Wird der im Summand mit Index j vom Summanden mit Index i absorbiert?
        if (boCheckAbsorption(strCleanedTVL[i], strCleanedTVL[j]))
        {
          // 
          for (uint32_t k = j; k < (u32CurrentLength - 1); k++)
          {
            strCleanedTVL[k] = strCleanedTVL[k+1];
          }
          u32CurrentLength--; // TVL wird kuerzer, da absorbierter Summand gestrichen wird
          j--; // An Index j steht nun der Wert von Index j+1, der wuerde sonst ausgelassen werden 
          continue;
        }
        // Niederwertigstes Dont-Care-Bit des Summanden an einer Stelle, wo der feste Summand kein Dont-Care-Bit hat, finden
        uint32_t u32PossibleSplitBits = strCleanedTVL[i].u32Care & ~strCleanedTVL[j].u32Care; // Hier kommt nie Null heraus, weil es sonst vorher absorbiert worden waere
        uint32_t u32BitToSplitAt = u32PossibleSplitBits & -u32PossibleSplitBits; // Niederwertigstes nehmen

        // Aufspalten:
        // Den Summanden, der KEIN 0/1-Paar mit dem Summanden mit Index i bildet (d.h. gleiche Wert an aufgespaltener Stelle), anhaengen.
        strCleanedTVL[u32CurrentLength] = strCleanedTVL[j];         // Original an TVL anhaengen
        strCleanedTVL[u32CurrentLength].u32Care |= u32BitToSplitAt; // Care-Bit setzen
        strCleanedTVL[u32CurrentLength].u32Value &= ~u32BitToSplitAt;
        strCleanedTVL[u32CurrentLength].u32Value |= (strCleanedTVL[i].u32Value & u32BitToSplitAt); // Wert an aufgespaltener Stelle gleich wie beim festen -> KEIN 0/1-Paar
        // Der neue Summand, der ein 0/1-Paar mit dem Summanden mit Index i bildet (d.h. anderer Wert an aufgespaltener Stelle), kommt an die Stelle des urspruenglichen.
        strCleanedTVL[j].u32Care |= u32BitToSplitAt;
        strCleanedTVL[j].u32Value &= ~u32BitToSplitAt; 
        strCleanedTVL[j].u32Value |= ((~(strCleanedTVL[i].u32Value)) & u32BitToSplitAt); // Wert an aufgespaltener Stelle anders als beim festen -> 0/1-Paar
        
        u32CurrentLength++; // Laenge wurde um 1 erhoeht
      }
    }
  }

  // Ausgabepuffer beschreiben
  for (uint32_t i = 0; i < u32CurrentLength; i++)
  {
    arTVLOrth[i] = strCleanedTVL[i];
  }
  *pu32OrthLength = u32CurrentLength;

}

// Funktion gibt ternaeren Vektor als String zurueck (todo: Funktionscode pruefen, ist KI-Code)
void TVL_ToString(const TVL_STR *v, uint32_t n, char *out)
{
  for (uint32_t p = 0; p < n; ++p) 
  {
    uint32_t m = UINT32_C(1) << (n - 1 - p);
    out[p] = !(v->u32Care & m) ? '-' : (v->u32Value & m) ? '1' : '0';
  }
  out[n] = '\0';
}

// Funktion zum Ueberpruefen ob beide TVL die gleichen Felder abdecken
void CoverageCheck(const uint32_t *arOrigCovExp, const uint32_t *arOrthCovExp)
{
  for (uint32_t i = 0; i < NUMBER_OF_FIELDS; i++) 
  {
    // Wenn eine der beiden TVL (urspruengliche und orthogonalisierte) das jeweilige Feld i abdeckt und die andere nicht,
    // ist die Orthogonalisierung falsch, weil es einen Unterschied bei den Abdeckungen gibt.
    // Verwendung von !! damit bitweises XOR hier auch funktioniert, wenn Feld mehrfach abgedeckt ist
    if (!!arOrigCovExp[i] ^ !!arOrthCovExp[i]) 
    {
      fprintf(stdout, "\nCheck gleiche Abdeckung fehlgeschlagen.\n");
      return;
    }
  }

  fprintf(stdout, "\nCheck gleiche Abdeckung erfolgreich.\n");
}

// Funktion zum Ueberpruefen ob es keine Ueberdeckung zwischen den Summanden der orthogonalisierten TVL gibt
void NoIntersectionCheck(const uint32_t *arOrthCovExp)
{
  for (uint32_t i = 0; i < NUMBER_OF_FIELDS; i++)
  {
    // Wenn ein Feld durch die orthogonalisierte TVL doppelt abgedeckt ist, ist die Orthogonalisierung falsch.
    // Die Orthogonalisierung soll ja gerade solche Ueberdeckungen eliminieren.
    if (arOrthCovExp[i] > 1U)
    {
      fprintf(stdout, "\nCheck keine Ueberdeckung fehlgeschlagen.\n");
      return;
    }
  }

  fprintf(stdout, "Check keine Ueberdeckung erfolgreich.\n");
}