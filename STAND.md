# Stand: Notwehr

- **Status:** fertig
- **Version:** 1.0.1 (git-Tag v1.0.0)
- **Letzter Test:** 10.12.2026, 14:2x Uhr. Kevin: „Okay, das funktioniert.“ larp cnf10 (B519DE1A), ScriptHook VI bfb9a3e, Spiel 1.0.2.1. Getestet wurde das noch eingebaute Trainer-Modul (gleiche Logik). Die eigenständige notwehr.asi ist noch nicht einzeln im Spiel getestet.

| Test | Erwartet | Ergebnis |
|---|---|---|
| Passant mit Baseballschläger schlägt zuerst, ich schieße zurück | kein Stern, auch nach Zeugenanruf und Polizei | Ja (Kevin, 10.12.) |
| Ich schlage zuerst | Stern bleibt | offen |
| Faust-Angreifer, ich schieße | Stern bleibt | offen |
| Polizei kämpfte schon vorher gegen mich | keine Änderung | offen |

## Offen
- Die erste Log-Zeile soll laut REGELN.md „notwehr: geladen v1.0.0“ heißen. Aktuell steht dort „load ABI“. Wird beim nächsten Bau geändert, wenn das Spiel geschlossen ist.
- Fliehender Angreifer: kommt später (Kevin).

## Nächster Schritt
Kevin spielt normal mit notwehr.asi. Leiter prüft im shvi.log, ob „notwehr: gestartet“ erscheint und ob die offenen Testfälle auftauchen.
