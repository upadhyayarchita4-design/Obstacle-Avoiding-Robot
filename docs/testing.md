# Proposed test plan

These are suggested tests, not results from the original prototype.

| Test | Expected reconstructed behavior | Observed |
|---|---|---|
| Flat obstacle at 30 cm | Forward motion | Not recorded |
| Obstacle at 10 cm | Stop and scan | Not recorded |
| Only left direction clear | Turn left | Not recorded |
| Only right direction clear | Turn right | Not recorded |
| Neither direction clear | Remain stopped | Not recorded |
| Missing or invalid echo | Remain stopped | Not recorded |

Start with the wheels raised and check motor direction, supply current, servo travel and serial distance readings. Then test at low speed on an enclosed, flat floor with a clear perimeter and an accessible power switch. Record actual detection distance, stopping distance and failures. This robot has no reliable drop-off detection and is not suitable for safety-critical navigation.
