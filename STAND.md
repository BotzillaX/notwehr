# Stand: Notwehr

- **Status:** fertig
- **Version:** 1.1.2 (git-Tag v1.1.2), gebaut 11.12.2026, **noch nicht installiert und nicht im Spiel getestet**. Im Spiel bestätigt ist nur 1.0.x; Rückfall: `releases\v1.1.1` (läuft, ruckelt aber) oder `releases\v1.0.1`.
- **Letzter Test:** 10.12.2026, 14:2x Uhr. Kevin: „Okay, das funktioniert.“ larp cnf10 (B519DE1A), ScriptHook VI bfb9a3e, Spiel 1.0.2.1. Getestet wurde das noch eingebaute Trainer-Modul (gleiche Logik). Die eigenständige notwehr.asi ist noch nicht einzeln im Spiel getestet.

| Test | Erwartet | Ergebnis |
|---|---|---|
| Passant mit Baseballschläger schlägt zuerst, ich schieße zurück | kein Stern, auch nach Zeugenanruf und Polizei | Ja (Kevin, 10.12.) |
| Ich schlage zuerst | Stern bleibt | offen |
| Faust-Angreifer, ich schieße | Stern bleibt | offen |
| Polizei kämpfte schon vorher gegen mich | keine Änderung | offen |

## Test 1.1.2 (vorher festgelegt, REGELN 3.7)

Geprüft wird: Die Abfrage `GET_MELEE_TARGET_FOR_PED` stürzt nicht mehr ab, und Nahkampf wird weiter erkannt. Kevin spielt normal: zu Fuß durch Passanten, eine Fahrt, eine Schlägerei (Passant schlägt zuerst).

| Prüfpunkt | Erwartete Log-Zeile | Gefunden (Anzahl) | Kevin gesehen | Ja/Nein |
|---|---|---|---|---|
| Neue Version läuft | `notwehr: geladen v1.1.2` (1) | offen | – | offen |
| Kein Absturz der Abfrage | `native 0x56490000AFEC26A4 faulted` = **0** (Nein, wenn > 0) | offen | kein Ruckeln | offen |
| Absicherung greift | `notwehr: nahkampf-abfrage gefragt=… uebersprungen=…` mit uebersprungen > 0 | offen | – | offen |
| Nahkampf wird noch erkannt | während der Schlägerei `gefragt` > 0 und `notwehr: kampf … grund=nahkampf` oder `grund=schaden` | offen | kein Stern | offen |

Zählen per Skript: `werkzeuge\log-zaehlen.ps1`. Bleibt `gefragt` in einer Schlägerei bei 0, ist die Absicherung zu eng (siehe [Vermutung] im Quellkopf, v1.1.2).

## Offen
- Die erste Log-Zeile soll laut REGELN.md „notwehr: geladen v1.0.0“ heißen. Aktuell steht dort „load ABI“. Wird beim nächsten Bau geändert, wenn das Spiel geschlossen ist.
- Fliehender Angreifer: kommt später (Kevin).

## Nächster Schritt
Leiter installiert `releases\v1.1.2\notwehr.asi` nach Kevins Ja. Kevin spielt normal. Leiter zählt die vier Zeilen oben im shvi.log und trägt die Tabelle ein.
