# Stage 12 — The Watcher

## Implemented
- Added a distant dark silhouette entity in the corridor's vanishing point.
- The Watcher advances slowly while the flashlight is off.
- It retreats when the flashlight is on.
- It becomes visible after approaching a distance threshold.
- Silhouette scales with proximity and has minimal red eye detail.
- Watcher is hidden while the maintenance-room overlay is active.

## Prototype limitations
- The entity is drawn from simple SDL rectangles, not a model/sprite animation.
- No collision, pathfinding, or attack behavior exists yet.
- Source changes are committed but not compiled or gameplay-tested.
- PS4 target and PKG are still unverified.
