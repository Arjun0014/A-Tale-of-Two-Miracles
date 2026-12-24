---
name: handscroll-brush
description: Create art-directed dry ink, capillary wash and gold leaf in code.
---
# Paint with pressure

Begin with three studies on the actual paper shader: one thick turning trunk, one twig with five leaves, one soft mountain. Judge at a 1:1 crop and thumbnail. Stop using the library's default stroker for hero marks.

1. Author cubic spines by hand with pressure, tilt, load and speed keyframes. Resample by arc length. Store tangents and continuous normals. Advance reveal by distance, never control point index. For each sample, offset the two edges independently by a pressure envelope plus correlated seeded noise. Shorten and narrow at the lifted tip.
2. Lay down the belly of a dark stroke, with narrow parallel bristle ribbons. Dry gaps persist along the tangent. A sharp change of direction widens the footprint. Let ink collect where the brush hesitates. Vary starting and ending gestures. Do not cycle identical noise down a trunk.
3. For wash, generate a sparse irregular polygon, subdivide each edge several times with small normal offsets, then stamp related low-opacity variants. Edge darkening belongs only where water evaporates. Let damp borders spread over 8–18 frames using fixed arrival times. Reserve white paper for mist. Mountain washes should have lost edges.
4. Build fibres in sheet coordinates. Use a seeded density map to control absorption at the boundary. Grain must stay attached under zoom. Keep a few recognisable inclusions. Cache once and downsample large scales with proper filtering. Never reseed paper per frame.
5. Break narrow gold strokes into irregular islands with dark ochre gaps. Shift a narrow soft highlight as the angle changes. Preserve matte texture under the highlight. Gold travels through connections before adjoining areas wake.
6. Review 12 consecutive frames around every wet-to-dry event. Fix boiling noise, repeated leaves, uniform sawtooth edges, line popping and halos. Allow some marks to remain unfinished.
