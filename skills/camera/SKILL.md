---
name: handscroll-camera
description: Build a continuous handscroll camera and physical coin transition with a deterministic frame clock.
---
# Camera and metal

Plan the geographical path once. Use a world-space spline for position and interpolate logarithmic magnification. Keep velocity continuous at boundaries. Easing every few seconds to a full stop makes the movie feel mechanical. Orbit only with a purpose. In a small drawing, keep two out of three depth planes quiet during a busy gesture.

Let the leaf depart before the camera catches it. A lightweight leaf folds about a midrib, twists, stalls, drops, presents its underside and catches air. Build two curved halves around a deforming vein, solve their projection, and draw fine side veins in the same coordinates. A tiny stem stays identifiable through the descent. Render a seed-sheet overview with the projected camera boxes to spot disconnected space.

Define arcs and timings in seconds evaluated at frame/24. A path-dependent simulation must be baked at a fixed step or recoverable from a known keyframe. Compare one frame rendered from cold against the same frame in a long run. Randomise by object ID, never traversal order.

Build the coin from a bevelled cylinder or an equivalent projected mesh with front, back and rim. Clip the engravings to the correct faces. Sample rotation at several subframes if motion judders. Use a real front/back visibility test. A pure cosine stretch of a flat disc disappears edge-on. Its rim must remain present. Shadow stays on the scroll plane, grows softer with height and does not orbit with the relief. Animate the centre vertically on a parabola approaching the apex at 2303/24 seconds. The spin may continue on the game side. Record its signed angular velocity, view scale and lens convention.
