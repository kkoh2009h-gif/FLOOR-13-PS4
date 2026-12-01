# Stage 7 — First scripted story sequence

This stage defines the next playable beat without claiming a console build.

## Sequence
1. A minimal title/start screen, activated with Enter/Space or controller Start/A.
2. Start the corridor exploration loop.
3. At the elevator threshold, trigger a one-time scripted anomaly.
4. Brief screen shake and visual interference, paired with a low synthesized sound.
5. The corridor returns to control; the player can approach the door and inspect the first clue.
6. Door interaction at the threshold leads to a short fade and a reset/transition placeholder.

## Trigger rules
- The anomaly fires only once per corridor visit.
- The player must reach the forward threshold before it fires.
- The scare effect is brief and must not permanently block controls.
- The transition is a placeholder: no new level assets or story chapter are implied.

## Acceptance checklist
- [ ] Start screen can be dismissed with keyboard and controller.
- [ ] Existing movement, flashlight, note, and interaction controls remain usable.
- [ ] The scripted anomaly fires once, not every frame.
- [ ] Shake/glitch effects are short and do not obscure the whole scene for long.
- [ ] Door transition is visually clear.
- [ ] Host build and PS4 build are separately recorded; no PKG claim until verified.

## Known limitation
The current corridor prototype has primitive shapes and placeholder note graphics. This stage does not add readable text, authored art, voice, or PS4 packaging.
